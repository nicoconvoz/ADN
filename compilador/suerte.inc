; Luck, an idea of Nicolas Astorga: the rowers race. Each one counts its turns in its own while, and the first to arrive closes
; the gate for all of them. What they rowed is added up, and that number goes through the hash of the conceptual map.
;
; No clock is asked. How far they race is what gives the luck: with 1,000 turns the sum was always 1003, because each one
; finishes before the next one is awake. With 1,000,000, 640 races gave 640 different sums, and 598 with a single processor, where
; the most repeated one came out 13 times: 5.6 bits. Eight races would be 45 bits there, if none depends on another, and more here;
; they take 5 ms.
RACE  = 1000000
RACES = 8
GOLD  = 9E3779B97F4A7C15h        ; the same as in estructuras.inc

macro hashed h, value {                 ; one step of the hash; r9 = GOLD
        xor h, value
        imul h, r9 }

toss:                                   ; -> [luck], [turns], [racers]
        push rbp
        mov rbp, rsp
        push rbx rsi rdi r12 r13 r14
        sub rsp, 48
        mov ecx, 0FFFFh
        call [GetActiveProcessorCount]
        mov ecx, 1
        test eax, eax
        cmovz eax, ecx
        mov [racers], eax
        mov r12d, eax
        mov ecx, eax
        shl rcx, 6
        call reserve                    ; a line of 64 bytes for each one: its turns and its thread
        mov r13, rax
        mov r9, GOLD
        mov [luck], r9
        mov [turns], 0
        mov r14d, RACES
.race:  mov [race_gate], 0
        mov ebx, r12d
        mov rsi, r13
.start: xor ecx, ecx
        mov edx, 10000h
        lea r8, [racer]
        mov r9, rsi
        mov qword [rsp+32], 10000h      ; that is all its stack
        mov qword [rsp+40], 0
        call [CreateThread]
        mov [rsi+8], rax
        test rax, rax
        jnz .started
        mov rcx, rsi                    ; there is no other: this one rows
        call racer
.started:
        add rsi, 64
        dec ebx
        jnz .start
        mov ebx, r12d
        mov rsi, r13
        xor edi, edi
.wait:  mov rcx, [rsi+8]
        test rcx, rcx
        jz .rowed
        mov edx, -1
        call [WaitForSingleObject]
        mov rcx, [rsi+8]
        call [CloseHandle]
.rowed: add rdi, [rsi]
        add rsi, 64
        dec ebx
        jnz .wait
        add [turns], rdi
        mov rax, [luck]
        mov r9, GOLD
        hashed rax, rdi
        rol rax, 32
        mov [luck], rax
        dec r14d
        jnz .race
        add rsp, 48
        pop r14 r13 r12 rdi rsi rbx
        pop rbp
        ret

racer:  xor eax, eax                    ; rcx = its line
.turn:  inc rax
        cmp rax, RACE
        jae .arrived
        cmp [race_gate], 0
        je .turn
        jmp .out
.arrived:
        mov [race_gate], 1
.out:   mov [rcx], rax
        xor eax, eax
        ret

hash_text:                              ; rdx = bytes, rcx = count, rax = hash so far -> rax
        mov r9, GOLD
        test rcx, rcx
        jz .end
.byte:  movzx r8d, byte [rdx]
        hashed rax, r8
        inc rdx
        dec rcx
        jnz .byte
.end:   rol rax, 32
        ret

draw:                                   ; ecx = how many -> eax = 0 to ecx-1
        mov rax, [luck]
        mov r9, GOLD
        hashed rax, r9
        rol rax, 32
        mov [luck], rax
        mov ecx, ecx
        mul rcx                         ; the high part: the luck as a fraction of 2^64, times how many
        mov eax, edx
        ret
