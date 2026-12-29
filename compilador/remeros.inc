; Rowers and greetings: functions that run at the same time, each one in a cabin of its own. From Janax SO, also by Nicolas
; Astorga: a cabin has its own memory and nobody else touches it; what it gets and what it answers change hands; there is one
; rower for each processor, and the work waits in line; the greeting wakes who sleeps, is not lost if it comes before, and says
; when nobody is left who could send one.
;
; A cabin is a copy of all the area of rbx: the state of the runtime, the arena and the slots of the variables. The generated
; code does not know in which one it runs. A rower keeps its cabin from one work to the next.
; Between cabins only this goes, always with a single owner: what rt_give makes. Texts are the exception, they count their
; owners: in a program with rowers the compiler writes a lock before each count (owner_counts).
;
; "Awake" are the ones that compute. Who goes to sleep leaves its place, and if there is work in line another rower takes it; who
; wakes somebody up counts it as awake from then on. So when nobody is, nobody will be, and it is known at once.
; A work ends after the ones that it hired, so the family of each one is always whole.
; Everything here is under one lock, and nobody goes round waiting.
;
; The lock is a door, and going through it costs more than a small work. So, an idea of Nicolas Astorga: small works go through
; it several at a time, and the door itself says how many, in each processor and without any clock: while somebody that was called
; gets up, another one works, and how many it did until then is what a door costs in works like those (door_rings, door_opens).
; Before that is known, and while everybody is busy and there is more in line, each trip takes twice as many as the last one. If
; others are on their way, each one has its part of the line, and if nobody is still hiring, there is a part for each processor.
; Who is left without work puts in line what another one has in its hand and did not start: that is from Yui, and matters when
; large works hide behind small ones. Who goes to sleep in the middle of a trip gives back what it has in its hand and hands in
; what it finished: somebody could be waiting for that.
; And waking somebody up costs more than many small works, so who hires in each turn of a loop owes a greeting: it wakes a rower
; up when there is a whole trip in line, and pays what it owes before doing anything else (rt_greet: the compiler writes it where
; the loop ends, before a call, before another loop and before leaving) or when it goes to sleep. Meanwhile, a rower that finds
; less than a trip goes to sleep: somebody will greet it. Nobody waits awake.

R_JOBS  = 0                     ; a row: its works, in order
R_COUNT = 8
R_CAP   = 16
R_TYPE  = 24                    ; of the answers
R_LEFT  = 32                    ; how many have not ended
R_WANTED = 40                   ; the one that its owner sleeps for, -1 = all of them, 0 = awake
R_BELL  = 48
R_CARD  = 56                    ; 1 = for the card (placa.inc),
R_HELD  = 64                    ; how many of its works wait there,
R_MORE  = 72                    ; the next row like this one,
R_OWNER = 80                    ; and the work that made it
R_SIZE  = 88

J_NEXT  = 0                     ; a work, while it is in line
J_PREV  = 8
J_ROW   = 16
J_CODE  = 24
J_ARGS  = 32                    ; for each argument, its type and its slot (32 bits each); before them, their bytes
J_STATE = 40                    ; 0 = in line, 1 = somebody has it, 2 = it ended, 3 = it waits for the card
J_ANSWER = 48
J_LINE  = 56
J_KIDS  = 64                    ; works that it hired and have not ended: it does not end before them
J_LEAVING = 72                  ; 1 = it only sleeps for them,
J_END   = 80                    ; and here
J_PARENT = 88                   ; who hired it. The main program has one of these too, without parent
J_CARD  = 96                    ; its translation for the card, 0 = none
J_VALUES = 104

H_BOX   = 0                     ; how one cabin holds a box of greetings,
H_FULL  = 8                     ; 1 = and it already has one in its hand:
H_VALUE = 16
H_OWNER = 24                    ; the work of that cabin
H_ASLEEP = 32                   ; 1 = it sleeps until somebody greets here
H_NEXT  = 40                    ; the others that hold the same box
H_PREV  = 48
H_SLOT  = 56                    ; of who made the box: its variable, and the next one that it made
H_MADE  = 64
H_SIZE  = 72

X_PLACES = 0                    ; the box: a ring that grows
X_CAP   = 8
X_FIRST = 16
X_COUNT = 24
X_HANDS = 32
X_TYPE  = 40
X_SIZE  = 48
RING_LEAST = 16                 ; places that it never gives back. Criterion, not a measurement.

M_NEXT  = 0                     ; who sleeps until somebody greets, in its own stack
M_HAND  = 8
M_TOLD  = 16                    ; 1 = it has it in its hand, 2 = nobody is left
M_BELL  = 24

macro crew_lock { lea rcx, [crew_gate]
  call [AcquireSRWLockExclusive] }
macro crew_unlock { lea rcx, [crew_gate]
  call [ReleaseSRWLockExclusive] }
macro crew_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 88
  and rsp, -16 }
macro crew_leave { lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }
macro bell where { lea rcx, [where]
  call [WakeConditionVariable] }

; rax = value, ecx = its type, edx = 1 if it is a structure without owner, r8d = line -> rax = the same, for another cabin
rt_give:
        cmp ecx, 0FFh
        ja .whole
        cmp ecx, 2
        je text_own
        test al, 1
        jz .end
        cmp ecx, 3
        jne big_clone
.end:   ret
.whole: test ecx, BOX_TYPE
        jnz .box
        test edx, edx
        jz rt_copy
        ret
.box:   mov rcx, [rax+H_BOX]
; rcx = box, r8d = line -> rax = one more that holds it, for now this cabin
box_hold:
        crew_enter
        mov rdi, rcx
        mov ecx, H_SIZE
        call take
        mov rsi, rax
        mov [rsi+H_BOX], rdi
        mov rcx, [rbx+CABIN]
        mov [rsi+H_OWNER], rcx
        crew_lock
        mov rax, [rdi+X_HANDS]
        mov [rsi+H_NEXT], rax
        test rax, rax
        jz .first
        mov [rax+H_PREV], rsi
.first: mov [rdi+X_HANDS], rsi
        crew_unlock
        mov rax, rsi
        crew_leave

; rax = what rt_give made, ecx = its type: nobody has it any more
let_value:
        cmp ecx, 0FFh
        ja .whole
        cmp ecx, 2
        je text_drop
        cmp ecx, 3
        je .end
        test al, 1
        jz .end
        dec rax
        jmp free_text
.end:   ret
.whole: test ecx, BOX_TYPE
        jz rt_free
        jmp box_leave

; ---------------------------------------------------------------- the crew. All of these with the lock taken

; The size of a trip comes from the door, and no clock is read: while somebody that was called gets up, another one works, and
; what it did until then is what a door costs in this processor, in works of these.

; rcx = bell that is going to ring: from here on, what somebody does is counted. One door at a time. Keeps rcx and rax.
door_rings:
        cmp [door_bell], 0
        jne .end
        mov rdx, [crew_seen]
        test rdx, rdx
        jz .end
        mov [door_bell], rcx
        mov [door_who], rdx
        mov rdx, [rdx+TALLY]
        mov [door_from], rdx
.end:   ret

; rcx = bell of who arrived
door_opens:
        cmp rcx, [door_bell]
        jne .end
        mov [door_bell], 0
        mov rdx, [door_who]
        test rdx, rdx
        jz .end                         ; it went to sleep too: nothing is known
        mov rdx, [rdx+TALLY]
        sub rdx, [door_from]
        mov rax, [crew_fit]
        shr rax, 1
        cmp rax, rdx
        cmovb rax, rdx
        mov [crew_fit], rax
        mov rax, [crew_load]            ; who had just gone to sleep comes at once and says too little: it goes down by halves at
        shr rax, 1                      ; most, as it goes up
        cmp rdx, rax
        cmovb rdx, rax
        cmp rdx, 1
        adc rdx, 0
        mov [crew_load], rdx
.end:   ret

; How many works in line are worth waking somebody up for -> rcx: one, or a trip while somebody owes a greeting. rax = the
; function of those works. Keeps the rest.
crew_worth:
        mov ecx, 1
        cmp [crew_owed], 0
        je .end
        cmp rax, [crew_code]
        cmove rcx, [crew_load]
.end:   ret

; There is work in line and a processor without rower: somebody gets up, or is hired. rcx = works for each one
crew_call:
        enter_api
        mov [rsp+48], rcx
.next:  mov rax, [crew_called]
        inc rax
        mul qword [rsp+48]
        cmp [crew_queued], rax
        jb .end
        mov rax, [crew_awake]
        cmp rax, [crew_most]
        jae .end
        inc [crew_awake]
        dec [crew_room]
        inc [crew_called]
        cmp [crew_idle], 0
        je .hire
        dec [crew_idle]
        inc [crew_rung]
        lea rcx, [crew_bell]
        call door_rings
        bell crew_bell
        jmp .next
.hire:  xor ecx, ecx
        mov rdx, [crew_area]
        mov r8d, 3000h                  ; MEM_COMMIT + MEM_RESERVE: Windows gives each page when it is touched
        mov r9d, 4
        call [VirtualAlloc]
        test rax, rax
        jz .full
        mov r9, rax
        xor ecx, ecx
        xor edx, edx
        lea r8, [rower]
        mov [rsp+32], rcx
        mov [rsp+40], rcx
        call [CreateThread]
        test rax, rax
        jz .full
        mov rcx, rax
        call [CloseHandle]
        jmp .next
.end:   leave_api
.full:  mov r8, [rbx+LINE]
        fail m_memory

; Nobody is awake, nothing is in line and nobody waits for something from outside: of the ones that sleep for a greeting, one
; is told that nobody is left. It has to be one that nobody else could greet, so in a chain the first one ends first, and what
; it says before ending still reaches the next. Who could: anybody else that holds the box and does not sleep there, except its
; own family upwards, which waits for it, unless they could be greeted from out of their family. If all of them have somebody,
; they wait for each other in a circle, and it is the first one that went to sleep.
crew_silence:
        mov rax, [crew_awake]
        or rax, [crew_outside]
        or rax, [crew_queued]
        jnz .end
        cmp [crew_mute], 0
        je .end
        push rsi
        lea rsi, [crew_mute]
.next:  mov rax, [rsi]
        test rax, rax
        jz .circle
        mov rcx, [rax+M_HAND]
        xor edx, edx
        call box_hope
        jz .chosen
        mov rsi, [rsi]
        jmp .next
.circle:
        lea rsi, [crew_mute]
.chosen:
        mov r9, rsi
        mov edx, 2
        call crew_tell
        pop rsi
.end:   ret

; rcx = how a cabin holds a box where it sleeps, edx = 1 to leave out its own family downwards -> zero flag set if nobody could
; greet there
box_hope:
        push rsi
        push rdi
        push r13
        mov rsi, rcx
        mov r13d, edx
        mov rdi, [rcx+H_BOX]
        mov rdi, [rdi+X_HANDS]
.next:  test rdi, rdi
        jz .end                         ; zero: none
        cmp qword [rdi+H_ASLEEP], 0
        jne .other
        mov rcx, [rsi+H_OWNER]
        mov rdx, [rdi+H_OWNER]
        cmp rcx, rdx
        je .other
        test r13d, r13d
        jz .up
        call is_family
        je .other
.up:    mov rcx, [rdi+H_OWNER]
        mov rdx, [rsi+H_OWNER]
        call is_family
        jne .end                        ; not zero: this one
        lea rax, [crew_mute]            ; where it sleeps, if it is for a greeting
.where: mov rax, [rax]
        test rax, rax
        jz .other
        mov r8, [rax+M_HAND]
        cmp [r8+H_OWNER], rcx
        jne .where
        mov rcx, r8
        mov edx, 1
        call box_hope
        jnz .end
.other: mov rdi, [rdi+H_NEXT]
        jmp .next
.end:   pop r13
        pop rdi
        pop rsi
        ret

; rcx, rdx = works -> zero flag set if the first one hired the second one, or who hired it... Keeps rcx.
is_family:
        mov rdx, [rdx+J_PARENT]
        test rdx, rdx
        jz .no
        cmp rdx, rcx
        jne is_family
        ret
.no:    or edx, 1
        ret

; r9 = the one before in the list of the ones that sleep, edx = what it is told: that one wakes up
crew_tell:
        enter_api
        mov rax, [r9]
        mov rcx, [rax+M_NEXT]
        mov [r9], rcx
        mov [rax+M_TOLD], rdx
        mov rcx, [rax+M_HAND]
        mov qword [rcx+H_ASLEEP], 0
        inc [crew_awake]
        dec [crew_room]
        lea rcx, [rax+M_BELL]
        call [WakeConditionVariable]
        leave_api

crew_asleep:                            ; this one stops computing
        call hand_in
        call crew_paid
        xor eax, eax
        cmp rbx, [crew_seen]
        jne .seen
        mov [crew_seen], rax
.seen:  cmp rbx, [door_who]
        jne .who
        mov [door_who], rax
.who:   dec [crew_awake]
        inc [crew_room]
        mov rax, [crew_first]
        test rax, rax
        jnz .line
        cmp [crew_mates], rax
        je crew_silence
        cmp [crew_owed], rax
        jne .end
        mov rcx, [crew_awake]
        cmp rcx, [crew_most]
        jae .end
        call share_hand
        mov rax, [crew_first]
        test rax, rax
        jz crew_silence
.line:
        mov rax, [rax+J_CODE]
        call crew_worth
        call crew_call
        jmp crew_silence
.end:   ret

; The line is empty: what some rower has in its hand and did not start goes there
share_hand:
        mov rcx, [crew_mates]
.next:  test rcx, rcx
        jz .end
        xor eax, eax
        cmp [rcx+HAND], rax
        je .other
        xchg [rcx+HAND], rax            ; its owner takes them one by one without the lock
        test rax, rax
        jnz hand_back
.other: mov rcx, [rcx+MATE]
        jmp .next
.end:   ret

crew_paid:                              ; this cabin owes nothing
        cmp qword [rbx+OWES], 0
        je .none
        mov qword [rbx+OWES], 0
        dec [crew_owed]
.none:  ret

; For who is in a loop that can be cut. Without the lock: they may be late, never wrong.
; -> rax = 1 if there is nothing new: nobody took the last part that it gave, and there is no processor without work, or there is
; something in line for it. If while a door opens more than one work like this is done, it is too small for looking.
rt_calm:
        mov rax, [rbx+GAVE]
        test rax, rax
        jz .idle
        cmp qword [rax+J_STATE], 0
        jne .news
.idle:  cmp [crew_room], 0
        jle .calm
        cmp [crew_fit], 0
        je .news
        mov rax, [rbx+CABIN]
        mov rax, [rax+J_CODE]
        cmp rax, [crew_code]
        je .calm
.news:  xor eax, eax
        ret
.calm:  mov eax, 1
        ret

; -> rax = 1, only once, if somebody took it
rt_taken:
        xor eax, eax
        mov rcx, [rbx+GAVE]
        test rcx, rcx
        jz .end
        cmp [rcx+J_STATE], rax
        je .end
        mov [rbx+GAVE], rax
        inc eax
.end:   ret

; Who hired in a loop is going to do something else: whatever is in line, others may do it. Keeps rax.
rt_greet:
        cmp qword [rbx+OWES], 0
        je .none
        push rax
        call .pay
        pop rax
.none:  ret
.pay:   crew_enter
        crew_lock
        call crew_paid
        mov ecx, 1
        call crew_call
        crew_unlock
        crew_leave

; rsi = work: goes in line, at the end
crew_push:
        mov rax, [crew_last]
        mov [rsi+J_PREV], rax
        mov qword [rsi+J_NEXT], 0
        lea rcx, [crew_first]
        test rax, rax
        cmovnz rcx, rax                 ; J_NEXT of the last one
        mov [rcx], rsi
        mov [crew_last], rsi
        inc [crew_queued]
        dec [crew_room]
        ret
; rsi = work in line: leaves it
crew_pull:
        mov rax, [rsi+J_NEXT]
        mov rcx, [rsi+J_PREV]
        lea rdx, [crew_first]
        test rcx, rcx
        cmovnz rdx, rcx
        mov [rdx], rax
        test rax, rax
        jz .last
        mov [rax+J_PREV], rcx
        jmp .out
.last:  mov [crew_last], rcx
.out:   dec [crew_queued]
        inc [crew_room]
        ret

; What this cabin finished is handed in, and what it did not start goes back to the start of the line. With the lock.
hand_in:
        cmp [crew_mates], 0
        je .out
        lea rcx, [crew_mates-MATE]
.mate:  mov rax, [rcx+MATE]
        test rax, rax
        jz .out
        cmp rax, rbx
        je .found
        mov rcx, rax
        jmp .mate
.found: mov rax, [rbx+MATE]
        mov [rcx+MATE], rax
.out:   push rsi
        push rdi
.done:  mov rsi, [rbx+DONE]
        test rsi, rsi
        jz .rest
        mov rax, [rsi+J_NEXT]
        mov [rbx+DONE], rax
        call work_ended
        jmp .done
.rest:  pop rdi
        pop rsi
        xor eax, eax
        cmp [rbx+HAND], rax
        je .none
        xchg [rbx+HAND], rax
        test rax, rax
        jnz hand_back
.none:  ret
; rax = works that somebody took and nobody started: to the start of the line
hand_back:
        push rsi
        push rdi
        mov rsi, rax
        mov rdi, [crew_first]
        mov [crew_first], rsi
        xor eax, eax
.back:  mov [rsi+J_PREV], rax
        mov qword [rsi+J_STATE], 0
        inc [crew_queued]
        dec [crew_room]
        mov rax, rsi
        mov rsi, [rsi+J_NEXT]
        test rsi, rsi
        jnz .back
        mov [rax+J_NEXT], rdi
        test rdi, rdi
        jz .last
        mov [rdi+J_PREV], rax
        jmp .end
.last:  mov [crew_last], rax
.end:   pop rdi
        pop rsi
        ret

; rsi = work that ended: who waits for it, for all its row or for all that it hired, wakes up
work_ended:
        enter_api
        mov [rsp+40], rdi
        mov rdi, [rsi+J_ROW]
        dec qword [rdi+R_LEFT]
        mov rax, [rdi+R_WANTED]
        test rax, rax
        jz .all
        cmp rax, rsi
        je .wanted
        inc rax
        jnz .all
        cmp qword [rdi+R_LEFT], 0
        jne .all
.wanted:
        mov qword [rdi+R_WANTED], 0
        inc [crew_awake]
        dec [crew_room]
        bell rdi+R_BELL
.all:   mov rdi, [rsi+J_PARENT]
        dec qword [rdi+J_KIDS]
        jnz .end
        cmp qword [rdi+J_LEAVING], 0
        je .end
        mov qword [rdi+J_LEAVING], 0
        inc [crew_awake]
        dec [crew_room]
        bell rdi+J_END
.end:   mov rdi, [rsp+40]
        leave_api

; The line is not empty: a trip starts -> rsi = the first work, and the rest in the hand
load_up:
        mov [crew_seen], rbx
        mov rsi, [crew_first]
        mov r8, [rsi+J_CODE]
        cmp r8, [crew_code]
        je .known
        mov [crew_code], r8
        mov [crew_load], 1
        mov [crew_fit], 0
        mov [door_who], 0               ; what was being counted were others
.known: mov rcx, [crew_load]
        mov r9, [crew_called]           ; the ones on their way have their part of the line,
        inc r9
        cmp [crew_owed], 0
        cmove r9, [crew_most]           ; and if nobody is still hiring, that is all there is: a part for each processor
        mov rax, [crew_queued]
        lea rax, [rax+r9-1]             ; rounded up
        xor edx, edx
        div r9
        cmp rcx, rax
        cmova rcx, rax
        mov r9, rsi
.take:  mov qword [rsi+J_STATE], 1
        dec [crew_queued]
        inc [crew_room]
        mov rax, rsi
        mov rsi, [rsi+J_NEXT]
        test rsi, rsi
        jz .last
        dec rcx
        jz .rest
        cmp r8, [rsi+J_CODE]
        je .take
.rest:  mov qword [rax+J_NEXT], 0
        mov qword [rsi+J_PREV], 0
        jmp .taken
.last:  mov [crew_last], rsi
.taken: mov [crew_first], rsi
        mov rsi, r9
        mov rax, [rsi+J_NEXT]
        mov [rbx+HAND], rax
        test rax, rax
        jz .one
        mov rax, [crew_mates]
        mov [rbx+MATE], rax
        mov [crew_mates], rbx
.one:   ret

; ---------------------------------------------------------------- a rower

rower:                                  ; rcx = its cabin
        push rbp
        mov rbp, rsp
        sub rsp, 64
        and rsp, -16
        mov rbx, rcx
        mov r12, [crew_texts]
        mov rdx, [crew_main]
        mov ecx, 7                      ; where it shows and reads, and the heap
.state: mov rax, [rdx+rcx*8]
        mov [rbx+rcx*8], rax
        dec ecx
        jnz .state
        call arena_init
        crew_lock
        dec [crew_called]
.next:
        mov rax, [crew_awake]
        cmp rax, [crew_most]
        ja .rest
        cmp [crew_first], 0
        je .rest
        call load_up
        crew_unlock
        mov qword [rsp+48], 0           ; how many it does in this trip
.work:  inc qword [rsp+48]
        mov rdx, [rsi+J_ARGS]
        mov rcx, [rdx]
        shr rcx, 3
.arg:   dec rcx
        js .ready
        mov eax, [rdx+rcx*8+12]
        mov r9, [rsi+rcx*8+J_VALUES]
        mov [rbx+rax], r9
        jmp .arg
.ready: mov [rbx+CABIN], rsi
        call qword [rsi+J_CODE]
        mov rsi, [rbx+CABIN]
        mov r8, [rsi+J_LINE]
        mov rcx, [rsi+J_ROW]
        mov ecx, [rcx+R_TYPE]
        cmp ecx, VOID_TYPE
        je .silent
        mov edx, 1
        call rt_give
        mov [rsi+J_ANSWER], rax
.silent:
        mov rdx, [rsi+J_ARGS]
        mov rdi, [rdx]
        shr rdi, 3
.let:   dec rdi
        js .free
        mov rdx, [rsi+J_ARGS]
        mov ecx, [rdx+rdi*8+8]
        mov rax, [rsi+rdi*8+J_VALUES]
        call let_value
        jmp .let
.free:  mov rax, [rbx+MADE]
        test rax, rax
        jz .left
        call box_leave                  ; the boxes that it made
        jmp .free
.left:  mov rax, [rbx+ABASE]
        mov [rbx+ATOP], rax
        call rt_flush                   ; what it showed, before anybody knows that it ended
        cmp qword [rsi+J_KIDS], 0
        je .alone
        call card_rest
        crew_lock
        mov rax, rsi
        call kids_sleep
        crew_unlock
.alone: mov rax, [rbx+DONE]
        mov [rsi+J_NEXT], rax
        mov [rbx+DONE], rsi
        mov rdi, [rsi+J_CODE]
        mov qword [rsi+J_STATE], 2      ; its answer can be read; the rest is told at the end of the trip
        inc qword [rbx+TALLY]
        mov rax, [rsp+48]
        cmp rax, [crew_load]            ; a door that opened meanwhile may have said that this was too much
        jb .go_on
        cmp rdi, [crew_code]
        je .over
.go_on: xor esi, esi
        xchg [rbx+HAND], rsi            ; who is left without work may have taken them
        test rsi, rsi
        jz .over
        mov rax, [rsi+J_NEXT]
        mov [rbx+HAND], rax
        jmp .work
.over:  crew_lock
        cmp qword [rbx+HAND], 0
        je .whole
        call hand_in
        mov ecx, 1                      ; for what went back
        call crew_call
        jmp .next
.whole: call hand_in
        mov rax, [crew_first]
        test rax, rax
        jz .rest
        cmp rdi, [crew_code]            ; others may be with another function
        jne .same
        mov rcx, [rsp+48]
        cmp rcx, [crew_load]            ; a whole trip, and there is more in line: nobody is without work, so the next one is
        jb .same                        ; twice as long, until some door says how much it is
        add rcx, rcx
        mov [crew_load], rcx
.same:  mov rax, [rax+J_CODE]
        call crew_worth
        cmp [crew_queued], rcx
        jae .next                       ; if not, who owes a greeting will greet
.rest:  inc [crew_idle]
        call crew_asleep
        cmp [crew_rung], 0              ; it may have been for itself
        jne .come
.sleep: lea rcx, [crew_bell]
        lea rdx, [crew_gate]
        mov r8d, -1
        xor r9d, r9d
        call [SleepConditionVariableSRW]
        cmp [crew_rung], 0
        je .sleep
.come:  lea rcx, [crew_bell]
        call door_opens
        dec [crew_rung]
        dec [crew_called]
        jmp .next

; rax = work, with the lock taken: sleeps until the ones that it hired have ended
kids_sleep:
        cmp qword [rax+J_KIDS], 0
        je .none
        push rsi
        mov rsi, rax
        enter_api
        mov qword [rsi+J_LEAVING], 1
        call crew_asleep
.sleep: lea rcx, [rsi+J_END]
        lea rdx, [crew_gate]
        mov r8d, -1
        xor r9d, r9d
        call [SleepConditionVariableSRW]
        cmp qword [rsi+J_LEAVING], 0
        jne .sleep
        leave
        pop rsi
.none:  ret

; ---------------------------------------------------------------- rows

; rdx = address of the variable, ecx = type of its answers, r8d = line: an empty row
rt_row:
        crew_enter
        mov rsi, rdx
        mov edi, ecx
        mov r13d, r8d
        xor r14d, r14d
        btr edi, 31                     ; it is for the card
        adc r14d, r14d
        xor eax, eax
        xchg rax, [rsi]
        call row_free
        mov ecx, R_SIZE
        mov r8d, r13d
        call take
        mov [rax+R_TYPE], rdi
        mov [rax+R_CARD], r14
        mov [rsi], rax
        crew_leave

row_free:                               ; rax = row or 0: when all have ended, everything goes back
        test rax, rax
        jz .none
        push rsi
        push rdi
        push r13
        mov rsi, rax
        mov rdx, rax
        call rt_row_wait
        mov r13, [rsi+R_COUNT]
.next:  dec r13
        js .end
        mov rax, [rsi+R_JOBS]
        mov rdi, [rax+r13*8]
        mov rcx, [rsi+R_TYPE]
        cmp ecx, VOID_TYPE
        je .job
        mov rax, [rdi+J_ANSWER]
        call let_value
.job:   mov rax, rdi
        call free_text
        jmp .next
.end:   mov rax, [rsi+R_JOBS]
        test rax, rax
        jz .own
        call free_text
.own:   mov rax, rsi
        pop r13
        pop rdi
        pop rsi
        jmp free_text
.none:  ret

; rcx = row, rdx = types and slots of the arguments (as a text), r9 = the function, r8d = line, and the arguments, as rt_give
; left them, pushed in order: a rower will do it. The first one is for who hires in each turn of a loop: it owes a greeting.
rt_hire_part:
        bts r8d, 30
        jmp rt_hire
rt_hire_more:
        bts r8d, 31
rt_hire:
        xor r10d, r10d
        jmp hire_so
rt_hire_card:                           ; r10 = its translation for the card, or 0
        cmp qword [rcx+R_CARD], 0
        je rt_hire
hire_so:
        crew_enter
        mov [rsp+72], r10
        mov rdi, rcx
        mov r13, rdx
        mov r14, r9
        mov [rsp+80], r8d
        btr r8d, 31
        btr r8d, 30
        mov r15d, r8d
        cmp qword [rbx+OUTLEN], 0       ; what was shown before goes before what it will show
        je .shown
        call flush_lines
.shown: mov rcx, [r13]
        add rcx, J_VALUES
        mov r8d, r15d
        call take
        mov rsi, rax
        mov [rsi+J_ROW], rdi
        mov [rsi+J_CODE], r14
        mov [rsi+J_ARGS], r13
        mov [rsi+J_LINE], r15
        mov rax, [rbx+CABIN]
        mov [rsi+J_PARENT], rax
        lea rdx, [rbp+16]               ; the last one
        mov rcx, [r13]
        shr rcx, 3
.arg:   dec rcx
        js .ready
        mov rax, [rdx]
        mov [rsi+rcx*8+J_VALUES], rax
        add rdx, 8
        test dword [r13+rcx*8+8], BOX_TYPE
        jz .arg
        mov [rax+H_OWNER], rsi
        jmp .arg
.ready: mov rcx, [rdi+R_COUNT]
        cmp rcx, [rdi+R_CAP]
        jb .room
        add rcx, rcx
        mov eax, 2
        cmovz rcx, rax
        mov [rdi+R_CAP], rcx
        shl rcx, 3
        mov rax, [rdi+R_JOBS]
        mov r8d, r15d
        call resize
        mov [rdi+R_JOBS], rax
        mov rcx, [rdi+R_COUNT]
.room:  mov rax, [rdi+R_JOBS]
        mov [rax+rcx*8], rsi
        inc qword [rdi+R_COUNT]
        mov [rbx+LINE], r15
        bt dword [rsp+80], 30
        jnc .others
        mov [rbx+GAVE], rsi
.others:
        crew_lock
        inc qword [rdi+R_LEFT]
        mov rax, [rsi+J_PARENT]
        inc qword [rax+J_KIDS]
        mov rcx, [rsp+72]
        mov [rsi+J_CARD], rcx
        test rcx, rcx
        jnz .hold
        call crew_push
        mov ecx, 1
        cmp dword [rsp+80], 0
        jge .call
        cmp qword [rbx+OWES], 0
        jne .owes
        mov qword [rbx+OWES], 1
        inc [crew_owed]
.owes:  mov rax, [rsi+J_CODE]
        call crew_worth
.call:  call crew_call
.held:  crew_unlock
        crew_leave
.hold:  mov qword [rsi+J_STATE], 3
        cmp qword [rdi+R_HELD], 0
        jne .another
        mov rax, [rbx+CABIN]
        mov [rdi+R_OWNER], rax
        mov rax, [card_held]
        mov [rdi+R_MORE], rax
        mov [card_held], rdi
.another:
        inc qword [rdi+R_HELD]
        jmp .held

; rdi = row, rax = the work that it waits for, or -1: sleeps until then. Uses rsi. The lock is taken, and stays so.
row_sleep:
        enter_api
        mov [rdi+R_WANTED], rax
        call crew_asleep
.sleep: cmp qword [rdi+R_WANTED], 0
        je .end
        lea rcx, [rdi+R_BELL]
        lea rdx, [crew_gate]
        mov r8d, -1
        xor r9d, r9d
        call [SleepConditionVariableSRW]
        jmp .sleep
.end:   leave_api

; rdx = row, rax = which, r8d = line -> rax = its answer, when it is there. A structure is a new one.
rt_answer:
        crew_enter
        mov rdi, rdx
        mov r15d, r8d
        test al, 1
        jnz no_place
        sar rax, 2
        dec rax
        cmp rax, [rdi+R_COUNT]
        jae no_place
        mov rcx, [rdi+R_JOBS]
        mov rsi, [rcx+rax*8]
        cmp qword [rdi+R_HELD], 0
        je .given
        call card_go
.given: cmp qword [rsi+J_STATE], 2      ; it is the last thing written
        je .there
        call flush_lines
        mov [rbx+LINE], r15
        crew_lock
        mov rax, [rsi+J_STATE]
        cmp eax, 2
        je .open
        test eax, eax
        jnz .wait
        cmp rsi, [crew_first]           ; somebody is stopped by it: it goes first
        je .wait
        call crew_pull
        mov rax, [crew_first]
        mov [rsi+J_NEXT], rax
        mov qword [rsi+J_PREV], 0
        mov [rax+J_PREV], rsi
        mov [crew_first], rsi
        inc [crew_queued]
        dec [crew_room]
.wait:  mov rax, rsi
        call row_sleep
.open:  crew_unlock
.there: mov rax, [rsi+J_ANSWER]
        cmp dword [rdi+R_TYPE], 0FFh
        jbe .end
        mov r8d, r15d
        call rt_copy
.end:   crew_leave

rt_row_count:                           ; rdx = row -> rax = its works
        mov rax, [rdx+R_COUNT]
        shl rax, 2
        ret

; rdx = row: sleeps until all have ended
rt_row_wait:
        crew_enter
        mov rdi, rdx
        cmp qword [rdi+R_COUNT], 0
        je .end
        cmp qword [rdi+R_HELD], 0
        je .given
        call card_go
.given: call flush_lines
        crew_lock
        cmp qword [rdi+R_LEFT], 0
        je .open
        mov rax, -1
        call row_sleep
.open:  crew_unlock
.end:   crew_leave

; The main program ends: first, all the works do
crew_finish:
        cmp [crew_on], 0
        je .none
        cmp rbx, [crew_main]
        jne .none
        crew_enter
        call card_rest
        crew_lock
        mov rax, [rbx+CABIN]
        call kids_sleep
        crew_unlock
        crew_leave
.none:  ret

; Around a wait for something from outside: the place of who sleeps is for another
crew_out:
        cmp [crew_on], 0
        je .none
        crew_enter
        crew_lock
        inc [crew_outside]
        call crew_asleep
        crew_unlock
        crew_leave
.none:  ret
crew_back:
        cmp [crew_on], 0
        je .none
        crew_enter
        crew_lock
        dec [crew_outside]
        inc [crew_awake]
        dec [crew_room]
        crew_unlock
        crew_leave
.none:  ret

crew_init:                              ; at the start of a program with rowers
        enter_api
        mov [crew_main], rbx
        mov [crew_texts], r12
        mov [crew_awake], 1
        lea rax, [crew_captain]
        mov [rbx+CABIN], rax
        mov ecx, 0FFFFh                 ; ALL_PROCESSOR_GROUPS
        call [GetActiveProcessorCount]
        mov [crew_most], rax
        lea rcx, [crew_name]            ; ADN_REMEROS: another number, for the tests
        lea rdx, [rsp+48]
        mov r8d, 8
        call [GetEnvironmentVariableA]
        dec eax
        cmp eax, 6
        ja .end
        lea rdx, [rsp+48]
        xor ecx, ecx
.digit: movzx eax, byte [rdx]
        inc rdx
        sub eax, '0'
        cmp eax, 9
        ja .read
        imul ecx, ecx, 10
        add ecx, eax
        jmp .digit
.read:  test ecx, ecx
        jz .end
        mov [crew_most], rcx
.end:   mov rcx, [crew_most]
        dec rcx
        mov [crew_room], rcx
        leave_api

; ---------------------------------------------------------------- greetings

; rdx = address of the variable, ecx = type, r8d = line: an empty box
rt_box:
        crew_enter
        mov rsi, rdx
        mov edi, ecx
        mov r13d, r8d
        mov ecx, X_SIZE
        call take
        mov [rax+X_TYPE], rdi
        mov rcx, rax
        mov r8d, r13d
        call box_hold
        mov [rax+H_SLOT], rsi
        mov rdi, rax
        mov rax, [rsi]
        test rax, rax
        jz .new
        call box_leave
.new:   mov [rsi], rdi
        mov rax, [rbx+MADE]
        mov [rdi+H_MADE], rax
        mov [rbx+MADE], rdi
        crew_leave

; rdi = box, rcx = new places: the ring, in order from the first
box_size:
        push rsi
        push r13
        mov r13, rcx
        shl rcx, 3
        call take
        mov rsi, [rdi+X_PLACES]
        mov r9, [rdi+X_FIRST]
        mov r10, [rdi+X_CAP]
        xor ecx, ecx
.next:  cmp rcx, [rdi+X_COUNT]
        jae .end
        cmp r9, r10
        jb .take
        sub r9, r10
.take:  mov rdx, [rsi+r9*8]
        mov [rax+rcx*8], rdx
        inc r9
        inc rcx
        jmp .next
.end:   mov [rdi+X_PLACES], rax
        mov [rdi+X_CAP], r13
        mov qword [rdi+X_FIRST], 0
        mov rax, rsi
        pop r13
        pop rsi
        test rax, rax
        jnz free_text
        ret

; rdi = box, rax = value: for the first one that sleeps for it, if there is one: carry set and it wakes up. Keeps rax.
box_hand:
        lea r9, [crew_mute]
.next:  mov rcx, [r9]
        test rcx, rcx
        jz .none
        mov rdx, [rcx+M_HAND]
        cmp [rdx+H_BOX], rdi
        je .found
        mov r9, rcx
        jmp .next
.found: mov [rdx+H_VALUE], rax
        mov qword [rdx+H_FULL], 1
        push rax
        mov edx, 1
        call crew_tell
        pop rax
        stc
        ret
.none:  clc
        ret

; rcx = how it holds the box, rax = value (from rt_give), r8d = line
rt_say:
        crew_enter
        mov rdi, [rcx+H_BOX]
        mov rsi, rax
        mov r13d, r8d
        crew_lock
        mov rax, rsi
        call box_hand
        jc .end
        mov rcx, [rdi+X_CAP]
        cmp rcx, [rdi+X_COUNT]
        ja .room
        add rcx, rcx
        mov eax, RING_LEAST
        cmovz rcx, rax
        mov r8d, r13d
        call box_size
.room:  mov rcx, [rdi+X_FIRST]
        add rcx, [rdi+X_COUNT]
        cmp rcx, [rdi+X_CAP]
        jb .put
        sub rcx, [rdi+X_CAP]
.put:   mov rax, [rdi+X_PLACES]
        mov [rax+rcx*8], rsi
        inc qword [rdi+X_COUNT]
.end:   crew_unlock
        crew_leave

; rsi = how it holds the box, r13d = line -> it has a greeting in its hand, or if nobody is left to send one, H_FULL is 0
box_fetch:
        cmp qword [rsi+H_FULL], 0
        jne .none
        push rbp
        mov rbp, rsp
        push rdi
        push rdi
        sub rsp, 80
        and rsp, -16
        mov rdi, [rsi+H_BOX]
.look:  crew_lock
        cmp qword [rdi+X_COUNT], 0
        jne .there
        cmp qword [rbx+OUTLEN], 0
        je .sleep
        crew_unlock                     ; it may be long: first, what it showed
        call rt_flush
        jmp .look
.sleep: lea rax, [crew_mute]            ; at the end of the ones that sleep
.last:  mov rcx, rax
        mov rax, [rax]                  ; M_NEXT
        test rax, rax
        jnz .last
        lea rax, [rsp+48]
        mov [rcx], rax
        mov qword [rax+M_NEXT], 0
        mov [rax+M_HAND], rsi
        mov qword [rax+M_TOLD], 0
        mov qword [rax+M_BELL], 0
        mov qword [rsi+H_ASLEEP], 1
        mov [rbx+LINE], r13
        call crew_asleep
.again: cmp qword [rsp+48+M_TOLD], 0
        jne .open
        lea rcx, [rsp+48+M_BELL]
        lea rdx, [crew_gate]
        mov r8d, -1
        xor r9d, r9d
        call [SleepConditionVariableSRW]
        jmp .again
.there: mov rcx, [rdi+X_FIRST]
        mov rax, [rdi+X_PLACES]
        mov rax, [rax+rcx*8]
        mov [rsi+H_VALUE], rax
        mov qword [rsi+H_FULL], 1
        inc rcx
        cmp rcx, [rdi+X_CAP]
        jb .first
        xor ecx, ecx
.first: mov [rdi+X_FIRST], rcx
        dec qword [rdi+X_COUNT]
        mov rcx, [rdi+X_CAP]            ; as the lists: at a quarter, half goes back
        cmp rcx, RING_LEAST
        jbe .open
        mov rax, [rdi+X_COUNT]
        shl rax, 2
        cmp rax, rcx
        ja .open
        shr rcx, 1
        mov r8d, r13d
        call box_size
.open:  crew_unlock
        lea rsp, [rbp-16]
        pop rdi
        pop rdi
        pop rbp
.none:  ret

; rdx = how it holds the box, r8d = line -> rax = how many greetings there are, at least one; 0 = nobody is left to send any
rt_heard:
        push rsi
        push r13
        mov rsi, rdx
        mov r13d, r8d
        call box_fetch
        mov rax, [rsi+H_FULL]
        test eax, eax
        jz .end
        mov rcx, [rsi+H_BOX]
        add rax, [rcx+X_COUNT]
.end:   shl rax, 2
        pop r13
        pop rsi
        ret

; rdx = how it holds the box, r8d = line -> rax = the oldest greeting, that leaves the box. A structure has no owner.
rt_greeting:
        push rsi
        push rdi
        push r13
        mov rsi, rdx
        mov r13d, r8d
        call box_fetch
        mov r8d, r13d
        cmp qword [rsi+H_FULL], 0
        je .none
        mov qword [rsi+H_FULL], 0
        mov rax, [rsi+H_VALUE]
        mov rcx, [rsi+H_BOX]
        mov ecx, [rcx+X_TYPE]
        cmp ecx, 0FFh
        ja .end
        cmp ecx, 2
        je .text
        test al, 1
        jz .end
        cmp ecx, 3
        je .end
        lea rsi, [rax-1]                ; it goes to the arena, as if it came from a sum
        mov rcx, [rsi]
        only_count rcx
        push rsi
        push rcx
        call arena_take
        pop rcx
        mov rdi, rax
        inc rcx
        rep movsq
        xchg rax, [rsp]
        call free_text
        pop rax
        inc rax
.end:   pop r13
        pop rdi
        pop rsi
        ret
.text:  mov rsi, rax
        if_written .end
        push rsi
        mov rcx, [rsi]
        add rcx, 7
        shr rcx, 3
        call arena_take
        mov rdi, rax
        xchg rax, [rsp]
        push rax
        call text_fill
        pop rax
        call text_drop
        pop rax
        jmp .end
.none:  fail m_silent

; rax = how a cabin holds a box: it does not any more. A greeting that it had in its hand goes back, the first one. If this one
; made it, its variable is empty.
box_leave:
        crew_enter
        mov rsi, rax
        mov r15, [rbx+LINE]
        mov rdi, [rsi+H_BOX]
        crew_lock
        cmp qword [rsi+H_FULL], 0
        je .empty
        mov rax, [rsi+H_VALUE]
        call box_hand
        jc .empty
        mov rcx, [rdi+X_CAP]
        cmp rcx, [rdi+X_COUNT]
        ja .room
        add rcx, rcx
        mov eax, RING_LEAST
        cmovz rcx, rax
        mov r8, r15
        call box_size
.room:  mov rcx, [rdi+X_FIRST]
        test rcx, rcx
        jnz .back
        mov rcx, [rdi+X_CAP]
.back:  dec rcx
        mov [rdi+X_FIRST], rcx
        inc qword [rdi+X_COUNT]
        mov rax, [rsi+H_VALUE]
        mov rdx, [rdi+X_PLACES]
        mov [rdx+rcx*8], rax
.empty: mov rax, [rsi+H_NEXT]
        mov rcx, [rsi+H_PREV]
        lea rdx, [rdi+X_HANDS-H_NEXT]
        test rcx, rcx
        cmovnz rdx, rcx
        mov [rdx+H_NEXT], rax
        test rax, rax
        jz .out
        mov [rax+H_PREV], rcx
.out:   xor r14d, r14d
        cmp [rdi+X_HANDS], r14
        sete r14b
        crew_unlock
        mov rax, [rsi+H_SLOT]
        test rax, rax
        jz .given
        mov qword [rax], 0
        lea rcx, [rbx+MADE-H_MADE]
.mine:  mov rax, rcx
        mov rcx, [rcx+H_MADE]
        cmp rcx, rsi
        jne .mine
        mov rcx, [rsi+H_MADE]
        mov [rax+H_MADE], rcx
.given:
        test r14d, r14d
        jz .own
        mov r13, [rdi+X_COUNT]          ; nobody has it: what nobody heard goes with it
.value: dec r13
        js .places
        mov rcx, [rdi+X_FIRST]
        add rcx, r13
        cmp rcx, [rdi+X_CAP]
        jb .in
        sub rcx, [rdi+X_CAP]
.in:    mov rax, [rdi+X_PLACES]
        mov rax, [rax+rcx*8]
        mov rcx, [rdi+X_TYPE]
        call let_value
        jmp .value
.places:
        mov rax, [rdi+X_PLACES]
        test rax, rax
        jz .box
        call free_text
.box:   mov rax, rdi
        call free_text
.own:   mov rax, rsi
        call free_text
        crew_leave
