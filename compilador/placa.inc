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
; ADN_PLACA=0: there is no card. ADN_PLACA_DICE=1: says in the errors how much it did there.

CARD_BATCH = 10240              ; works at the same time. Criterion: 4 times what this card starts at once, 2560
CARD_FIRST = 1024               ; turns of the first stretch. Criterion
CARD_SHORT = 60                 ; milliseconds. Measured with 16 between two readings of the clock
CARD_LONG  = 250                ; 8 times less than what Windows waits
CARD_SEAL  = 20261229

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
CA_PLAT = CA_API+112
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
CA_LINE = CA_PLAT+160
CA_LIST = CA_LINE+256
CA_SIZE = CA_LIST+CARD_BATCH*8

P_NEXT = 0                      ; a translation, already built
P_TEXT = 8
P_KERNEL = 16                   ; 0 = the driver did not want it
P_PLACES = 24
P_TURNS = 32
P_SIZE = 40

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
        xor esi, esi
        xor r12d, r12d                  ; the translation of all the ones of this trip
        xor eax, eax
        mov rdx, [rdi+R_JOBS]
.look:  cmp rax, [rdi+R_COUNT]
        jae .picked
        mov r8, [rdx+rax*8]
        inc rax
        cmp qword [r8+J_STATE], 3
        jne .look
        mov r9, [r8+J_CARD]
        test rsi, rsi
        cmovz r12, r9
        cmp r9, r12
        jne .look
        mov [r13+rsi*8], r8
        inc rsi
        cmp rsi, CARD_BATCH
        jb .look
.picked:
        test rsi, rsi
        jz .end
        mov [r15+CA_COUNT], rsi
        call card_run
        mov r14d, 0
        adc r14d, r14d                  ; 1 = nothing was done there
        crew_lock
        xor r12d, r12d
.each:  mov rsi, [r13+r12*8]
        test r14d, r14d
        jnz .rower
        mov rax, r12
        call card_place
        cmp qword [rdx], -1
        jne .rower
        mov rax, [rdx+64*8]
        mov rcx, rax
        xor rcx, CARD_SEAL
        cmp rcx, [rdx+128*8]
        jne .rower
        cmp dword [rdi+R_TYPE], 1
        jne .answer
        shl rax, 2
.answer:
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
        mov rax, [r15+CA_AREA]
        test rax, rax
        jz .group
        mov qword [r15+CA_AREA], 0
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
        call card_tell
        lea rcx, [card_gate]
        call [ReleaseSRWLockExclusive]
        card_leave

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
        mov r8d, 8
        mov edx, 1
        xor r9d, r9d
        call card_buffer
        mov [r15+CA_LEFT_AT], rax
        test rax, rax
        jz .end
        mov qword [r15+CA_READY], 1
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

; r12 = a translation -> rax = its program, already built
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
        mov ecx, [r12+8]
        mov [rax+P_PLACES], rcx
        mov qword [rax+P_TURNS], CARD_FIRST
        lea rax, [r12+12]
        mov [rsp+80], rax
        mov rax, [r12]
        sub rax, 4
        mov [rsp+88], rax
        mov rcx, [r15+CA_CTX]
        mov edx, 1
        lea r8, [rsp+80]
        lea r9, [rsp+88]
        lea rax, [r15+CA_ERR]
        mov [rsp+32], rax
        call qword [r15+CL_SOURCE]
        test rax, rax
        jz .done
        mov rdi, rax
        mov rcx, rax
        mov edx, 1
        lea r8, [r15+CA_DEV]
        xor r9d, r9d
        mov [rsp+32], r9
        mov [rsp+40], r9
        call qword [r15+CL_BUILD]
        test eax, eax
        jz .built
        call card_blame
        jmp .done
.built: mov rcx, rdi
        lea rdx, [card_kernel]
        lea r8, [r15+CA_ERR]
        call qword [r15+CL_KERNEL]
        mov [rsi+P_KERNEL], rax
.done:  mov rax, rsi
.end:   card_leave

; The works of CA_LIST, all with the translation r12. Carry = nothing was done
card_run:
        card_enter
        cmp qword [r15+CA_READY], 1
        jne .no
        test r12, r12
        jz .no
        call card_program
        cmp qword [rax+P_KERNEL], 0
        je .no
        mov r14, rax
        mov rcx, [rax+P_PLACES]
        mov [r15+CA_PLACES], rcx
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
        ; what each one gets
        xor edi, edi
.work:  mov rax, rdi
        call card_place
        cmp rdi, [r15+CA_COUNT]
        jae .filler
        mov r8, [r15+CA_LIST+rdi*8]
        mov r9, [r8+J_ARGS]
        mov rcx, [r9]
        shr rcx, 3
.arg:   dec rcx
        js .full
        mov rax, [r8+rcx*8+J_VALUES]
        cmp dword [r9+rcx*8+8], 1
        jne .put
        test al, 1
        jz .small
        mov qword [rdx], -2             ; it does not fit there
.small: sar rax, 2
.put:   lea r10, [rcx+2]
        shl r10, 9
        mov [rdx+r10], rax
        jmp .arg
.filler:
        mov qword [rdx], -1             ; the last group is always whole
.full:  inc rdi
        cmp rdi, [r15+CA_ITEMS]
        jb .work
        mov edx, 33                     ; to read and write, and it starts as this one
        mov r8, rsi
        mov r9, [r15+CA_AREA]
        call card_buffer
        mov [r15+CA_BUF], rax
        test rax, rax
        jz .no
        xor edx, edx
        mov r8d, 8
        lea r9, [r15+CA_BUF]
        call .give
        mov edx, 1
        mov r8d, 8
        lea r9, [r15+CA_LEFT_AT]
        call .give
        mov qword [r15+CA_LAST], 0
.stretch:
        mov qword [r15+CA_LEFT], 0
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
        mov rdx, [r14+P_KERNEL]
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
        mov rcx, [r15+CA_BUF]
        call qword [r15+CL_RELEASE]
        clc
        jmp .end
.broken:                                ; the driver does not answer: from here on, there is no card
        mov qword [r15+CA_READY], 2
        mov rcx, [r15+CA_BUF]
        call qword [r15+CL_RELEASE]
.no:    stc
.end:   lea rsp, [rbp-48]
        pop r15 r14 r13 r12 rdi rsi rbp
        ret
.give:  enter_api                       ; edx = argument, r8 = its bytes, r9 = where
        mov rcx, [r14+P_KERNEL]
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
        cmp al, 4
        ja .letter
        movzx eax, al
        mov rax, [r15+rax*8+CA_JOBS-8]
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

card_told db 'placa: ', 1, ' hechos, ', 2, ' para los remeros, ', 3, ' tramos, el más largo ', 4, ' ms', 10, 0
card_env_name db 'ADN_PLACA', 0
card_say_name db 'ADN_PLACA_DICE', 0
card_library db 'OpenCL.dll', 0
card_kernel db 'K', 0
card_names db 'clGetPlatformIDs', 0, 'clGetDeviceIDs', 0, 'clCreateContext', 0, 'clCreateCommandQueue', 0
        db 'clCreateProgramWithSource', 0, 'clBuildProgram', 0, 'clGetProgramBuildInfo', 0, 'clCreateKernel', 0
        db 'clCreateBuffer', 0, 'clReleaseMemObject', 0, 'clSetKernelArg', 0, 'clEnqueueNDRangeKernel', 0
        db 'clEnqueueReadBuffer', 0, 'clEnqueueWriteBuffer', 0, 0
