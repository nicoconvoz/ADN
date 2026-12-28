; Large works, cut by themselves: the other half of the idea of Nicolas Astorga for the small ones (remeros.inc). A function that
; some rower will do, if it has a loop that only adds:
;       G i H< n ... Z t t BJ something A ... Z i i BJ 1 A TAA
; reads a sluice in each turn, crew_room: how many processors there are, less who computes and less the works in line. It is
; always there, goes up when one of those leaves and down when it comes, so reading it is all that it costs. If there is room,
; somebody else gets half of what is left, which will be cut in the same way. Nobody says in how many parts, and with everybody
; busy it is never cut. The sluice is also an idea of Nicolas Astorga.
; No clock is read. Who gave a part goes on, and the turns that it does until somebody takes it are what a door costs, in turns of
; this loop and in this processor: less than two doors are not worth it.
; If the turns are short, with no loops and no calls inside, it reads the sluice every FIRST_TURNS: a condition more in each turn
; takes away what makes those loops fast, and they were up to four times slower.
;
; The turns of such a loop do not depend on each other: from outside it only moves its number, once in each turn and always the
; same, and totals of integers that nobody reads there. It shows, asks, writes and greets nothing, not even in the functions that
; it calls, and nothing leaves it halfway. So whoever does a turn, and when, the totals are the same.
;
; When the first pass finds one, the function is written again with one more before it, which does the loop from a number to
; another and gives its totals:
;       M part L i INT, end INT, door INT, what it reads... A   Z t 0 A   FR parts INT A   Z s i A
;       G i H< end
;           G i H< end C there is no room ... TAA
;           S the last part was taken T   door is at least (i JB s) JO step
;           KR there is nothing new T
;           KR end JB i H> door BO 2 BO step T
;               Z m i BJ ((end JB i) JO 2 BO step) BO step A   FB parts MI part (m, end, door, ...) A   Z end m A   Z s i A
;           DE G i H< end ... TAA
;           TAA
;       TAA
;       and adds what the parts answer
; In its place, the function does the loop as always until there is news, or FIRST_TURNS, and calls that one if there is something
; left: small works do not pay for any of this, and the ones that fit several times in a door never look (rt_calm).
; Lists are not copied for the parts: this function waits for them and nobody writes there meanwhile.

FIRST_TURNS = 16384             ; the ones done before all that, if the turns are short: no loops and no calls inside. Measured
                                ; from 64 to 16384: getting ready to cut costs about 1 microsecond, and with this many it is
                                ; at most a 5 %. At 100 cycles each, what is never cut lasts less than half a millisecond.

U_VAR   = 0                     ; a variable from outside: where it is in vars,
U_READS = 4                     ; times that it is written there without being a sum,
U_SUMS  = 8                     ; and sums
U_SIZE  = 12

Q_FROM  = 0                     ; a loop to cut: from its G
Q_TO    = 8                     ; to after its TAA
Q_TEXT  = 16                    ; what goes in its place
Q_LEN   = 24
Q_LINE  = 28                    ; of the G
Q_AFTER = 32                    ; of the TAA
Q_SIZE  = 40

; Before the tables: which functions are given to rowers, and room for what will be written
cut_prepare:
        mov rcx, [src_len]
        lea rcx, [rcx*2+64]             ; FB a MI b takes at least 9 bytes
        call reserve
        mov [hired_names], rax
        xor ebx, ebx                    ; words seen of  FB name MI name
        call rewind
.word:  mov eax, [tok]
        cmp eax, K_EOF
        je .read
        cmp eax, K_FB
        jne .no_start
        mov ebx, 1
        jmp .next
.no_start:
        mov ecx, K_NAME
        cmp ebx, 2
        jne .which
        mov ecx, K_MI
.which: test ebx, ebx
        jz .next
        inc ebx
        cmp eax, ecx
        cmovne ebx, [zero_word]
        cmp ebx, 4
        jne .next
        xor ebx, ebx
        mov eax, [nhired]
        inc [nhired]
        shl rax, 4
        add rax, [hired_names]
        mov rcx, [tok_ptr]
        mov [rax], rcx
        mov ecx, [tok_len]
        mov [rax+8], rcx
.next:  call next_token
        jmp .word
.read:  mov rax, [src_len]
        mov [cut_room], rax
        cmp [nhired], 0
        je .end
        xor ebx, ebx                    ; 1 = in one of those functions
        call rewind
.again: mov eax, [tok]
        cmp eax, K_EOF
        je .end
        cmp eax, K_M
        jne .inside
        call next_token
        call is_hired
.inside:
        test ebx, ebx
        jz .past
        mov eax, [tok_len]              ; its words up to twice more, and its names a few times: each one has a space
        inc eax
        shl eax, 4
        cmp [tok], K_G
        jne .word_room
        add eax, 4096                   ; what is written for each loop
.word_room:
        add [cut_room], rax
.past:  call next_token
        jmp .again
.end:   ret

; Is the current token the name of a function given to rowers? -> ebx = 1 or 0
is_hired:
        mov ebx, [nhired]
        mov r10, [hired_names]
.name:  test ebx, ebx
        jz .end
        mov ecx, [r10+8]
        cmp ecx, [tok_len]
        jne .other
        push rsi rdi
        mov rsi, [r10]
        mov rdi, [tok_ptr]
        repe cmpsb
        pop rdi rsi
        je .yes
.other: add r10, 16
        dec ebx
        jmp .name
.yes:   mov ebx, 1
.end:   ret

; At the M of a function: may its loops be cut?
cut_ask:
        mov [cut_able], 0
        mov [ncuts], 0
        cmp [cut_skip], 0
        je .look
        dec [cut_skip]
        ret
.look:  cmp [nhired], 0
        je .end
        push rbx
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call next_token
        call is_hired
        mov [cut_able], ebx
        mov rdx, rsp
        call load_place
        add rsp, 64
        pop rbx
        cmp [cut_able], 0
        je .end
        cmp [cut_uses], 0
        jne .end
        mov ecx, U_SIZE
        call reserve_table
        mov [cut_uses], rax
        mov rcx, [cut_room]
        call reserve
        mov [cut_list], rax
.end:   ret

; In the first pass, after a loop: r12 = the place of its G
find_cut:
        cmp [cut_able], 0
        je .out
        cmp [depth], 0
        jne .out
        push rbx rsi rdi r13 r14 r15
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .read
        jc .end
        call write_cut
.end:   mov rdx, rsp
        call load_place
        add rsp, 64
        pop r15 r14 r13 rdi rsi rbx
        mov rdx, r12
.out:   ret

.read:  mov [ncut_uses], 0
        mov [cut_heavy], 0
        mov [cut_step], 0
        mov [cut_end], 0
        mov rdx, r12
        call load_place
        mov rax, [tok_ptr]
        mov [cut_from], rax
        mov eax, [tok_line]
        mov [cut_line], eax
        call next_token                 ; its number
        call outer_name
        jc .no
        cmp dword [rax+V_TYPE], T_INT
        jne .no
        mov [cut_counter], rax
        call next_token
        cmp [tok], K_CMP
        jne .no
        mov eax, dword [tok_val]
        mov [cut_way], eax
        sub eax, 0Ch                    ; H< H>= H<= H> are 0Ch to 0Fh
        cmp eax, 3
        ja .no
        call next_token                 ; how far it goes
        mov rax, [tok_ptr]
        mov [cut_limit], rax
        mov eax, [tok_len]
        mov [cut_limit_len], eax
        cmp [tok], K_NUM
        je .limit
        call outer_name
        jc .no
        cmp dword [rax+V_TYPE], T_INT
        jne .no
        cmp rax, [cut_counter]
        je .no
        mov [cut_end], rax
.limit: call next_token
        mov rax, [tok_ptr]
        mov [cut_body], rax
        mov eax, [tok_line]
        mov [cut_body_line], eax
        mov eax, [tok]                  ; and nothing else in the condition
        sub eax, K_FIRST
        cmp eax, K_LAST - K_FIRST
        ja .no
        xor r13d, r13d                  ; blocks open inside
.word:  mov eax, [tok]
        cmp eax, K_WORD
        jb .plain
        cmp eax, K_G
        je .loop
        cmp eax, K_S
        je .open
        cmp eax, K_U
        je .open
        cmp eax, K_TAA
        je .close
        cmp eax, K_Z
        je .let
        cmp eax, K_MI
        je .call
        cmp eax, K_LF
        je .place
        cmp eax, K_FH
        je .size
        mov rcx, CUT_WORDS
        bt rcx, rax
        jnc .no
.next:  call next_token
        jmp .word
.plain: cmp eax, K_EOF
        je .no
        cmp eax, K_NAME
        jne .next
        call .used
        jc .no
        jmp .next
.loop:  mov [cut_heavy], 1
.open:  inc r13d
        jmp .next
.close: dec r13d
        jns .next
        mov rax, [tok_ptr]
        mov [cut_to], rax
        mov eax, [tok_line]
        mov [cut_after], eax
        cmp [cut_step], 0
        je .no
        mov ebx, [ncut_uses]            ; what it adds, nobody reads it there; the rest has to be something that can be given
        mov r8, [cut_uses]
        xor ecx, ecx                    ; totals
.check: dec ebx
        js .checked
        mov eax, [r8+U_VAR]
        add rax, [vars]
        mov edx, [rax+V_TYPE]
        cmp dword [r8+U_SUMS], 0
        je .given
        inc ecx
        cmp dword [r8+U_READS], 0
        jne .no
        cmp rax, [cut_end]
        je .no
        jmp .right
.given: cmp edx, 0FFh
        jbe .right
        cmp edx, 3FFh                   ; lists, matrices and one more
        ja .no
        cmp dl, T_DEC
        je .no
.right: add r8, U_SIZE
        jmp .check
.checked:
        test ecx, ecx
        jz .no
        clc
        ret

.let:   call next_token
        call outer_name
        jc .next                        ; it was born inside
        cmp rax, [cut_counter]
        je .step
        cmp dword [rax+V_TYPE], T_INT
        jne .no
        mov rbx, rax
        call next_token
        call outer_name
        jc .no
        cmp rax, rbx
        jne .no
        call next_token
        cmp [tok], K_BJ
        je .sum
        cmp [tok], K_JB
        jne .no
.sum:   mov rax, rbx
        call .entry
        inc dword [rdx+U_SUMS]
        jmp .next
.step:  test r13d, r13d                 ; once, and in every turn
        jnz .no
        cmp [cut_step], 0
        jne .no
        call next_token
        call outer_name
        jc .no
        cmp rax, [cut_counter]
        jne .no
        call next_token
        mov eax, K_BJ
        mov ecx, K_JB
        test [cut_way], 1
        cmovnz eax, ecx
        cmp [tok], eax
        jne .no
        call next_token
        cmp [tok], K_NUM
        jne .no
        cmp [tok_big], 0
        jne .no
        mov rax, [tok_val]
        cmp rax, 1
        jl .no
        cmp rax, 7FFFFFFFh / FIRST_TURNS        ; it is written with 32 bits
        ja .no
        mov [cut_step], eax
        call next_token
        cmp [tok], K_A
        jne .no
        jmp .next

.call:  mov [cut_heavy], 1
        call next_token
        cmp [tok], K_NAME
        jne .no
        call find_func
        test rax, rax
        jz .no
        cmp dword [rax+F_NOISY], 0
        jne .no
        jmp .next
.size:  call next_token
        cmp [tok], K_OPEN
        jne .structure
.place: call next_token
.structure:                             ; of a list, not of a file or a row
        call outer_name
        jc .no
        cmp dword [rax+V_TYPE], 0FFh
        jbe .no
        jmp .word

.used:                                  ; the current name is read. Carry flag set if it cannot be
        call outer_name
        jc .inner
        cmp rax, [cut_counter]
        je .inner
        call .entry
        inc dword [rdx+U_READS]
.inner: clc
        ret
.no:    stc
        ret

.entry:                                 ; rax = variable -> rdx = its entry
        sub rax, [vars]
        mov ecx, [ncut_uses]
        mov rdx, [cut_uses]
.each:  test ecx, ecx
        jz .new
        cmp [rdx+U_VAR], eax
        je .there
        add rdx, U_SIZE
        dec ecx
        jmp .each
.new:   inc [ncut_uses]
        mov [rdx+U_VAR], eax
        mov dword [rdx+U_READS], 0
        mov dword [rdx+U_SUMS], 0
.there: ret

outer_name:                             ; the current word is a variable from outside the loop -> rax. If not, carry flag set
        cmp [tok], K_NAME
        jne .no
        call find_var
        test rax, rax
        jz .no
        clc
        ret
.no:    stc
        ret

; Words that a turn may have, besides those that find_cut looks at
CUT_WORDS = \
  (1 shl K_T) or (1 shl K_Y) or (1 shl K_X) or (1 shl K_A) or (1 shl K_C) or (1 shl K_P) or \
  (1 shl K_KR) or (1 shl K_DE) or (1 shl K_NQ) or (1 shl K_BJ) or (1 shl K_JB) or (1 shl K_BO) or \
  (1 shl K_JO) or (1 shl K_OJ) or (1 shl K_INT) or (1 shl K_TX) or (1 shl K_LOG) or (1 shl K_NOUGHT) or \
  (1 shl K_OB) or (1 shl K_DEC) or (1 shl K_TIMES) or (1 shl K_WHOLE) or (1 shl K_RZ)

; ---------------------------------------------------------------- what is written

macro say [item] {
  common
  local .text, .past
  jmp .past
.text db item, 0
.past: lea rdx, [.text]
  call put_z }
macro hidden letter { mov al, letter
  call put_cut_name }

put_cut_name:                           ; al = letter
        mov byte [nest_name], 1
        mov [nest_name+1], al
        lea rdx, [nest_name]
        mov ecx, 2
        call put_text
        mov eax, [cut_id]
        jmp put_number
put_variable:                           ; rax = variable
        mov rdx, [rax+V_NAME]
        mov ecx, [rax+V_LEN]
        call put_text
        say ' '
        ret
put_cut_counter:
        mov rax, [cut_counter]
        jmp put_variable
put_cut_limit:
        mov rdx, [cut_limit]
        mov ecx, [cut_limit_len]
        call put_text
        say ' '
        ret
put_cut_step:
        mov eax, [cut_step]
        jmp put_number
put_onward:                             ; the way of its number, and the other one
        test [cut_way], 1
        jnz put_minus
put_plus:
        say 'BJ '
        ret
put_back:
        test [cut_way], 1
        jnz put_plus
put_minus:
        say 'JB '
        ret
put_before:                             ; not there yet, and beyond
        test [cut_way], 1
        jnz put_more
put_less:
        say 'H< '
        ret
put_beyond:
        test [cut_way], 1
        jnz put_less
put_more:
        say 'H> '
        ret
put_included:                           ; edx = 0 forward or 1 back: the next one, if the end is included
        mov eax, [cut_way]
        sub eax, 0Dh                    ; H>= and H<= are 0Dh and 0Eh
        cmp eax, 1
        ja .end
        test edx, edx
        jnz .back
        call put_onward
        jmp .one
.back:  call put_back
.one:   say '1 '
.end:   ret
put_way:                                ; its comparison
        mov eax, [cut_way]
        lea rdx, [ways+rax*4-0Ch*4]
        mov ecx, 4
        jmp put_text
put_left:                               ; how much is left up to the end of the part
        test [cut_way], 1
        jnz .down
        hidden 'e'
        call put_minus
        jmp put_cut_counter
.down:  call put_cut_counter
        call put_minus
        hidden 'e'
        ret
put_body:
        mov eax, [cut_body_line]
        call put_line
        mov rdx, [cut_body]
        mov rcx, [cut_to]
        sub rcx, rdx
        call put_text
        say ' TAA '
        ret
put_type:                               ; rax = variable
        mov eax, [rax+V_TYPE]
        push rax
        mov ecx, eax
        shr ecx, 8
        jz .single
        push rcx
        say 'F'
        pop rcx
.dims:  push rcx
        say 'I'
        pop rcx
        loop .dims
        say ' '
.single:
        pop rax
        movzx eax, al
        lea rdx, [t_cut_int]
        cmp eax, T_INT
        je put_z
        lea rdx, [t_cut_tx]
        cmp eax, T_TX
        je put_z
        lea rdx, [t_cut_log]
        cmp eax, T_LOG
        je put_z
        lea rdx, [t_cut_dec]
        jmp put_z

; For each total (edx = 1) or each other variable (edx = 0), calls r15 with rax = the variable and r14d = its order, from 1
each_use:
        push rbx r13
        mov r13d, edx
        xor r14d, r14d
        xor ebx, ebx
.next:  cmp ebx, [ncut_uses]
        jae .end
        imul eax, ebx, U_SIZE
        inc ebx
        add rax, [cut_uses]
        xor ecx, ecx
        cmp dword [rax+U_SUMS], 0
        setne cl
        cmp ecx, r13d
        jne .next
        mov eax, [rax+U_VAR]
        add rax, [vars]
        inc r14d
        call r15
        jmp .next
.end:   pop r13 rbx
        ret
macro each_total routine { mov edx, 1
  lea r15, [routine]
  call each_use }
macro each_read routine { xor edx, edx
  lea r15, [routine]
  call each_use }

put_input:
        push rax
        say ', '
        mov rax, [rsp]
        call put_variable
        pop rax
        jmp put_type
put_argument:
        push rax
        say ', '
        pop rax
        jmp put_variable
put_zero:
        push rax
        say 'Z '
        pop rax
        call put_variable
        say '0 A '
        ret
put_gather:                             ; the answer, from q
        push rax
        say 'Z '
        mov rax, [rsp]
        call put_variable
        pop rax
        call put_variable
        say 'BJ '
        cmp [cut_totals], 1
        je .single
        say 'LF '
        hidden 'q'
        mov eax, r14d
        call put_number
        jmp .end
.single:
        hidden 'q'
.end:   say 'A '
        ret
put_answer:
        push rax
        say 'FB '
        hidden 'q'
        pop rax
        call put_variable
        say 'A '
        ret
put_nothing:
        mov [cut_totals], r14d
        mov [cut_total], rax
        ret

put_part_end:
        hidden 'e'
        ret
put_first_look:                         ; turns: one, or if they are short, the ones that pay for looking
        mov eax, FIRST_TURNS
        cmp [cut_heavy], 0
        mov ecx, 1
        cmovne eax, ecx
        jmp put_number
; Some turns without looking, up to the end that r15 writes
put_stretch:
        cmp [cut_heavy], 0
        je .short
        say 'G '                        ; long turns: it looks at the sluice in each one
        call put_cut_counter
        call put_way
        call r15
        say 'C ', 7, ' '
        jmp put_body
.short: say 'Z '
        hidden 'm'
        call put_cut_counter
        call put_onward
        mov eax, [cut_step]
        imul eax, eax, FIRST_TURNS
        call put_number
        say 'A S '
        hidden 'm'
        call put_beyond
        call r15
        say 'T Z '
        hidden 'm'
        call r15
        xor edx, edx
        call put_included
        say 'A TAA G '
        call put_cut_counter
        call put_before
        hidden 'm'
        jmp put_body
put_since:                              ; how far it went since the last news
        say '('
        test [cut_way], 1
        jnz .down
        call put_cut_counter
        call put_minus
        hidden 's'
        jmp .end
.down:  hidden 's'
        call put_minus
        call put_cut_counter
.end:   say ') '
        ret

; From what find_cut read: the function, at the end of the ones before, and what goes in the place of the loop
write_cut:
        cmp [cut_helpers], 0
        jne .room
        mov rcx, [cut_room]
        call reserve
        mov [cut_helpers], rax
        mov rcx, [cut_room]
        call reserve
        mov [cut_places], rax
.room:  cmp [ncuts], 0
        jne .more
        mov [cut_helpers_len], 0
        mov [cut_places_len], 0
.more:  inc [nest_ids]
        mov eax, [nest_ids]
        mov [cut_id], eax
        each_total put_nothing
        mov rax, [cut_helpers]
        mov [nest_out], rax
        mov rdi, [cut_helpers_len]
        mov eax, [cut_line]
        call put_line
        say 'M '
        hidden 'h'
        say 'L '
        call put_cut_counter
        say 'INT, '
        hidden 'e'
        say 'INT, '
        hidden 'g'
        say 'INT'
        each_read put_input
        say ' A '
        each_total put_zero
        say 'FR '
        hidden 'p'
        cmp [cut_totals], 1
        je .single
        say 'FI '
.single:
        say 'INT A Z '
        hidden 's'
        call put_cut_counter
        say 'A G '
        call put_cut_counter
        call put_way
        hidden 'e'
        lea r15, [put_part_end]
        call put_stretch
        say 'S ', 6, ' T Z '
        hidden 'd'
        call put_since
        say 'JO '
        call put_cut_step
        say 'A S '
        hidden 'd'
        say 'H> '
        hidden 'g'
        say 'T Z '
        hidden 'g'
        hidden 'd'
        say 'A TAA KR ', 7, ' T Z '
        hidden 's'
        hidden 's'
        say 'A KR '
        call put_left
        say 'H> '
        hidden 'g'
        say 'BO '
        mov eax, [cut_step]
        add eax, eax
        call put_number
        say 'T Z '
        hidden 'm'
        call put_cut_counter
        call put_onward
        say '(('
        call put_left
        say ') JO '
        mov eax, [cut_step]
        add eax, eax
        call put_number
        say 'BO '
        call put_cut_step
        say ') A FB '
        hidden 'p'
        say 'MI '
        hidden 'h'
        say '('
        hidden 'm'
        say ', '
        hidden 'e'
        say ', '
        hidden 'g'
        each_read put_argument
        say ') A Z '
        hidden 'e'
        hidden 'm'
        mov edx, 1
        call put_included
        say 'A Z '
        hidden 's'
        call put_cut_counter
        say 'A DE G '                   ; what is left does not pay for a door
        call put_cut_counter
        call put_way
        hidden 'e'
        call put_body
        say 'TAA TAA Z '
        hidden 'i'
        say '1 A G '
        hidden 'i'
        say 'H<= FH '
        hidden 'p'
        say 'Z '
        hidden 'q'
        say 'LF '
        hidden 'p'
        hidden 'i'
        say 'A '
        each_total put_gather
        say 'Z '
        hidden 'i'
        hidden 'i'
        say 'BJ 1 A TAA S '
        say 6, ' T Z '                  ; nobody takes parts of this one any more
        hidden 's'
        hidden 's'
        say 'A TAA '
        cmp [cut_totals], 1
        je .one
        say 'FI '
        hidden 'q'
        say 'INT A '
        each_total put_answer
        say 'TAG '
        hidden 'q'
        jmp .answered
.one:   say 'TAG '
        mov rax, [cut_total]
        call put_variable
.answered:
        say 'A ', 10
        mov [cut_helpers_len], rdi

        mov rax, [cut_places]
        mov [nest_out], rax
        mov rdi, [cut_places_len]
        mov ebx, edi
        cmp [cut_heavy], 0
        je .light
        say 'Z '                        ; as always until somebody has nothing to do
        hidden 's'
        call put_cut_counter
        say 'A G '
        call put_cut_counter
        call put_way
        call put_cut_limit
        say 'C ', 7, ' '
        lea r15, [put_cut_limit]
        call put_stretch
        say 'TAA '
        jmp .large
.light: say 'Z '                        ; short turns: looking would cost more than them
        hidden 'm'
        call put_cut_counter
        call put_onward
        mov eax, [cut_step]
        imul eax, eax, FIRST_TURNS
        call put_number
        say 'A S '
        hidden 'm'
        call put_beyond
        call put_cut_limit
        say 'T Z '
        hidden 'm'
        call put_cut_limit
        xor edx, edx
        call put_included
        say 'A TAA G '
        call put_cut_counter
        call put_before
        hidden 'm'
        call put_body
.large: say 'S '
        call put_cut_counter
        call put_way
        call put_cut_limit
        say 'T Z '
        hidden 'q'
        say 'MI '
        hidden 'h'
        say '('
        call put_cut_counter
        say ', '
        call put_cut_limit
        say ', '
        call put_first_look
        each_read put_argument
        say ') A '
        each_total put_gather
        say 'Z '                        ; and its number, where it would be
        call put_cut_counter
        call put_cut_counter
        call put_onward
        say '(('
        test [cut_way], 1
        jnz .down
        call put_cut_limit
        call put_minus
        call put_cut_counter
        jmp .distance
.down:  call put_cut_counter
        call put_minus
        call put_cut_limit
.distance:
        say 'BJ '
        mov ecx, [cut_step]
        dec ecx
        mov eax, [cut_way]
        sub eax, 0Dh
        cmp eax, 1
        ja .strict
        inc ecx
.strict:
        mov eax, ecx
        call put_number
        say ') JO '
        call put_cut_step
        say 'BO '
        call put_cut_step
        say ') A TAA '
        mov [cut_places_len], rdi

        mov eax, [ncuts]
        inc [ncuts]
        imul eax, eax, Q_SIZE
        add rax, [cut_list]
        mov rcx, [cut_from]
        mov [rax+Q_FROM], rcx
        mov rcx, [cut_to]
        add rcx, 3                      ; TAA
        mov [rax+Q_TO], rcx
        mov ecx, ebx
        add rcx, [cut_places]
        mov [rax+Q_TEXT], rcx
        sub edi, ebx
        mov [rax+Q_LEN], edi
        mov ecx, [cut_line]
        mov [rax+Q_LINE], ecx
        mov ecx, [cut_after]
        mov [rax+Q_AFTER], ecx
        ret

; The function that starts at the current M had loops to cut: the program is written again from there on, and this is read
; before it. Carry flag set if there was no room, and then nothing changes.
cut_apply:
        push rbx rdi r13 r14
        mov eax, [ncuts]
        imul eax, eax, 48               ; lines
        add rax, [cut_helpers_len]
        add rax, [cut_places_len]
        mov rcx, [src]
        add rcx, [src_len]
        sub rcx, [tok_ptr]
        lea rax, [rax+rcx+64]
        cmp rax, [cut_room]
        ja .no
        mov rcx, rax
        lea rcx, [rcx+16]
        call reserve
        mov [nest_out], rax
        xor edi, edi
        mov rdx, [cut_helpers]
        mov rcx, [cut_helpers_len]
        call put_text
        mov eax, [tok_line]
        call put_line
        mov rbx, [tok_ptr]
        mov r13, [cut_list]
        mov r14d, [ncuts]
.next:  mov rdx, rbx
        mov rcx, [r13+Q_FROM]
        sub rcx, rdx
        call put_text
        mov eax, [r13+Q_LINE]
        call put_line
        mov rdx, [r13+Q_TEXT]
        mov ecx, [r13+Q_LEN]
        call put_text
        mov eax, [r13+Q_AFTER]
        call put_line
        mov rbx, [r13+Q_TO]
        add r13, Q_SIZE
        dec r14d
        jnz .next
        mov rdx, rbx
        mov rcx, [src]
        add rcx, [src_len]
        sub rcx, rdx
        call put_text
        mov [src_len], rdi
        mov rax, [nest_out]
        mov [src], rax
        mov rsi, rax
        mov [nested], 1
        mov eax, [ncuts]
        add [total_funcs], eax
        inc eax
        mov [cut_skip], eax
        call next_token
        clc
        jmp .end
.no:    stc
.end:   pop r14 r13 rdi rbx
        ret
