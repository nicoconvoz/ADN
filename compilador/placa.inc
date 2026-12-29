; The video card: rows of works that are done there, thousands at the same time. Only OpenCL.dll is asked for, which comes with
; the driver, and only when the first answer is needed.
;
; A row for the card (R_CARD) keeps its works without giving them to anybody (J_STATE = 3), because the card takes the same for one
; as for thousands. When somebody asks for an answer, or sleeps until all have ended, or whoever hired them ends, they all go.
; Each work brings its translation (placa_compilador.inc). What the card does not do is put in line for the rowers, and the answer is
; the same: works without translation, with integers that do not fit in 64 bits, or all of them if there is no card.
;
; The card also draws the screen, so nobody keeps it: a work goes in stretches. If they take less than SHORT, the next one has twice as
; many turns, and if they take more than LONG, half. Windows waits 2 seconds and then starts the driver again, and what was
; there may come back wrong without any notice: so each answer comes with a mark that has to match.
;
; The lists that a work gets are lent to it: they all go together in one strip, and one like the list of the work before it does not
; go again. For its own lists each work has some room there. Nobody says how much: it starts small, and the works for which it was not
; enough start again with twice as much, until the card has no more.
;
; Numbers have 64 bits there while that is enough. When some work goes past them, a scout goes first: the same program with numbers
; that only know how large they are (floating point), so it is light, and writes down how wide each count, variable and list gets to
; be. With that the program is built to measure: twice, four or eight times as wide where it is needed, and half where that is enough,
; which is faster. Nobody guesses, and every count still checks its width. Past 512 bits, the rowers do it.
;
; What was built stays in a file next to the program (its name and .placa) with the widths, and the next time nobody measures or
; builds it again. It is only used if it was for this card, this driver and exactly this translation; whatever is wrong with it, or if
; it cannot be written, costs time and nothing else.
;
; ADN_PLACA=0: there is no card. ADN_PLACA_DICE=1: says in the errors how much it did there.

CARD_BATCH = 10240              ; works at the same time. Criterion: 4 times what this card starts at once, 2560
CARD_FIRST = 8192               ; counts of each work in the first stretch: a turn of a loop pays for the ones that it has. Criterion
CARD_SHORT = 60                 ; milliseconds. Measured with 16 between two readings of the clock
CARD_LONG  = 250                ; 8 times less than what Windows waits
CARD_SEAL  = 20261229
CARD_LISTS = 256                ; places of the first room for lists. Criterion: it doubles
; How the card, or who prepares the trip, leaves a work: >= 0 it goes on, and then
C_DONE  = -1
C_ROWER = -2                    ; the card cannot
C_ROOM  = -3                    ; its lists need more room
C_TURNS = -4                    ; a function that it calls needs more turns, and its lists already changed
C_LATER = -5                    ; there was no place in this trip
C_WIDE  = -6                    ; a count did not fit in its width: the place after says which one
CARD_WIDEST = 8                 ; numbers of 64 bits side by side
CARD_SCOUTS = 2560              ; works that a scout goes for: what this card starts at once

CT_BACK  = 8                    ; a translation, after its length: how many bytes before it is the first one of the program,
CT_COUNT = 12                   ; how many there are, side by side,
CT_OWN   = 16                   ; 1 = it has lists of its own,
CT_SITES = 20                   ; how many widths there are to say,
CT_ARGS  = 24
CT_VARS  = 28                   ; and its variables, the arguments first:
CT_TABLE = 32                   ; what each one is (CV_*), its site and its dimensions. Then, the text
CT_RANK  = 24                   ; where the dimensions are
CT_SITE  = (1 shl CT_RANK) - 1

; The file:
SV_MAGIC = 0
SV_SUM   = 8                    ; of all that follows,
SV_SIZE  = 16                   ; the bytes of the file,
SV_WHO   = 24                   ; the card and the driver, and then what was built, each one:
WHO_ONE  = 256
WHO_SIZE = 3*WHO_ONE
SV_FIRST = SV_WHO+WHO_SIZE
RC_SIZE  = 0                    ; its bytes, in whole words, as everything here,
RC_TEXT  = 8                    ; the ones of its translation from CT_OWN on,
RC_BUILT = 16                   ; the ones that the driver gave,
RC_KNOWN = 24                   ; P_KNOWN,
RC_NEED  = 32                   ; and P_NEED, the translation and what was built

CA_READY = 0                    ; 1 = there is a card, 2 = there is not
CA_TELL = 8
CA_API = 16
CL_PLATFORM = CA_API
CL_DEVICE = CA_API+8
CL_CONTEXT = CA_API+16
CL_QUEUE = CA_API+24
CL_SOURCE = CA_API+32
CL_BUILD = CA_API+40
CL_LOG = CA_API+48
CL_KERNEL = CA_API+56
CL_BUFFER = CA_API+64
CL_RELEASE = CA_API+72
CL_ARG = CA_API+80
CL_RANGE = CA_API+88
CL_READ = CA_API+96
CL_WRITE = CA_API+104
CL_INFO = CA_API+112
CL_FREE = CA_API+120
CL_FREE_TEXT = CA_API+128
CL_BINARY = CA_API+136
CL_PROGRAM = CA_API+144
CA_PLAT = CA_API+152
CA_DEV = CA_PLAT+8
CA_CTX = CA_PLAT+16
CA_QUEUE = CA_PLAT+24
CA_LEFT_AT = CA_PLAT+32         ; there: who has not finished
CA_LEFT = CA_PLAT+40            ; and here
CA_PROGS = CA_PLAT+48
CA_AREA = CA_PLAT+56            ; the works of this trip: 64 of them side by side, place by place
CA_PLACES = CA_PLAT+64
CA_COUNT = CA_PLAT+72
CA_ITEMS = CA_PLAT+80
CA_LOCAL = CA_PLAT+88
CA_BUF = CA_PLAT+96
CA_ERR = CA_PLAT+104
CA_LAST = CA_PLAT+112
CA_SINCE = CA_PLAT+120
CA_JOBS = CA_PLAT+128           ; to tell: works that ended there,
CA_BACK = CA_PLAT+136           ; the ones for the rowers,
CA_STEPS = CA_PLAT+144          ; stretches,
CA_WORST = CA_PLAT+152          ; and the longest one
CA_SCOUTS = CA_PLAT+160         ; times that a scout went first,
CA_WORKED = CA_PLAT+296         ; milliseconds in the stretches,
CA_BUILDS = CA_PLAT+304         ; and building
CA_PROG = CA_PLAT+168           ; of this trip: its program, 0 = none,
CA_ROOM = CA_PLAT+176           ; places for the lists of each work,
CA_HEAP = CA_PLAT+184           ; there,
CA_GIVEN = CA_PLAT+192          ; the strip of the lent ones: here,
CA_GIVEN_CAP = CA_PLAT+200
CA_GIVEN_LEN = CA_PLAT+208
CA_GIVEN_AT = CA_PLAT+216       ; and there,
CA_PREV = CA_PLAT+224           ; the work before and its places,
CA_PREV_AT = CA_PLAT+232
CA_PEAK = CA_PLAT+240           ; the longest stretch, and the most turns in one
CA_TURNS = CA_PLAT+248
CA_MOST = CA_PLAT+256           ; bytes that the card gives at once
CA_KERNEL = CA_PLAT+264         ; of this trip,
CA_SCOUT = CA_PLAT+272          ; 1 = it is a scout,
CA_NEED_AT = CA_PLAT+280        ; and there, where it writes
CA_BROUGHT = CA_PLAT+312        ; programs that came from the file
CA_STORE = CA_PLAT+320          ; what was in the file, 0 = nothing that is of use,
CA_STORE_END = CA_PLAT+328
CA_FILE = CA_PLAT+336           ; its name, 0 = there is no file,
CA_FILE_LEN = CA_PLAT+344       ; in letters,
CA_NEWS = CA_PLAT+352           ; and 1 = something was built that is not there
CA_WHO = CA_PLAT+360            ; which card and which driver
CA_LINE = CA_WHO+WHO_SIZE
CA_LIST = CA_LINE+256
CA_SIZE = CA_LIST+CARD_BATCH*8

P_NEXT = 0                      ; a translation, already built
P_TEXT = 8
P_KERNEL = 16                   ; 0 = it has to be built
P_SCOUT = 24                    ; the one that measures
P_TURNS = 32
P_ROOM = 40                     ; places for lists, 0 = it has none of its own
P_BAD = 48                      ; 1 = the driver did not want it
P_GOING = 56                    ; 1 = the next trip is for the scout
P_NEED = 64                     ; the width that each site needs, as far as it is known: 0 = 32 bits,
P_BUILT = 72                    ; and the one that it has
P_KNOWN = 80                    ; 1 = a scout already went. Until then all of them have 64
P_FILE = 88                     ; its place in what the file had, until it is used,
P_GAVE = 96                     ; and what the driver gave when it was built here, 0 = it was not,
P_GAVE_LEN = 104
P_SIZE = 112

macro card_enter { push rbp
  mov rbp, rsp
  push rsi rdi r12 r13 r14 r15
  sub rsp, 112
  and rsp, -16 }
macro card_leave { lea rsp, [rbp-48]
  pop r15 r14 r13 r12 rdi rsi rbp
  ret }

; rdi = a row: its works go to the card. The lock of the crew is free
card_go:
        card_enter
        lea rcx, [card_gate]
        call [AcquireSRWLockExclusive]
        mov r15, [card]
        test r15, r15
        jnz .group
        call card_open
.group: lea r13, [r15+CA_LIST]
        xor eax, eax
        mov rdx, [rdi+R_JOBS]
.first: cmp rax, [rdi+R_COUNT]
        jae .end
        mov r8, [rdx+rax*8]
        inc rax
        cmp qword [r8+J_STATE], 3
        jne .first
        lea rsi, [rax-1]
        mov r12, [r8+J_CARD]            ; the translation of all the ones of this trip
        call card_limit                 ; -> rcx = how many fit
        mov rax, rsi
        xor esi, esi
        mov rdx, [rdi+R_JOBS]
.look:  cmp rax, [rdi+R_COUNT]
        jae .picked
        mov r8, [rdx+rax*8]
        inc rax
        cmp qword [r8+J_STATE], 3
        jne .look
        cmp [r8+J_CARD], r12
        jne .look
        mov [r13+rsi*8], r8
        inc rsi
        cmp rsi, rcx
        jb .look
.picked:
        mov [r15+CA_COUNT], rsi
        call card_run
        mov r14d, 0
        adc r14d, r14d                  ; 1 = nothing was done there
        jnz .known
        call card_more
        cmp qword [r15+CA_SCOUT], 0
        je .known
        mov rax, [r15+CA_AREA]          ; now it is known how wide: nobody has its answer yet
        call free_text
        jmp .group
.known:
        crew_lock
        xor r12d, r12d
.each:  mov rsi, [r13+r12*8]
        test r14d, r14d
        jnz .rower
        mov rax, r12
        call card_place
        cmp qword [rdx], C_ROWER
        je .rower
        cmp qword [rdx], C_DONE
        jne .next                       ; it stays for the next trip
        mov ecx, [rdi+R_TYPE]
        call card_answer
        jc .rower
        mov [rsi+J_ANSWER], rax
        mov qword [rsi+J_STATE], 2
        dec qword [rdi+R_LEFT]
        mov rax, [rsi+J_PARENT]
        dec qword [rax+J_KIDS]
        inc qword [r15+CA_JOBS]
        jmp .next
.rower: mov qword [rsi+J_STATE], 0
        inc qword [r15+CA_BACK]
        call crew_push
.next:  inc r12
        cmp r12, [r15+CA_COUNT]
        jb .each
        mov ecx, 1
        call crew_call
        crew_unlock
        test r14d, r14d
        jnz .group
        xor r12d, r12d                  ; what the finished ones got goes back
.back:  mov rsi, [r13+r12*8]
        cmp qword [rsi+J_STATE], 2
        jne .kept
        mov r14, [rsi+J_ARGS]
        mov rcx, [r14]
        shr rcx, 3
        mov [rsp+80], rcx
.let:   dec qword [rsp+80]
        js .kept
        mov rcx, [rsp+80]
        mov rax, [rsi+rcx*8+J_VALUES]
        mov ecx, [r14+rcx*8+8]
        call let_value
        jmp .let
.kept:  inc r12
        cmp r12, [r15+CA_COUNT]
        jb .back
        mov rax, [r15+CA_AREA]
        call free_text
        jmp .group
.end:   crew_lock
        mov qword [rdi+R_HELD], 0
        lea rax, [card_held-R_MORE]
.find:  mov rcx, rax
        mov rax, [rcx+R_MORE]
        cmp rax, rdi
        jne .find
        mov rax, [rdi+R_MORE]
        mov [rcx+R_MORE], rax
        crew_unlock
        call card_save
        call card_tell
        lea rcx, [card_gate]
        call [ReleaseSRWLockExclusive]
        card_leave

; r12 = a translation -> its program in CA_PROG, and rcx = how many of its works fit in a trip
card_limit:
        card_enter
        mov qword [r15+CA_PROG], 0
        mov edi, CARD_BATCH
        cmp qword [r15+CA_READY], 1
        jne .end
        test r12, r12
        jz .end
        call card_program
        mov r14, rax
        mov edx, dword [r14+P_GOING]
        mov [r15+CA_SCOUT], rdx
        test edx, edx
        jz .whole
        mov edi, CARD_SCOUTS
        inc qword [r15+CA_SCOUTS]
.whole: lea rsi, [r14+P_KERNEL]
        lea rcx, [r14+P_SCOUT]
        cmovnz rsi, rcx
        cmp qword [rsi], 0
        jne .built
        cmp qword [r14+P_BAD], 0
        jne .end
        call card_build
        mov [rsi], rax
        test rax, rax
        jz .end
.built: mov rax, [rsi]
        mov [r15+CA_KERNEL], rax
        call card_measure
        mov rcx, [r14+P_ROOM]
        add rcx, [r15+CA_PLACES]
        shl rcx, 3
        mov r8, r14
        mov rax, [r15+CA_MOST]
        xor edx, edx
        div rcx
        and rax, -64
        jz .end                         ; not even a group
        cmp rdi, rax
        cmova rdi, rax
        mov [r15+CA_PROG], r8
.end:   mov rcx, rdi
        card_leave

; A trip ended: if some of its works need more, there will be more, or they are for the rowers
card_more:
        card_enter
        mov r14, [r15+CA_PROG]
        xor r12d, r12d
        xor r13d, r13d                  ; 1 = more room, 2 = more turns
        mov rcx, [r15+CA_MOST]
        shr rcx, 10                     ; 64 works with twice as much, 8 bytes each place
        mov edi, C_ROWER                ; what they are told if there is not
.each:  mov rax, r12
        call card_place
        cmp qword [rdx], C_ROOM
        jne .turns
        cmp [r14+P_ROOM], rcx
        jae .no
        or r13d, 1
        jmp .next
.turns: cmp qword [rdx], C_WIDE
        je .wide
        cmp qword [rdx], C_TURNS
        jne .next
        cmp qword [r15+CA_PEAK], CARD_LONG
        ja .no
        bt qword [r15+CA_TURNS], 28
        jc .no
        or r13d, 2
        jmp .next
.wide:  mov eax, [rdx+64*8]             ; the site that was not wide enough
        mov r8, [r14+P_BUILT]
        mov r8d, [r8+rax*4]
        cmp r8d, CARD_WIDEST
        jae .no
        add r8d, r8d
        mov r9d, 1
        cmovz r8d, r9d
        mov r9, [r14+P_NEED]
        lea r9, [r9+rax*4]
        cmp [r9], r8d
        jae .noted
        mov [r9], r8d
.noted: or r13d, 4
        jmp .next
.no:    movsxd rax, edi
        mov [rdx], rax
.next:  inc r12
        cmp r12, [r15+CA_COUNT]
        jb .each
        test r13d, 1
        jz .same
        shl qword [r14+P_ROOM], 1
.same:  test r13d, 2
        jz .widths
        mov rax, [r15+CA_TURNS]
        add rax, rax
        mov [r14+P_TURNS], rax
.widths:
        cmp qword [r15+CA_SCOUT], 0
        je .was_whole
        test r13d, 3                    ; it goes again if some of them could not end
        jnz .end
        mov qword [r14+P_GOING], 0
        mov qword [r14+P_KNOWN], 1
        jmp .old
.was_whole:
        test r13d, 4
        jz .end
        mov qword [r14+P_GOING], 1
.old:   xor ecx, ecx                    ; the program that there was has other widths
        xchg rcx, [r14+P_KERNEL]
        mov qword [r14+P_TURNS], CARD_FIRST ; and other prices
        test rcx, rcx
        jz .end
        call qword [r15+CL_FREE]
        xor eax, eax
        xchg rax, [r14+P_GAVE]
        test rax, rax
        jz .end
        call free_text
.end:   card_leave

; r12 = a translation, r14 = its program, CA_SCOUT: how many places each work needs -> CA_PLACES
card_measure:
        mov r9, [r14+P_BUILT]
        mov ecx, [r12+CT_VARS]
        mov edx, 3                      ; how it is, its seal, and how much of its room is taken
.next:  dec ecx
        js .end
        mov eax, [r12+rcx*4+CT_TABLE]
        test al, 3
        jnz .list
        and eax, CT_SITE
        shr eax, 2
        mov eax, [r9+rax*4]
        cmp qword [r15+CA_SCOUT], 0
        jne .narrow
        test eax, eax
        jnz .add
.narrow:
        mov eax, 1
.add:   add edx, eax
        jmp .next
.list:  call card_extra
        lea edx, [rdx+rax+2]
        jmp .next
.end:   mov eax, [r9+4]                 ; the answer goes over them
        cmp eax, 1
        adc eax, 2
        cmp edx, eax
        cmovb edx, eax
        mov [r15+CA_PLACES], rdx
        ret

card_extra:                             ; eax = a list of the table -> eax = places for its sizes, two in each one. Keeps the rest
        shr eax, CT_RANK
        cmp eax, 2
        jb .none
        dec eax
        or eax, 3
        push rcx
        bsr ecx, eax
        mov eax, 1
        shl eax, cl
        pop rcx
        ret
.none:  xor eax, eax
        ret

; The work of this cabin ends: the rows that it did not ask for go too
card_rest:
        cmp [card_held], 0
        je .none
        crew_enter
.again: crew_lock
        mov rdi, [card_held]
        mov rax, [rbx+CABIN]
.next:  test rdi, rdi
        jz .end
        cmp [rdi+R_OWNER], rax
        je .mine
        mov rdi, [rdi+R_MORE]
        jmp .next
.mine:  crew_unlock
        call card_go
        jmp .again
.end:   crew_unlock
        crew_leave
.none:  ret

card_place:                             ; rax = which of this trip -> rdx = its places, each one 64 words after the other
        mov rdx, rax
        shr rdx, 6
        shl rdx, 9
        imul rdx, [r15+CA_PLACES]
        and eax, 63
        lea rdx, [rdx+rax*8]
        add rdx, [r15+CA_AREA]
        ret

; -> r15 = what belongs to the card
card_open:
        card_enter
        mov ecx, CA_SIZE
        mov r8, [rbx+LINE]
        call take
        mov r15, rax
        mov [card], rax
        mov qword [r15+CA_READY], 2
        mov qword [r15+CA_LOCAL], 64
        lea rcx, [card_say_name]
        lea rdx, [r15+CA_LINE]
        mov r8d, 8
        call [GetEnvironmentVariableA]
        test eax, eax
        setnz byte [r15+CA_TELL]
        lea rcx, [card_env_name]
        lea rdx, [r15+CA_LINE]
        mov r8d, 8
        call [GetEnvironmentVariableA]
        cmp eax, 1
        jne .wanted
        cmp byte [r15+CA_LINE], '0'
        je .end
.wanted:
        lea rcx, [card_library]
        call [LoadLibraryA]
        test rax, rax
        jz .end
        mov r12, rax
        lea rsi, [card_names]
        lea rdi, [r15+CA_API]
.name:  cmp byte [rsi], 0
        je .loaded
        mov rcx, r12
        mov rdx, rsi
        call [GetProcAddress]
        test rax, rax
        jz .end
        stosq
.past:  inc rsi
        cmp byte [rsi-1], 0
        jne .past
        jmp .name
.loaded:
        mov ecx, 1
        lea rdx, [r15+CA_PLAT]
        xor r8d, r8d
        call qword [r15+CL_PLATFORM]
        test eax, eax
        jnz .end
        mov rcx, [r15+CA_PLAT]
        mov edx, 4                      ; a video card
        mov r8d, 1
        lea r9, [r15+CA_DEV]
        mov qword [rsp+32], 0
        call qword [r15+CL_DEVICE]
        test eax, eax
        jnz .end
        xor ecx, ecx
        mov edx, 1
        lea r8, [r15+CA_DEV]
        xor r9d, r9d
        mov [rsp+32], rcx
        lea rax, [r15+CA_ERR]
        mov [rsp+40], rax
        call qword [r15+CL_CONTEXT]
        mov [r15+CA_CTX], rax
        test rax, rax
        jz .end
        mov rcx, rax
        mov rdx, [r15+CA_DEV]
        xor r8d, r8d
        lea r9, [r15+CA_ERR]
        call qword [r15+CL_QUEUE]
        mov [r15+CA_QUEUE], rax
        test rax, rax
        jz .end
        mov rcx, [r15+CA_DEV]
        mov edx, 1010h                  ; CL_DEVICE_MAX_MEM_ALLOC_SIZE
        mov r8d, 8
        lea r9, [r15+CA_MOST]
        mov qword [rsp+32], 0
        call qword [r15+CL_INFO]
        test eax, eax
        jnz .end
        mov r8d, 8
        mov edx, 1
        xor r9d, r9d
        call card_buffer
        mov [r15+CA_LEFT_AT], rax
        test rax, rax
        jz .end
        mov qword [r15+CA_READY], 1
        call card_fetch
.end:   mov rax, r15
        lea rsp, [rbp-48]
        pop r15 r14 r13 r12 rdi rsi rbp
        mov r15, rax
        ret

card_buffer:                            ; edx = what for, r8 = bytes, r9 = from where -> rax
        enter_api
        mov rcx, [r15+CA_CTX]
        lea rax, [r15+CA_ERR]
        mov [rsp+32], rax
        call qword [r15+CL_BUFFER]
        leave_api

; r12 = a translation -> rax = its program
card_program:
        card_enter
        mov rax, [r15+CA_PROGS]
.next:  test rax, rax
        jz .new
        cmp [rax+P_TEXT], r12
        je .end
        mov rax, [rax+P_NEXT]
        jmp .next
.new:   mov ecx, P_SIZE
        mov r8, [rbx+LINE]
        call take
        mov rsi, rax
        mov rcx, [r15+CA_PROGS]
        mov [rax+P_NEXT], rcx
        mov [r15+CA_PROGS], rax
        mov [rax+P_TEXT], r12
        mov qword [rax+P_TURNS], CARD_FIRST
        cmp dword [r12+CT_OWN], 0
        je .no_lists
        mov qword [rax+P_ROOM], CARD_LISTS
.no_lists:
        mov ecx, [r12+CT_SITES]
        shl rcx, 3
        mov r8, [rbx+LINE]
        call take
        mov [rsi+P_NEED], rax
        mov ecx, [r12+CT_SITES]
        lea rdx, [rax+rcx*4]
        mov [rsi+P_BUILT], rdx
        call card_find
        mov [rsi+P_FILE], rax
        test rax, rax
        jz .not_there
        mov rcx, [rax+RC_KNOWN]
        mov [rsi+P_KNOWN], rcx
        mov ecx, [r12+CT_SITES]
        mov rdi, [rsi+P_NEED]
        push rsi
        lea rsi, [rax+RC_NEED]
        rep movsd
        pop rsi
.not_there:
        mov rax, rsi
.end:   card_leave

; r12 = a translation, r14 = its program: builds it, with the width of each site before, or the scout -> rax = 0 if it cannot
card_build:
        card_enter
        mov ecx, [r12+CT_SITES]
        shl rcx, 5
        add rcx, 100
        mov r8, [rbx+LINE]
        call take
        mov r13, rax
        mov rdi, rax
        xor r8d, r8d                    ; the site
        mov r9d, 1                      ; the widest one
        cmp qword [r15+CA_SCOUT], 0
        je .site
        lea rsi, [card_scout]
        mov ecx, card_scout_end - card_scout
        rep movsb
.site:  mov ecx, 1
        cmp qword [r15+CA_SCOUT], 0
        jne .width
        cmp qword [r14+P_KNOWN], 0
        je .not_known
        mov rax, [r14+P_NEED]
        mov ecx, [rax+r8*4]
.not_known:
        mov eax, CARD_WIDEST
        cmp ecx, eax
        cmova ecx, eax
        mov rax, [r14+P_BUILT]
        mov [rax+r8*4], ecx
.width: cmp r9d, ecx
        cmovb r9d, ecx
        push rcx
        lea rsi, [card_define]
        mov ecx, 9
        rep movsb
        mov eax, r8d
        call card_digits
        mov al, ' '
        stosb
        pop rax
        call card_digits
        mov al, 10
        stosb
        inc r8d
        cmp r8d, [r12+CT_SITES]
        jb .site
        lea rsi, [card_widest]
        mov ecx, 13
        rep movsb
        mov eax, r9d
        call card_digits
        mov al, 10
        stosb
        cmp qword [r15+CA_SCOUT], 0
        jne .here
        xor edx, edx
        xchg rdx, [r14+P_FILE]
        test rdx, rdx
        jz .here
        call card_bring
        test rax, rax
        jz .here
        mov rsi, rax
        mov rax, r13
        call free_text
        jmp .end
.here:  sub rdi, r13
        mov [rsp+64], r13
        mov [rsp+80], rdi
        mov eax, [r12+CT_VARS]
        lea rdx, [r12+rax*4+CT_TABLE]
        mov [rsp+72], rdx
        mov rcx, [r12]
        lea rax, [rax*4+CT_TABLE-8]
        sub rcx, rax
        mov [rsp+88], rcx
        mov rcx, [r15+CA_CTX]
        mov edx, 2
        lea r8, [rsp+64]
        lea r9, [rsp+80]
        lea rax, [r15+CA_ERR]
        mov [rsp+32], rax
        call qword [r15+CL_SOURCE]
        mov rdi, rax
        mov rax, r13
        call free_text
        xor esi, esi
        test rdi, rdi
        jz .bad
        mov rcx, rdi
        mov edx, 1
        lea r8, [r15+CA_DEV]
        xor r9d, r9d
        mov [rsp+32], r9
        mov [rsp+40], r9
        call [GetTickCount64]
        sub [r15+CA_BUILDS], rax
        mov rcx, rdi
        mov edx, 1
        lea r8, [r15+CA_DEV]
        xor r9d, r9d
        call qword [r15+CL_BUILD]
        mov [rsp+96], eax
        call [GetTickCount64]
        add [r15+CA_BUILDS], rax
        cmp dword [rsp+96], 0
        je .built
        call card_blame
        jmp .let
.built: mov rcx, rdi
        lea rdx, [card_kernel]
        lea r8, [r15+CA_ERR]
        call qword [r15+CL_KERNEL]
        mov rsi, rax
        test rax, rax
        jz .let
        cmp qword [r15+CA_SCOUT], 0
        jne .let
        call card_gave
.let:   mov rcx, rdi                    ; the kernel holds it
        call qword [r15+CL_FREE_TEXT]
        test rsi, rsi
        jnz .end
.bad:   mov qword [r14+P_BAD], 1
.end:   mov rax, rsi
        card_leave

; r12 = a translation, rdx = its place in what the file had -> rax = the kernel, 0 = the driver does not want it
card_bring:
        card_enter
        mov rax, [rdx+RC_BUILT]
        mov [rsp+64], rax
        mov rcx, [rdx+RC_SIZE]          ; it is the last thing there
        add rcx, rdx
        add rax, 7
        and rax, -8
        sub rcx, rax
        mov [rsp+72], rcx
        call [GetTickCount64]
        sub [r15+CA_BUILDS], rax
        xor esi, esi
        mov rcx, [r15+CA_CTX]
        mov edx, 1
        lea r8, [r15+CA_DEV]
        lea r9, [rsp+64]
        lea rax, [rsp+72]
        mov [rsp+32], rax
        lea rax, [rsp+80]
        mov [rsp+40], rax
        lea rax, [r15+CA_ERR]
        mov [rsp+48], rax
        call qword [r15+CL_BINARY]
        mov rdi, rax
        test rax, rax
        jz .end
        mov rcx, rdi
        mov edx, 1
        lea r8, [r15+CA_DEV]
        xor r9d, r9d
        mov [rsp+32], r9
        mov [rsp+40], r9
        call qword [r15+CL_BUILD]
        test eax, eax
        jnz .let
        mov rcx, rdi
        lea rdx, [card_kernel]
        lea r8, [r15+CA_ERR]
        call qword [r15+CL_KERNEL]
        mov rsi, rax
.let:   mov rcx, rdi
        call qword [r15+CL_FREE_TEXT]
.end:   call [GetTickCount64]
        add [r15+CA_BUILDS], rax
        cmp rsi, 1
        sbb qword [r15+CA_BROUGHT], -1
        mov rax, rsi
        card_leave

; rdi = a program that was just built, r14 = where it goes: keeps what the driver gave, for the file
card_gave:
        card_enter
        cmp qword [r15+CA_FILE], 0
        je .end
        mov qword [rsp+72], 0
        mov rcx, rdi
        mov edx, 1165h                  ; CL_PROGRAM_BINARY_SIZES
        mov r8d, 8
        lea r9, [rsp+72]
        mov qword [rsp+32], 0
        call qword [r15+CL_PROGRAM]
        test eax, eax
        jnz .end
        mov rcx, [rsp+72]
        test rcx, rcx
        jz .end
        mov r8, [rbx+LINE]
        call take
        mov rsi, rax
        mov [rsp+80], rax
        mov rcx, rdi
        mov edx, 1166h                  ; CL_PROGRAM_BINARIES
        mov r8d, 8
        lea r9, [rsp+80]
        mov qword [rsp+32], 0
        call qword [r15+CL_PROGRAM]
        test eax, eax
        jnz .no
        mov rax, [rsp+72]
        mov [r14+P_GAVE_LEN], rax
        mov [r14+P_GAVE], rsi
        mov qword [r15+CA_NEWS], 1
        jmp .end
.no:    mov rax, rsi
        call free_text
.end:   card_leave

; The name of the file, which card this is, and what the file has, if it is whole and for this card
card_fetch:
        card_enter
        xor edi, edi
.who:   mov rcx, [r15+CA_DEV]
        lea rax, [card_who]
        mov edx, [rax+rdi*4]
        mov r8d, WHO_ONE
        mov r9d, edi
        shl r9d, 8
        lea r9, [r15+r9+CA_WHO]
        mov qword [rsp+32], 0
        call qword [r15+CL_INFO]
        test eax, eax
        jnz .end                        ; no file if it is not known whose it is
        inc edi
        cmp edi, WHO_SIZE/WHO_ONE
        jb .who
        mov ecx, 65536+32
        mov r8, [rbx+LINE]
        call take
        mov rsi, rax
        xor ecx, ecx
        mov rdx, rax
        mov r8d, 32768
        call [GetModuleFileNameW]
        mov ecx, eax
        dec eax
        cmp eax, 32766
        ja .end
        lea rdi, [rsi+rcx*2]
        push rsi rcx
        lea rsi, [card_ending]
        mov ecx, 7
        rep movsw
        pop rcx rsi
        add ecx, 6
        mov [r15+CA_FILE_LEN], rcx
        mov [r15+CA_FILE], rsi
        mov rcx, rsi
        mov edx, 80000000h
        mov r8d, 5                      ; others may read it and put another in its place
        xor r9d, r9d
        mov qword [rsp+32], 3
        mov qword [rsp+40], 80h
        mov [rsp+48], r9
        call [CreateFileW]
        cmp rax, -1
        je .end
        mov r14, rax
        lea rsi, [rsp+64]               ; first, whether it is one of these
        mov edx, SV_WHO
        call .read
        jne .close
        mov rax, [card_magic]
        cmp [rsp+64+SV_MAGIC], rax
        jne .close
        mov rcx, r14
        lea rdx, [rsp+88]
        call [GetFileSizeEx]
        mov rdi, [rsp+88]
        cmp [rsp+64+SV_SIZE], rdi
        jne .close
        mov eax, edi
        cmp rax, rdi
        jne .close
        test edi, 7
        jnz .close
        sub rdi, SV_WHO
        cmp rdi, WHO_SIZE
        jb .close
        lea rcx, [rdi+SV_WHO]
        mov r8, [rbx+LINE]
        call take
        mov r12, rax
        mov rcx, [rsp+64+SV_SIZE]
        mov [rax+SV_SIZE], rcx
        lea rsi, [rax+SV_WHO]
        mov rdx, rdi
        call .read
        jne .useless
        mov rsi, r12
        call card_sum
        cmp rax, [rsp+64+SV_SUM]
        jne .useless
        lea rdi, [r15+CA_WHO]
        lea rsi, [r12+SV_WHO]
        mov ecx, WHO_SIZE
        repe cmpsb
        jne .useless
        lea rax, [r12+SV_FIRST]
        mov [r15+CA_STORE], rax
        mov rax, [r12+SV_SIZE]
        add rax, r12
        mov [r15+CA_STORE_END], rax
        jmp .close
.useless:
        mov rax, r12
        call free_text
.close: mov rcx, r14
        call [CloseHandle]
.end:   card_leave
.read:  enter_api                       ; r14 = file, rsi = where, rdx = bytes. Zero flag = they were there
        mov rcx, r14
        mov r8, rdx
        mov [rsp+56], rdx
        mov rdx, rsi
        lea r9, [rsp+48]
        mov dword [r9], 0
        mov qword [rsp+32], 0
        call [ReadFile]
        mov eax, [rsp+48]
        cmp eax, [rsp+56]
        leave_api

card_sum:                               ; rsi = what goes in a file -> rax = the sum of what follows it
        mov rcx, [rsi+SV_SIZE]
        shr rcx, 3
        mov r8, [card_magic]            ; odd: a word that changes always changes the sum
        xor eax, eax
        mov edx, SV_SIZE/8
.next:  xor rax, [rsi+rdx*8]
        imul rax, r8
        rol rax, 29
        inc rdx
        cmp rdx, rcx
        jb .next
        ret

; r12 = a translation -> rax = its place in what the file had, 0 = it is not there
card_find:
        push rsi rdi
        mov rax, [r15+CA_STORE]
        test rax, rax
        jz .end
.next:  cmp rax, [r15+CA_STORE_END]
        jae .none
        mov rcx, [r12]
        sub rcx, CT_OWN-8
        cmp [rax+RC_TEXT], rcx
        jne .other
        mov edx, [r12+CT_SITES]
        lea rsi, [rdx*4+RC_NEED+7]
        and rsi, -8
        add rsi, rax
        lea rdi, [r12+CT_OWN]
        repe cmpsb
        je .end
.other: add rax, [rax+RC_SIZE]
        jmp .next
.none:  xor eax, eax
.end:   pop rdi rsi
        ret

; If something was built, the file is written again, with what this program has now: the others have no use. First with another name,
; so that nobody finds half of it
card_save:
        card_enter
        cmp qword [r15+CA_NEWS], 0
        je .end
        mov qword [r15+CA_NEWS], 0
        xor r13d, r13d                  ; how large it is, and then where it goes
        xor esi, esi
.trip:  mov rdi, [r15+CA_PROGS]         ; from any of them, the first
        mov r12, [rdi+P_TEXT]
        mov eax, [r12+CT_BACK]
        sub r12, rax
        mov r14d, [r12+CT_COUNT]
.each:  mov rdi, [r15+CA_PROGS]
.which: test rdi, rdi
        jz .old
        cmp [rdi+P_TEXT], r12
        je .this
        mov rdi, [rdi+P_NEXT]
        jmp .which
.this:  cmp qword [rdi+P_GAVE], 0
        je .old
        mov edx, [r12+CT_SITES]
        lea rdx, [rdx*4+RC_NEED+7]
        and rdx, -8
        mov rax, [r12]
        lea rax, [rax-(CT_OWN-8)+7]
        and rax, -8
        add rdx, rax
        mov rax, [rdi+P_GAVE_LEN]
        add rax, 7
        and rax, -8
        add rdx, rax
        test rsi, rsi
        jz .counted
        push rsi r13
        mov [r13+RC_SIZE], rdx
        mov rcx, [r12]
        sub rcx, CT_OWN-8
        mov [r13+RC_TEXT], rcx
        mov rcx, [rdi+P_GAVE_LEN]
        mov [r13+RC_BUILT], rcx
        mov rcx, [rdi+P_KNOWN]
        mov [r13+RC_KNOWN], rcx
        mov r8, rdi
        lea rdi, [r13+RC_NEED]
        mov rsi, [r8+P_NEED]
        mov ecx, [r12+CT_SITES]
        rep movsd
        call .whole
        lea rsi, [r12+CT_OWN]
        mov rcx, [r13+RC_TEXT]
        rep movsb
        call .whole
        mov rsi, [r8+P_GAVE]
        mov rcx, [r8+P_GAVE_LEN]
        rep movsb
        pop r13 rsi
        jmp .counted
.old:   call card_find
        test rax, rax
        jz .after
        mov rdx, [rax+RC_SIZE]
        test rsi, rsi
        jz .counted
        push rsi
        mov rsi, rax
        mov rdi, r13
        mov rcx, rdx
        rep movsb
        pop rsi
.counted:
        add r13, rdx
.after: mov rax, [r12]
        add rax, 15
        and rax, -8
        add r12, rax
        dec r14d
        jnz .each
        test rsi, rsi
        jnz .full
        lea rcx, [r13+SV_FIRST]
        mov rdi, rcx
        mov r8, [rbx+LINE]
        call take
        mov rsi, rax
        mov [rax+SV_SIZE], rdi
        mov rax, [card_magic]
        mov [rsi+SV_MAGIC], rax
        push rsi
        lea rdi, [rsi+SV_WHO]
        lea rsi, [r15+CA_WHO]
        mov ecx, WHO_SIZE
        rep movsb
        pop rsi
        lea r13, [rsi+SV_FIRST]
        jmp .trip
.full:  call card_sum
        mov [rsi+SV_SUM], rax
        mov r12, [r15+CA_FILE]          ; the name for now ends in ~
        mov rcx, [r15+CA_FILE_LEN]
        lea r13, [rcx*2+2]
        mov rcx, r13
        mov r8, [rbx+LINE]
        lea rcx, [r13+2]
        call take
        mov r14, rax
        push rsi
        mov rsi, r12
        mov rdi, rax
        mov rcx, r13
        rep movsb
        pop rsi
        mov dword [rdi-2], '~'
        mov rcx, r14
        mov edx, 40000000h
        xor r8d, r8d
        xor r9d, r9d
        mov qword [rsp+32], 2
        mov qword [rsp+40], 80h
        mov [rsp+48], r9
        call [CreateFileW]
        cmp rax, -1
        je .let
        mov rdi, rax
        mov rcx, rax
        mov rdx, rsi
        mov r8, [rsi+SV_SIZE]
        lea r9, [rsp+64]
        mov dword [r9], 0
        mov qword [rsp+32], 0
        call [WriteFile]
        mov rcx, rdi
        call [CloseHandle]
        mov eax, [rsp+64]
        cmp rax, [rsi+SV_SIZE]
        jne .leave
        mov rcx, r14
        mov rdx, r12
        mov r8d, 1                      ; in the place of the one that there was
        call [MoveFileExW]
        test eax, eax
        jnz .let
.leave: mov rcx, r14
        call [DeleteFileW]
.let:   mov rax, r14
        call free_text
        mov rax, rsi
        call free_text
.end:   card_leave
.whole: add rdi, 7                      ; rdi, to a whole word
        and rdi, -8
        ret

card_digits:                            ; eax -> rdi
        mov eax, eax
        push rcx rdx r8
        xor ecx, ecx
        mov r8d, 10
.digit: xor edx, edx
        div r8
        push rdx
        inc ecx
        test rax, rax
        jnz .digit
.put:   pop rax
        add al, '0'
        stosb
        dec ecx
        jnz .put
        pop r8 rdx rcx
        ret

; The works of CA_LIST, all with the program CA_PROG. Carry = nothing was done
card_run:
        card_enter
        mov r14, [r15+CA_PROG]
        test r14, r14
        jz .no
        mov rax, [r14+P_ROOM]
        mov [r15+CA_ROOM], rax
        mov rcx, [r15+CA_PLACES]
        mov rax, [r15+CA_COUNT]
        add rax, 63
        and rax, -64
        mov [r15+CA_ITEMS], rax
        imul rcx, rax
        shl rcx, 3
        mov rsi, rcx
        mov r8, [rbx+LINE]
        call take
        mov [r15+CA_AREA], rax
        xor eax, eax
        mov [r15+CA_BUF], rax
        mov [r15+CA_HEAP], rax
        mov [r15+CA_GIVEN_AT], rax
        mov [r15+CA_GIVEN], rax
        mov [r15+CA_GIVEN_CAP], rax
        mov [r15+CA_GIVEN_LEN], rax
        mov [r15+CA_PREV], rax
        mov [r15+CA_PEAK], rax
        mov [r15+CA_TURNS], rax
        mov [r15+CA_LAST], rax
        mov [r15+CA_NEED_AT], rax
        mov r12, [r14+P_TEXT]
        ; what each one gets
        xor edi, edi
.work:  mov rax, rdi
        call card_place
        mov r13, rdx
        cmp rdi, [r15+CA_COUNT]
        jae .filler
        mov r8, [r15+CA_LIST+rdi*8]
        lea r10, [rdx+2*64*8]
        xor ecx, ecx
.arg:   mov r9, [r8+J_ARGS]
        mov rax, [r9]
        shr rax, 3
        cmp rcx, rax
        jae .full
        mov rax, [r8+rcx*8+J_VALUES]
        mov r9d, [r9+rcx*8+8]
        mov edx, [r12+rcx*4+CT_TABLE]
        and edx, CT_SITE
        shr edx, 2                      ; its site
        cmp r9d, 0FFh
        ja .lend
        mov [rsp+80], rcx
        mov r11d, 64*8
        call card_width
        call card_put
        jc .narrow
        mov eax, 1
        cmp ecx, eax
        cmovl ecx, eax
        shl ecx, 9
        add r10, rcx
        mov rcx, [rsp+80]
.given: inc rcx
        jmp .arg
.lend:  mov [rsp+80], rcx
        mov [rsp+88], r10
        mov [rsp+96], rdx
        call card_lend
        mov rcx, [rsp+80]
        mov r10, [rsp+88]
        mov rdx, [rsp+96]
        mov r8, [r15+CA_LIST+rdi*8]
        jc .cannot
        mov eax, [r12+rcx*4+CT_TABLE]
        call card_extra
        add eax, 2
        shl eax, 9
        add r10, rax
        jmp .given
.cannot:
        cmp eax, C_WIDE
        je .narrow
        cmp eax, C_LATER
        jne .bad
        test rdi, rdi                   ; not even alone
        jz .bad
        mov qword [r13], C_LATER
        jmp .next
.narrow:
        mov qword [r13], C_WIDE
        mov [r13+64*8], rdx
        jmp .next
.bad:   mov qword [r13], C_ROWER
        jmp .next
.filler:
        mov qword [r13], C_DONE         ; the last group is always whole
        jmp .next
.full:  mov [r15+CA_PREV], r8
        mov [r15+CA_PREV_AT], r13
.next:  inc rdi
        cmp rdi, [r15+CA_ITEMS]
        jb .work
        mov edx, 33                     ; to read and write, and it starts as this one
        mov r8, rsi
        mov r9, [r15+CA_AREA]
        call card_buffer
        mov [r15+CA_BUF], rax
        test rax, rax
        jz .less
        mov r8, [r15+CA_ROOM]
        test r8, r8
        jz .no_heap
        imul r8, [r15+CA_ITEMS]
        shl r8, 3
        mov edx, 1
        xor r9d, r9d
        call card_buffer
        mov [r15+CA_HEAP], rax
        test rax, rax
        jz .less
.no_heap:
        mov r8, [r15+CA_GIVEN_LEN]
        test r8, r8
        jz .no_lent
        shl r8, 3
        mov edx, 36                     ; only to read
        mov r9, [r15+CA_GIVEN]
        call card_buffer
        mov [r15+CA_GIVEN_AT], rax
        test rax, rax
        jz .less
.no_lent:
        xor edx, edx
        mov r8d, 8
        lea r9, [r15+CA_BUF]
        call .give
        mov edx, 1
        mov r8d, 8
        lea r9, [r15+CA_LEFT_AT]
        call .give
        mov edx, 4
        mov r8d, 8
        lea r9, [r15+CA_HEAP]
        call .give
        mov edx, 5
        mov r8d, 8
        lea r9, [r15+CA_GIVEN_AT]
        call .give
        mov edx, 6
        mov r8d, 4
        lea r9, [r15+CA_ROOM]
        call .give
        cmp qword [r15+CA_SCOUT], 0
        je .no_scout
        mov r8d, [r12+CT_SITES]
        shl r8, 2
        mov edx, 33
        mov r9, [r14+P_NEED]
        call card_buffer
        mov [r15+CA_NEED_AT], rax
        test rax, rax
        jz .less
.no_scout:
        mov edx, 7
        mov r8d, 8
        lea r9, [r15+CA_NEED_AT]
        call .give
        mov edx, 8
        mov r8d, 4
        lea r9, [r15+CA_PLACES]
        call .give
.stretch:
        mov qword [r15+CA_LEFT], 0
        mov rax, [r14+P_TURNS]
        cmp rax, [r15+CA_TURNS]
        jbe .no_more
        mov [r15+CA_TURNS], rax
.no_more:
        mov edx, 2
        mov r8d, 4
        lea r9, [r14+P_TURNS]
        call .give
        mov edx, 3
        mov r8d, 4
        lea r9, [r15+CA_LAST]
        call .give
        mov rax, [r15+CL_WRITE]
        mov edx, 8
        mov r8, [r15+CA_LEFT_AT]
        lea r9, [r15+CA_LEFT]
        call .move
        jnz .broken
        call [GetTickCount64]
        mov [r15+CA_SINCE], rax
        mov rcx, [r15+CA_QUEUE]
        mov rdx, [r15+CA_KERNEL]
        mov r8d, 1
        xor r9d, r9d
        lea rax, [r15+CA_ITEMS]
        mov [rsp+32], rax
        lea rax, [r15+CA_LOCAL]
        mov [rsp+40], rax
        mov [rsp+48], r9
        mov [rsp+56], r9
        mov [rsp+64], r9
        call qword [r15+CL_RANGE]
        cmp eax, -4                     ; CL_MEM_OBJECT_ALLOCATION_FAILURE
        je .less
        test eax, eax
        jnz .broken
        mov rax, [r15+CL_READ]
        mov edx, 8
        mov r8, [r15+CA_LEFT_AT]
        lea r9, [r15+CA_LEFT]
        call .move
        jnz .broken
        call [GetTickCount64]
        sub rax, [r15+CA_SINCE]
        inc qword [r15+CA_STEPS]
        add [r15+CA_WORKED], rax
        cmp rax, [r15+CA_PEAK]
        jbe .no_peak
        mov [r15+CA_PEAK], rax
.no_peak:
        cmp rax, [r15+CA_WORST]
        jbe .no_worse
        mov [r15+CA_WORST], rax
.no_worse:
        mov ecx, dword [r15+CA_LEFT+4]  ; somebody needed more turns in a row than the ones there were
        mov rdx, [r14+P_TURNS]
        cmp rax, CARD_SHORT
        jae .enough
        test edx, 1 shl 29
        jnz .enough
        add rdx, rdx
        xor ecx, ecx
.enough:
        cmp rax, CARD_LONG
        jbe .fits
        shr rdx, 1
        adc rdx, 0
.fits:  mov [r14+P_TURNS], rdx
        mov dword [r15+CA_LAST], ecx    ; and there will not be: it is for the rowers
        cmp qword [r15+CA_LEFT], 0
        jne .stretch
        mov rax, [r15+CL_READ]
        mov rdx, rsi
        mov r8, [r15+CA_BUF]
        mov r9, [r15+CA_AREA]
        call .move
        jnz .broken
        cmp qword [r15+CA_SCOUT], 0
        je .done
        mov rax, [r15+CL_READ]
        mov edx, [r12+CT_SITES]
        shl rdx, 2
        mov r8, [r15+CA_NEED_AT]
        mov r9, [r14+P_NEED]
        call .move
        jnz .broken
.done:  call .release
        clc
        jmp .end
.less:  shr qword [r15+CA_MOST], 1      ; the card does not have so much now: smaller trips
        xor edi, edi
.wait:  mov rax, rdi
        call card_place
        cmp qword [rdx], C_ROWER
        je .waits
        mov qword [rdx], C_LATER
.waits: inc rdi
        cmp rdi, [r15+CA_ITEMS]
        jb .wait
        jmp .done
.broken:                                ; the driver does not answer: from here on, there is no card
        mov qword [r15+CA_READY], 2
        call .release
        mov rax, [r15+CA_AREA]
        call free_text
.no:    stc
.end:   lea rsp, [rbp-48]
        pop r15 r14 r13 r12 rdi rsi rbp
        ret
.release:
        enter_api
        mov rcx, [r15+CA_BUF]
        call .let
        mov rcx, [r15+CA_HEAP]
        call .let
        mov rcx, [r15+CA_GIVEN_AT]
        call .let
        mov rcx, [r15+CA_NEED_AT]
        call .let
        leave
        mov rax, [r15+CA_GIVEN]
        test rax, rax
        jz .gone
        call free_text
.gone:  ret
.let:   test rcx, rcx
        jz .gone
        sub rsp, 40
        call qword [r15+CL_RELEASE]
        add rsp, 40
        ret
.give:  enter_api                       ; edx = argument, r8 = its bytes, r9 = where
        mov rcx, [r15+CA_KERNEL]
        call qword [r15+CL_ARG]
        leave_api
.move:  enter_api                       ; rax = read or write, rdx = bytes, r8 = there, r9 = here. Waits. Zero flag = done
        sub rsp, 32
        mov [rsp+32], rdx
        mov [rsp+40], r9
        xor r9d, r9d
        mov [rsp+48], r9
        mov [rsp+56], r9
        mov [rsp+64], r9
        mov rcx, [r15+CA_QUEUE]
        mov rdx, r8
        mov r8d, 1
        call rax
        test eax, eax
        leave_api

; edx = a site -> ecx = its width, -1 = for the scout
card_width:
        mov rcx, [r14+P_BUILT]
        mov ecx, [rcx+rdx*4]
        cmp qword [r15+CA_SCOUT], 0
        je .end
        or ecx, -1
.end:   ret

; rax = value of type r9b, ecx = width, r10 = where, r11 = bytes from one place to the next, edx = site: digits of 64 bits, the lowest
; first, negative as the processor does. For the scout, how large it is, and it is written down how wide. Carry = it does not fit.
; Keeps the rest
card_put:
        push rcx rdx rsi rdi r8 r10
        cmp r9b, 1
        jne .short
        test al, 1
        jnz .long
        sar rax, 2
.short: movsxd rdi, eax
        test ecx, ecx
        js .light
        jnz .written
        cmp rdi, rax
        jne .no
.written:
        mov [r10], rax
        sar rax, 63
.sign:  dec ecx
        jle .fits
        add r10, r11
        mov [r10], rax
        jmp .sign
.light: cvtsi2sd xmm0, rax
        cmp rdi, rax
        je .scout
        mov rcx, [r14+P_NEED]
        lea rcx, [rcx+rdx*4]
        cmp dword [rcx], 0
        jne .scout
        mov dword [rcx], 1
.scout: movq [r10], xmm0
.fits:  clc
.end:   pop r10 r8 rdi rsi rdx rcx
        ret
.long:  dec rax
        mov rsi, rax
        mov rdi, [rax]
        mov r8, rdi                     ; its sign, at the top
        only_count rdi
        cmp qword [rsi+rdi*8], 0        ; with the sign it may need one more
        mov rax, rdi
        jge .room
        inc rax
.room:  test ecx, ecx
        js .how_large
        cmp rax, rcx
        ja .no
        xor eax, eax                    ; from ~digit plus one, if it is negative
        sar r8, 63
        sub eax, r8d                    ; the one that is added
.digit: add rsi, 8
        xor edx, edx
        dec rdi
        js .zero
        mov rdx, [rsi]
.zero:  xor rdx, r8
        add rdx, rax
        setc al
        movzx eax, al
        mov [r10], rdx
        add r10, r11
        dec ecx
        jnz .digit
        jmp .fits
.how_large:
        mov ecx, 1
.twice: cmp rcx, rax
        jae .wide
        add ecx, ecx
        jmp .twice
.wide:  mov rax, [r14+P_NEED]
        cmp [rax+rdx*4], ecx
        jae .noted
        mov [rax+rdx*4], ecx
.noted: pxor xmm0, xmm0
        mov eax, 1 shl 16
        cvtsi2sd xmm2, rax
        mulsd xmm2, xmm2
.part:  mulsd xmm0, xmm2                ; 32 bits at a time, from the highest
        mov eax, [rsi+rdi*8+4]
        cvtsi2sd xmm1, rax
        addsd xmm0, xmm1
        mulsd xmm0, xmm2
        mov eax, [rsi+rdi*8]
        cvtsi2sd xmm1, rax
        addsd xmm0, xmm1
        dec rdi
        jnz .part
        test r8, r8
        jns .scout
        pxor xmm1, xmm1
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        jmp .scout
.no:    stc
        jmp .end

; rdx = the places of a work that ended, ecx = type of the row -> rax = its answer, or carry if the seal is not right
card_answer:
        card_enter
        mov r14, [r15+CA_PROG]
        mov r8, [r14+P_BUILT]
        mov r8d, [r8+4]
        cmp r8d, 1
        adc r8d, 0
        mov rax, CARD_SEAL
        xor r9d, r9d
.digit: mov r10, r9
        shl r10, 9
        mov r11, [rdx+r10+2*64*8]
        mov [rsp+32+r9*8], r11
        xor rax, r11
        inc r9d
        cmp r9d, r8d
        jb .digit
        cmp rax, [rdx+64*8]
        jne .no
        mov rax, [rsp+32]
        cmp ecx, 1
        jne .good
        mov r12, r11
        and r12, [card_top_bit]         ; its sign
        jns .positive
        mov ecx, 1                      ; ~ and one more, from the lowest
        xor r9d, r9d
.negate:
        not qword [rsp+32+r9*8]
        add [rsp+32+r9*8], rcx
        setc cl
        movzx ecx, cl
        inc r9d
        cmp r9d, r8d
        jb .negate
.positive:
        mov edi, r8d
.high:  dec edi
        jz .last
        cmp qword [rsp+32+rdi*8], 0
        je .high
.last:  inc edi                         ; digits
        cmp edi, 1
        jne .big
        mov rax, [rsp+32]
        mov rcx, SMALL_TOP
        cmp rax, rcx
        jb .small
        jne .big
        test r12, r12
        jns .big
.small: test r12, r12
        jns .shift
        neg rax
.shift: shl rax, 2
.good:  clc
        jmp .end
.big:   lea rcx, [rdi*8+8]
        mov r8, [rbx+LINE]
        call take
        mov rcx, rdi
        or rcx, r12
        mov [rax], rcx
.copy:  mov rcx, [rsp+24+rdi*8]
        mov [rax+rdi*8], rcx
        dec edi
        jnz .copy
        inc rax
        clc
        jmp .end
.no:    stc
.end:   card_leave

; rax = a list, r9d = its type, edx = its site, rcx = which argument, r10 = its places, r13 = the ones of its work: it goes to the strip.
; Carry = it cannot, and eax = why
card_lend:
        card_enter
        mov rsi, rax
        mov r12d, r9d
        mov [rsp+72], rdx
        mov [rsp+64], r10
        mov r8, rcx
        call card_width
        mov [rsp+88], rcx               ; its width,
        mov eax, 1
        cmp ecx, eax
        cmovl ecx, eax
        mov [rsp+96], rcx               ; and places for each one
        mov rcx, r8
        call .length
        mov [rsp+80], rdx
        cmp rdx, WIDE
        je .never
        mov rax, [r15+CA_PREV]
        test rax, rax
        jz .new
        mov rcx, [rax+rcx*8+J_VALUES]   ; the same one of the work before
        mov rdi, [rcx+D_PTR]
        mov r8, rsi
        mov rsi, rcx
        call .length
        mov rsi, r8
        cmp rdx, [rsp+80]
        jne .new
        cmp qword [rcx+D_MODE], SPARSE
        sete al
        cmp qword [rsi+D_MODE], SPARSE
        sete ah                         ; not dl: the length is there
        cmp al, ah
        jne .new
        test al, al
        jz .all_there
        mov rax, [rcx+D_DEF]            ; only what differs is kept: the same table and the same rest
        cmp rax, [rsi+D_DEF]
        jne .new
        mov rdx, [rcx+D_CAP]
        cmp rdx, [rsi+D_CAP]
        jne .new
        add rdx, rdx
.all_there:
        mov rcx, rdx
        push rsi
        mov rsi, [rsi+D_PTR]
        cmp eax, eax
        repe cmpsq
        pop rsi
        jne .new
        mov rax, [rsp+64]
        sub rax, r13
        add rax, [r15+CA_PREV_AT]
        mov rax, [rax]
        jmp .there
.new:   mov rax, [rsp+80]
        imul rax, [rsp+96]
        add rax, [r15+CA_GIVEN_LEN]
        mov rcx, [r15+CA_MOST]
        shr rcx, 3
        cmp rax, rcx
        ja .later
        cmp rax, [r15+CA_GIVEN_CAP]
        jbe .fits
        mov rcx, [r15+CA_GIVEN_CAP]
        add rcx, rcx
        cmp rcx, rax
        cmovb rcx, rax
        mov [r15+CA_GIVEN_CAP], rcx
        shl rcx, 3
        mov rax, [r15+CA_GIVEN]
        mov r8, [rbx+LINE]
        call resize
        mov [r15+CA_GIVEN], rax
.fits:  xor edi, edi
        cmp qword [rsi+D_MODE], SPARSE
        jne .whole
        mov rcx, [rsp+80]               ; only what differs is kept: all of it, for a moment
        shl rcx, 3
        mov r8, [rbx+LINE]
        call take
        mov r8, rax
        mov rdi, rax
        mov rcx, [rsp+80]
        mov rax, [rsi+D_DEF]
        rep stosq
        mov rdi, r8
        mov rcx, [rsi+D_CAP]
        mov r9, [rsi+D_PTR]
.entry: dec rcx
        js .whole
        mov rax, [r9]
        test rax, rax
        jz .empty
        mov rdx, [r9+8]
        mov [r8+rax*8-8], rdx
.empty: add r9, 16
        jmp .entry
.whole: push rsi
        push rdi
        test rdi, rdi
        cmovz rdi, [rsi+D_PTR]
        mov rsi, rdi
        mov rdi, [rsp+16+80]
        mov r10, [r15+CA_GIVEN]
        mov rax, [r15+CA_GIVEN_LEN]
        lea r10, [r10+rax*8]
        mov r8, [rsp+16+96]
        shl r8, 3
        mov rcx, [rsp+16+88]
        mov rdx, [rsp+16+72]
        mov r9d, r12d
        mov r11d, 8
.one:   dec rdi
        js .all
        lodsq
        call card_put
        jc .narrow
        add r10, r8
        jmp .one
.narrow:
        pop rax
        pop rsi
        call .forget
        mov eax, C_WIDE
        jmp .no
.forget:
        test rax, rax
        jnz free_text
        ret
.all:   pop rax
        pop rsi
        call .forget
        mov rcx, [rsp+80]
        mov rdx, rcx
        imul rdx, [rsp+96]
        mov rax, [r15+CA_GIVEN_LEN]
        add [r15+CA_GIVEN_LEN], rdx
        shl rcx, 32
        or rax, rcx
.there: mov r14, [rsp+64]
        mov [r14], rax
        mov eax, 1
        mov ecx, 3
        cmp qword [rsi+D_MODE], LIST
        cmovne eax, ecx
        mov ecx, [rsp+96]
        shl ecx, 4
        or eax, ecx
        shl rax, 32
        mov [r14+64*8], rax
        shr r12d, 8                     ; and its sizes
        cmp r12d, 2
        jb .sized
        lea edx, [r12-1]
        or edx, 3
        xor ecx, ecx
        lea r8, [r14+2*64*8]
.size:  mov eax, 1
        cmp ecx, r12d
        jae .put_size
        mov eax, [rsi+rcx*8+D_DIMS]
.put_size:
        mov [r8], eax
        add r8, 4
        inc ecx
        test ecx, 1
        jnz .size
        add r8, 64*8-8
        cmp ecx, edx
        jb .size
        cmp ecx, 4                      ; 4, 8 or 16: up to where the vector ends
        je .sized
        lea eax, [rcx-1]
        test ecx, eax
        jnz .size
.sized: clc
        jmp .end
.later: mov eax, C_LATER
        jmp .no
.never: mov eax, C_ROWER
.no:    stc
.end:   card_leave
.length:                                ; rsi = a list -> rdx
        mov rdx, [rsi+D_USED]
        cmp qword [rsi+D_MODE], LIST
        je .known
        mov rdx, [rsi+D_VOL]
.known: ret

card_blame:                             ; rdi = a program that was not built: why, if somebody asked
        cmp byte [r15+CA_TELL], 0
        je .none
        enter_api
        mov ecx, 60000
        mov r8, [rbx+LINE]
        call take
        push rax rax
        mov rcx, rdi
        mov rdx, [r15+CA_DEV]
        mov r8d, 1183h                  ; CL_PROGRAM_BUILD_LOG
        mov r9d, 59999
        sub rsp, 48
        mov [rsp+32], rax
        mov qword [rsp+40], 0
        call qword [r15+CL_LOG]
        add rsp, 48
        pop rdx rax
        xor r8d, r8d
.len:   cmp byte [rdx+r8], 0
        je .say
        inc r8d
        jmp .len
.say:   call card_err
        leave
.none:  ret

card_err:                               ; rdx = bytes, r8d = how many
        enter_api
        mov [rsp+40], rdx
        mov [rsp+48], r8
        mov ecx, -12
        call [GetStdHandle]
        mov rcx, rax
        mov rdx, [rsp+40]
        mov r8, [rsp+48]
        lea r9, [rsp+56]
        mov qword [rsp+32], 0
        call [WriteFile]
        leave_api

card_tell:
        cmp byte [r15+CA_TELL], 0
        je .none
        push rsi rdi
        lea rdi, [r15+CA_LINE]
        lea rsi, [card_told]
.next:  lodsb
        test al, al
        jz .end
        cmp al, 8
        ja .letter
        movzx eax, al
        lea rdx, [r15+rax*8+CA_JOBS-8]
        cmp eax, 6                      ; the last three are not with the others
        jb .there
        lea rdx, [r15+rax*8+CA_WORKED-6*8]
.there: mov rax, [rdx]
        xor ecx, ecx
        mov r8d, 10
.digit: xor edx, edx
        div r8
        push rdx
        inc ecx
        test rax, rax
        jnz .digit
.put:   pop rax
        add al, '0'
        stosb
        dec ecx
        jnz .put
        jmp .next
.letter:
        stosb
        jmp .next
.end:   lea rdx, [r15+CA_LINE]
        mov r8, rdi
        sub r8, rdx
        call card_err
        pop rdi rsi
.none:  ret

card_told db 'placa: ', 1, ' hechos, ', 2, ' para los remeros, ', 3, ' tramos, el más largo ', 4, ' ms, ', 5, ' exploraciones, ', 6, ' ms de cuentas, ', 7, ' ms armando, ', 8, ' traídos del disco', 10, 0
card_scout db '#define MIDE', 10
card_scout_end:
card_define db '#define W'
card_widest db '#define MAXW '
align 8
card_top_bit dq 1 shl 63
card_magic dq '1ADNCARD'                ; odd as a number
card_who dd 102Bh, 102Fh, 102Dh         ; CL_DEVICE_NAME, CL_DEVICE_VERSION, CL_DRIVER_VERSION
card_env_name db 'ADN_PLACA', 0
card_say_name db 'ADN_PLACA_DICE', 0
card_library db 'OpenCL.dll', 0
card_ending du '.placa', 0
card_kernel db 'K', 0
card_names db 'clGetPlatformIDs', 0, 'clGetDeviceIDs', 0, 'clCreateContext', 0, 'clCreateCommandQueue', 0
        db 'clCreateProgramWithSource', 0, 'clBuildProgram', 0, 'clGetProgramBuildInfo', 0, 'clCreateKernel', 0
        db 'clCreateBuffer', 0, 'clReleaseMemObject', 0, 'clSetKernelArg', 0, 'clEnqueueNDRangeKernel', 0
        db 'clEnqueueReadBuffer', 0, 'clEnqueueWriteBuffer', 0, 'clGetDeviceInfo', 0
        db 'clReleaseKernel', 0, 'clReleaseProgram', 0
        db 'clCreateProgramWithBinary', 0, 'clGetProgramInfo', 0, 0
