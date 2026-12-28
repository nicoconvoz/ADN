; Integers without a limit. A value in a register or a variable is either
;   small: the number times 4 (62 bits), or
;   big:   the address of its digits plus 1.
; So one look at the low bits tells them apart, and small ones are added and compared as they are.
;
; Digits: a qword with their count, and the sign in its highest bit; then the digits, of 64 bits each, lowest
; first. Every number has one form only: the last digit is not zero, and what fits as small is never big.
;
; Who owns the digits, so that nothing has to be searched for and collected later:
;   - results of operations live in the arena, a stack of memory. A function gives back what it took when it
;     returns, and a loop at the end of each turn (the compiler moves ATOP back).
;   - each variable owns a buffer with room for its value (rt_hold copies it there).
;   - each place of a structure owns its digits, except the ones that share the starting value of the grid.

SMALL_TOP = 1 shl 61            ; small numbers go from -SMALL_TOP to SMALL_TOP - 1
SIGN_BIT = 63
FRACTION = 62                   ; in the same qword: they are the two numbers of a decimal (decimales.inc)
ROOTS = 61                      ; and with this one too, the terms of one with roots (raices.inc)
macro only_count reg { shl reg, 3
  shr reg, 3 }
macro with_fractions routine { local .whole
  call any_fraction
  jnz routine
  .whole: }
macro with_roots routine { call any_roots
  jnz routine }

; Frame of the routines made of these operations: decimals, roots, and showing a long number
Q_LINE = 48                     ; below rbp
Q_TOP  = 56                     ; the arena as it was
Q_A = 64                        ; numerator and denominator of the left one
Q_B = 72
Q_C = 80                        ; of the right one
Q_D = 88
Q_G = 96
Q_X = 104
Q_Y = 112
macro dec_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 88
  mov r8d, r8d
  mov [rbp-Q_LINE], r8
  mov r9, [rbx+ATOP]
  mov [rbp-Q_TOP], r9 }
macro dec_leave { lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }

arena_init:
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 112
        mov dword [rsp+40], 64
        lea rcx, [rsp+40]
        call [GlobalMemoryStatusEx]
        mov rdx, [rsp+40+24]            ; all the memory the machine can give: only addresses are taken
        and rdx, -10000h
        mov [rbx+AEND], rdx
        xor ecx, ecx
        mov r8d, 2000h                  ; MEM_RESERVE
        mov r9d, 4
        call [VirtualAlloc]
        mov [rbx+ATOP], rax
        mov rdx, [rbx+AEND]
        mov [rbx+AEND], rax             ; nothing usable yet
        add rdx, rax
        mov [rbx+ALIMIT], rdx
        mov [rbx+ABASE], rax
        leave
        ret

; rcx = digits -> rax = room for them and their count, in the arena. Keeps rcx, rdx.
arena_take:
        mov rax, [rbx+ATOP]
        lea r9, [rax+rcx*8+8]
        cmp r9, [rbx+AEND]
        ja .more
        mov [rbx+ATOP], r9
        ret
.more:  push rcx
        push rdx
        enter_api
        mov [rbx+LINE], r8d
        mov rcx, [rbx+AEND]
        mov rdx, r9                     ; as much as is needed, and at least as much as there was
        sub rdx, rcx
        mov rax, rcx
        sub rax, [rbx+ABASE]
        cmp rdx, rax
        cmovb rdx, rax
        add rdx, 0FFFFh
        and rdx, -10000h
        mov rax, [rbx+ALIMIT]
        sub rax, rcx
        cmp rdx, rax
        cmova rdx, rax
        add rax, rcx
        cmp r9, rax
        ja .full
        mov [rsp+40], rdx
        mov r8d, 1000h                  ; MEM_COMMIT
        mov r9d, 4
        call [VirtualAlloc]
        test rax, rax
        jz .full
        mov rdx, [rsp+40]
        add [rbx+AEND], rdx
        leave
        mov r8d, [rbx+LINE]
        pop rdx
        pop rcx
        jmp arena_take
.full:  mov r8d, [rbx+LINE]
        fail m_memory

; What is shown between these two is written in a text of the arena. rcx = room for its bytes, r8d = line; keeps rax.
aside_start:
        push rax
        add rcx, 15                     ; it is written in whole qwords
        shr rcx, 3
        call arena_take
        add rax, 8
        mov [rbx+TEXTTO], rax
        mov rcx, rax
        pop rax
        ret                             ; rcx = its first byte
aside_end:                              ; rcx = its first byte -> rax = the text
        xor eax, eax
        xchg rax, [rbx+TEXTTO]
        sub rax, rcx
        mov [rcx-8], rax
        lea rax, [rcx-8]
        ret

; rax = number, rdx = room for one digit -> rdx = digits, rcx = how many, rax = 1 if negative
big_view:
        test al, 1
        jnz .big
        sar rax, 2
        mov r9, rax
        sar r9, 63
        xor rax, r9
        sub rax, r9
        mov [rdx], rax
        xor ecx, ecx
        test rax, rax
        setnz cl
        and r9d, 1
        mov rax, r9
        ret
.big:   lea rdx, [rax+7]
        mov rcx, [rax-1]
        mov rax, rcx
        shr rax, SIGN_BIT
        btr rcx, SIGN_BIT
        ret

; Frame of the operations: both operands seen through big_view
A_ONE = 48                      ; below rbp
B_ONE = 56
A_SIGN = 64
B_SIGN = 72
S_1 = 80
S_2 = 88
S_3 = 96
S_4 = 104
S_LINE = 112
; and of the division
D_ROOM = S_1                    ; result
D_U = S_2                       ; dividend, shifted
D_V = S_3                       ; divisor, shifted
D_REST = S_4                    ; 1 = the rest is wanted, 2 = both
macro big_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 88
  mov [rbp-S_LINE], r8
  mov [rbp-S_1], rcx
  lea rdx, [rbp-A_ONE]
  call big_view
  mov [rbp-A_SIGN], rax
  mov r13, rdx                  ; r13, r14 = digits and count of the left one
  mov r14, rcx
  mov rax, [rbp-S_1]
  lea rdx, [rbp-B_ONE]
  call big_view
  mov [rbp-B_SIGN], rax
  mov r15, rdx                  ; r15, rsi = of the right one
  mov rsi, rcx }
macro big_leave { lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }

; rdi = room taken last in the arena, rcx = digits written there, rax = sign: gives it its only form -> rax
big_finish:
.trim:  test rcx, rcx
        jz .zero
        cmp qword [rdi+rcx*8], 0
        jne .sized
        dec rcx
        jmp .trim
.zero:  mov [rbx+ATOP], rdi
        xor eax, eax
        ret
.sized: cmp rcx, 1
        jne .big
        mov rdx, [rdi+8]
        mov r9, SMALL_TOP
        add r9, rax                     ; one more fits below zero
        cmp rdx, r9
        jae .big
        mov [rbx+ATOP], rdi
        neg rax
        xor rdx, rax
        sub rdx, rax
        lea rax, [rdx*4]
        ret
.big:   lea rdx, [rdi+rcx*8+8]
        mov [rbx+ATOP], rdx
        shl rax, SIGN_BIT
        or rax, rcx
        mov [rdi], rax
        lea rax, [rdi+1]
        ret

; r13, r14 against r15, rsi, by size: flags as an unsigned comparison
big_against:
        mov rcx, r14
        cmp rcx, rsi
        jne .end
.next:  test rcx, rcx
        jz .end
        mov rax, [r13+rcx*8-8]
        cmp rax, [r15+rcx*8-8]
        jne .end
        dec rcx
        jmp .next
.end:   ret

swap_operands:
        xchg r13, r15
        xchg r14, rsi
        ret

; rax, rcx = numbers, r8d = line -> rax
rt_big_sub:
        with_fractions dec_sub
        big_enter
        xor qword [rbp-B_SIGN], 1
        jmp rt_big_add.signed
rt_big_add:
        with_fractions dec_add
        big_enter
.signed:
        mov rax, [rbp-A_SIGN]
        cmp rax, [rbp-B_SIGN]
        jne .apart
        cmp r14, rsi                    ; the longest first
        jae .ordered
        call swap_operands
.ordered:
        lea rcx, [r14+1]
        mov r8, [rbp-S_LINE]
        call arena_take
        mov rdi, rax
        mov r10, r14
        sub r10, rsi
        xor r9d, r9d
        mov rcx, rsi
        test rcx, rcx                   ; also clears the carry, which lives through both loops
        jz .rest
.both:  mov rax, [r13+r9*8]
        adc rax, [r15+r9*8]
        mov [rdi+r9*8+8], rax
        lea r9, [r9+1]
        dec rcx
        jnz .both
.rest:  inc r10
        dec r10
        jz .last
.one:   mov rax, [r13+r9*8]
        adc rax, 0
        mov [rdi+r9*8+8], rax
        lea r9, [r9+1]
        dec r10
        jnz .one
.last:  setc al
        movzx eax, al
        mov [rdi+r9*8+8], rax
        lea rcx, [r9+1]
        mov rax, [rbp-A_SIGN]
        call big_finish
        big_leave
.apart: call big_against                ; the smallest is taken from the largest, which gives the sign
        jae .take
        call swap_operands
        mov rax, [rbp-B_SIGN]
        mov [rbp-A_SIGN], rax
.take:  mov rcx, r14
        mov r8, [rbp-S_LINE]
        call arena_take
        mov rdi, rax
        mov r10, r14
        sub r10, rsi
        xor r9d, r9d
        mov rcx, rsi
        test rcx, rcx
        jz .rest2
.both2: mov rax, [r13+r9*8]
        sbb rax, [r15+r9*8]
        mov [rdi+r9*8+8], rax
        lea r9, [r9+1]
        dec rcx
        jnz .both2
.rest2: inc r10
        dec r10
        jz .done
.one2:  mov rax, [r13+r9*8]
        sbb rax, 0
        mov [rdi+r9*8+8], rax
        lea r9, [r9+1]
        dec r10
        jnz .one2
.done:  mov rcx, r14
        mov rax, [rbp-A_SIGN]
        call big_finish
        big_leave

rt_big_mul:
        with_fractions dec_mul
        big_enter
        lea rcx, [r14+rsi]
        mov r8, [rbp-S_LINE]
        call arena_take
        push rax
        lea rdi, [rax+8]
        xor eax, eax
        rep stosq
        pop rdi
        test r14, r14
        jz .done
        xor r11d, r11d                  ; digit of the right one
.row:   cmp r11, rsi
        jae .done
        mov r10, [r15+r11*8]
        lea r8, [rdi+r11*8+8]
        xor r9d, r9d                    ; carry
        xor ecx, ecx
.digit: mov rax, [r13+rcx*8]
        mul r10
        add rax, r9
        adc rdx, 0
        add [r8+rcx*8], rax
        adc rdx, 0
        mov r9, rdx
        inc rcx
        cmp rcx, r14
        jb .digit
        mov [r8+rcx*8], r9
        inc r11
        jmp .row
.done:  lea rcx, [r14+rsi]
        mov rax, [rbp-A_SIGN]
        xor rax, [rbp-B_SIGN]
        call big_finish
        big_leave

; rax, rcx = numbers -> flags as the signed comparison of rax with rcx
rt_compare:
        with_fractions dec_compare
        big_enter
        mov rax, [rbp-A_SIGN]
        cmp rax, [rbp-B_SIGN]
        jne .signs
        call big_against
        seta al
        setb cl
        sub al, cl
        movsx eax, al
        cmp qword [rbp-A_SIGN], 0
        je .end
        neg eax                         ; below zero, the largest is the smallest
        jmp .end
.signs: mov eax, 1
        cmp qword [rbp-A_SIGN], 0
        je .end
        neg eax
.end:   lea rsp, [rbp-40]
        pop r15 r14 r13 rdi rsi rbp
        cmp eax, 0
        ret

; For numbers of 4 bits, times 4: a / b and a OJ b at 16 * a + b
quotients:
repeat 16
  top = % - 1
  repeat 16
    if % = 1
      db 0
    else
      db top / (% - 1) * 4
    end if
  end repeat
end repeat
rests:
repeat 16
  top = % - 1
  repeat 16
    if % = 1
      db 0
    else
      db top mod (% - 1) * 4
    end if
  end repeat
end repeat

; rax, rcx = positive integers, the second one with two digits at least, r8d = line -> rax = quotient, and if it is not 0,
; rdx = rest: the same work gives both
rt_div_rem:
        mov r10d, 2
        jmp rt_rem.big

; rax / rcx, r8d = line. The quotient is cut towards zero; the rest has the sign of the dividend.
;
; It fits itself to the size of the numbers, an idea of Nicolas Astorga: each step is only as wide as it has to be. Measured
; from 2 to 64 bits, these are the steps that pay for asking. Up to 4 bits, the answer is already written; then the division of
; 32 bits, up to 1.073.741.823, that times 4 is the last one; then the one of the decimals of the processor, up to 53 bits;
; and the one of 64. Those of 8 and 16 bits hardly take less than the one of 32, and asking for them costs more.
macro fitted_division answers, slow { local .short, .none
  mov rdx, rax
  or rdx, rcx
  cmp rdx, 16 * 4
  jae .short
  shr ecx, 2
  jz .none
  lea r9, [answers]
  lea eax, [rax*4+rcx]
  movzx eax, byte [r9+rax]
  ret
.none:  jmp rt_rem.zero
.short: test dl, 1
  jnz slow
  shr rdx, 32                           ; leaves the 0 that div wants
  jnz slow
  test ecx, ecx
  jz slow
  div ecx }
rt_div:
        fitted_division quotients, .slow
        shl rax, 2
        ret
.slow:  xor r10d, r10d
        jmp rt_rem.any
rt_rem:
        fitted_division rests, .slow
        mov eax, edx
        ret
.slow:  mov r10d, 1
.any:   test rcx, rcx
        jz .zero
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz .big
        mov r9, rax                     ; without their signs, do both have up to 53 bits?
        sar r9, 63
        xor r9, rax
        mov rdx, rcx
        sar rdx, 63
        xor rdx, rcx
        or rdx, r9
        shr rdx, 53
        jnz .whole
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        cvtsi2sd xmm0, rax
        cvtsi2sd xmm1, rcx
        divsd xmm0, xmm1                ; an exact quotient that is not an integer is at least 1 / rcx away from the next one:
        cvttsd2si rdx, xmm0             ; more than what is rounded here, so cutting it gives the right one
        test r10d, r10d
        jz .cut
        imul rdx, rcx
        sub rax, rdx
        ret
.cut:   lea rax, [rdx*4]
        ret
.whole: mov r9, rax
        cqo
        idiv rcx                        ; both times 4: so is the rest, but not the quotient
        test r10d, r10d
        jnz .rest
        mov rdx, rax
        shl rdx, 2
        sar rdx, 2
        cmp rdx, rax
        jne .edge
        shl rax, 2
        ret
.edge:  mov rax, r9                     ; -SMALL_TOP / -1
        jmp .big
.rest:  mov rax, rdx
        ret
.zero:  fail m_zero

; Long division by the method of paper and pencil, with digits of 64 bits: each digit of the quotient is
; guessed from the first ones, and the guess is at most one too many when it reaches the subtraction.
.big:   with_fractions dec_rem          ; only a rest: the division of decimals is another one
        push r10
        push rax
        big_enter
        mov rax, [rbp+16]               ; the flag pushed above
        mov [rbp-D_REST], rax
        call big_against
        jae .divide
        xor eax, eax                    ; smaller than the divisor: nothing, and the rest is all of it
        cmp qword [rbp-D_REST], 1
        jne .out
        mov rax, [rbp+8]
.out:   lea rsp, [rbp-40]
        pop r15 r14 r13 rdi rsi rbp
        add rsp, 16
        ret
.divide:
        mov rcx, r14                    ; room for the quotient or the rest
        mov r8, [rbp-S_LINE]
        call arena_take
        mov [rbp-D_ROOM], rax
        mov rdi, rax
        cmp rsi, 1
        jne .long
        mov r10, [r15]                  ; by one digit
        xor edx, edx
        mov rcx, r14
.short: mov rax, [r13+rcx*8-8]
        div r10
        mov [rdi+rcx*8], rax
        dec rcx
        jnz .short
        mov rcx, r14
        cmp qword [rbp-D_REST], 0
        je .quotient
        mov [rdi+8], rdx
        mov ecx, 1
        jmp .remainder
.quotient:
        mov rax, [rbp-A_SIGN]
        xor rax, [rbp-B_SIGN]
        call big_finish
        jmp .out
.remainder:
        mov rax, [rbp-A_SIGN]
        call big_finish
        jmp .out

.long:  lea rcx, [r14+1]
        call arena_take
        add rax, 8
        mov [rbp-D_U], rax
        mov rcx, rsi
        call arena_take
        add rax, 8
        mov [rbp-D_V], rax
        bsr rcx, [r15+rsi*8-8]          ; both shifted until the divisor starts with a 1
        xor ecx, 63
        mov rdi, rax
        mov r9, rsi
.shift_v:
        mov rax, [r15+r9*8-8]
        xor edx, edx
        cmp r9, 1
        je .low_v
        mov rdx, [r15+r9*8-16]
.low_v: shld rax, rdx, cl
        mov [rdi+r9*8-8], rax
        dec r9
        jnz .shift_v
        mov rdi, [rbp-D_U]
        mov rdx, [r13+r14*8-8]
        xor eax, eax
        shld rax, rdx, cl
        mov [rdi+r14*8], rax
        mov r9, r14
.shift_u:
        mov rax, [r13+r9*8-8]
        xor edx, edx
        cmp r9, 1
        je .low_u
        mov rdx, [r13+r9*8-16]
.low_u: shld rax, rdx, cl
        mov [rdi+r9*8-8], rax
        dec r9
        jnz .shift_u
        mov [rbp-A_ONE], rcx            ; the digits seen there are no longer needed
        mov r15, [rbp-D_V]
        mov r13, r14
        sub r13, rsi                    ; position of the digit of the quotient

.digit: mov rdi, [rbp-D_U]
        lea rdi, [rdi+r13*8]            ; the part of the dividend under the divisor
        mov r10, [r15+rsi*8-8]          ; first digit of the divisor
        mov rdx, [rdi+rsi*8]
        mov rax, [rdi+rsi*8-8]
        cmp rdx, r10
        jae .top
        div r10
        mov r8, rax                     ; the guess
        mov r9, rdx                     ; what it leaves
        jmp .check
.top:   mov r8, -1
        mov r9, rax
        add r9, r10
        jc .subtract
.check: mov rax, r8                     ; against the second digit
        mul qword [r15+rsi*8-16]
        cmp rdx, r9
        jb .subtract
        ja .lower
        cmp rax, [rdi+rsi*8-16]
        jbe .subtract
.lower: dec r8
        add r9, r10
        jnc .check
.subtract:
        xor ecx, ecx
        xor r11d, r11d                  ; carry
.product:
        mov rax, [r15+rcx*8]
        mul r8
        add rax, r11
        adc rdx, 0
        sub [rdi+rcx*8], rax
        adc rdx, 0
        mov r11, rdx
        inc rcx
        cmp rcx, rsi
        jb .product
        sub [rdi+rcx*8], r11
        jnc .guessed
        dec r8                          ; one too many: the divisor goes back
        xor r9d, r9d
        mov rcx, rsi
        clc
.back:  mov rax, [r15+r9*8]
        adc [rdi+r9*8], rax
        lea r9, [r9+1]
        dec rcx
        jnz .back
        adc qword [rdi+r9*8], 0
.guessed:
        cmp qword [rbp-D_REST], 1
        je .next
        mov rax, [rbp-D_ROOM]
        mov [rax+r13*8+8], r8
.next:  dec r13
        jns .digit
        mov rdi, [rbp-D_ROOM]
        cmp qword [rbp-D_REST], 1
        je .unshift
        mov rcx, r14
        sub rcx, rsi
        inc rcx
        cmp qword [rbp-D_REST], 0
        je .quotient
        xor eax, eax
        call big_finish
        mov [rbp-D_ROOM], rax
        mov rdi, [rbx+ATOP]             ; the rest goes after it, over what is no longer needed: never past where it comes from
        call .unshift
        mov rdx, rax
        mov rax, [rbp-D_ROOM]
        jmp .out
.unshift:
        mov rcx, [rbp-A_ONE]
        mov r13, [rbp-D_U]
        xor r9d, r9d
.right: mov rax, [r13+r9*8]
        mov rdx, [r13+r9*8+8]
        shrd rax, rdx, cl
        mov [rdi+r9*8+8], rax
        inc r9
        cmp r9, rsi
        jb .right
        mov rcx, rsi
        cmp qword [rbp-D_REST], 1
        je .remainder
        xor eax, eax
        jmp big_finish

; rax = big number, rdx = address of the buffer of a variable, r8d = line -> rax = the number, kept there.
; The buffer has its capacity before the count. It doubles when short and halves when a quarter is used.
rt_hold:
        push rsi
        push rdi
        push r13
        lea rsi, [rax-1]
        mov rdi, [rdx]
        cmp rsi, rdi
        je .end
        mov rcx, [rsi]
        only_count rcx
        test rdi, rdi
        jz .new
        mov rax, [rdi-8]
        cmp rcx, rax
        ja .short
        shl rcx, 2
        cmp rcx, rax
        ja .copy
        shr rcx, 1                      ; twice what is used
        jmp .change
.short: add rax, rax
        cmp rcx, rax
        cmovb rcx, rax
.change:
        push rcx
        push rdx
        push r8
        lea rax, [rdi-8]
        call free_text
        pop r8
        pop rdx
        pop rcx
.new:   mov r13, rdx
        push rcx
        lea rcx, [rcx*8+16]
        call take
        pop rcx
        mov [rax], rcx
        lea rdi, [rax+8]
        mov [r13], rdi
.copy:  lea rax, [rdi+1]
        mov rcx, [rsi]
        only_count rcx
        inc rcx
        rep movsq
        jmp .out
.end:   lea rax, [rsi+1]
.out:   pop r13
        pop rdi
        pop rsi
        ret

; rax = big number that a function returns, rcx = where its part of the arena starts -> rax = the number there,
; and the rest is given back
rt_lower:
        push rsi
        push rdi
        push r13
        lea rsi, [rax-1]
        mov [rbx+ATOP], rcx
        mov r13, rcx
        cmp rsi, rcx                    ; what comes from the arena moves down; the rest may need room
        jae .inside
        mov rcx, [rsi]
        only_count rcx
        call arena_take
        jmp .move
.inside:
        cmp rsi, [rbx+ALIMIT]
        jae .outside
        mov rcx, [rsi]
        only_count rcx
        lea rax, [r13+rcx*8+8]
        mov [rbx+ATOP], rax
        jmp .move
.outside:
        mov rcx, [rsi]
        only_count rcx
        call arena_take
.move:  mov rdi, r13
        inc rcx
        rep movsq
        lea rax, [r13+1]
        pop r13
        pop rdi
        pop rsi
        ret

; rax = big number, r8d = line -> rax = a copy that belongs to a place of a structure. Keeps rcx, rdx.
big_clone:
        push rsi
        push rdi
        push rcx
        push rdx
        lea rsi, [rax-1]
        mov rcx, [rsi]
        only_count rcx
        inc rcx
        push rcx
        shl rcx, 3
        call take
        pop rcx
        mov rdi, rax
        rep movsq
        inc rax
        pop rdx
        pop rcx
        pop rdi
        pop rsi
        ret

; Structures with integers. D_BIGS counts the big ones and the starting value, so a structure without them costs nothing more.
; Same arguments as the routine without _int.
rt_append_int:
        test al, 1
        jz rt_append
        cmp qword [rcx+D_MODE], LIST
        jne rt_append
        call big_clone
        inc qword [rcx+D_BIGS]
        jmp rt_append

rt_set_int:
        test al, 1
        jnz .big
        cmp qword [rdx+D_BIGS], 0
        je rt_set
.big:   push rax
        push rcx
        push rdx
        mov rax, rcx
        call rt_get
        pop rdx
        pop rcx
        xchg rax, [rsp]                 ; the old value waits on the stack
        test al, 1
        jz .set
        mov r9, [rsp]                   ; if it takes as much as the old one, it goes over it: no memory comes or goes
        test r9b, 1
        jz .new
        cmp r9, [rdx+D_DEF]             ; shared
        je .new
        mov r10, [rax-1]
        mov r11, [r9-1]
        xor r11, r10
        only_count r11
        jnz .new
        only_count r10
.over:  mov r11, [rax-1+r10*8]
        mov [r9-1+r10*8], r11
        dec r10
        jns .over
        pop rax
        ret
.new:   call big_clone
        inc qword [rdx+D_BIGS]
.set:   push rdx
        call rt_set
        pop rdx
        pop rax
; rax = value that leaves a place of rdx
drop_value:
        test al, 1
        jz .end
        cmp rax, [rdx+D_DEF]            ; shared
        je .end
        dec qword [rdx+D_BIGS]
        dec rax
        jmp free_text
.end:   bt qword [rdx+D_BIGS], TEXTS
        jc drop_text
        ret

; rax = structure with big numbers: gives them back, except what it shares with D_DEF. Keeps rax.
free_bigs:
        push rsi
        push rdi
        push r13
        push rax
        mov rdx, rax
        call each_place
.next:  dec rdi
        js .default
        mov rax, [rsi]
        add rsi, r13
        mov rdx, [rsp]
        call drop_value
        jmp .next
.default:
        mov rdx, [rsp]
        mov rax, [rdx+D_DEF]
        test al, 1
        jnz .digits
        bt qword [rdx+D_BIGS], TEXTS
        jnc .end
        test rax, rax
        jz .end
        call text_drop
        jmp .end
.digits:
        dec rax
        call free_text
.end:   pop rax
        pop r13
        pop rdi
        pop rsi
        ret

; rdx = structure -> rsi = first value, rdi = how many, r13 = bytes from one to the next. The empty places of a
; sparse grid hold 0, which is small.
each_place:
        mov rsi, [rdx+D_PTR]
        mov rdi, [rdx+D_CAP]
        mov r13d, 8
        cmp qword [rdx+D_MODE], DENSE
        je .end
        mov rdi, [rdx+D_USED]
        cmp qword [rdx+D_MODE], LIST
        je .end
        mov rdi, [rdx+D_CAP]
        mov r13d, 16
        add rsi, 8
.end:   ret

; rax = structure just copied from another: it gets its own big numbers. Keeps rax.
own_bigs:
        bt qword [rax+D_BIGS], TEXTS
        jc own_texts
        push rsi
        push rdi
        push r13
        push r14
        push rax
        mov rdx, rax
        mov r14, [rdx+D_DEF]            ; the shared one, before and after
        mov rax, r14
        test al, 1
        jz .places
        call big_clone
        mov [rdx+D_DEF], rax
.places:
        call each_place
.next:  dec rdi
        js .end
        mov rax, [rsi]
        test al, 1
        jz .skip
        cmp rax, r14
        jne .clone
        mov rax, [rsp]
        mov rax, [rax+D_DEF]
        jmp .put
.clone: call big_clone
.put:   mov [rsi], rax
.skip:  add rsi, r13
        jmp .next
.end:   pop rax
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = big number, r8d = line: shows it. Dividing by 10^19 again and again takes the square of its length in divisions of the
; processor, which are slow. So a long one is cut in halves by a power of 10, and each half in two: those divisions are made
; of products.
SHOWN_TOGETHER = 8              ; the shortest power has 19 digits this many times, the digits of 64 bits that it takes
SHOWN_CUT = 10                  ; from this many digits of 64 bits on it is cut. Measured: with 9 it costs more, with 11 less.
show_big:
        bt qword [rax-1], FRACTION
        jc show_fraction
        dec_enter
        mov rsi, rax
        bt qword [rsi-1], SIGN_BIT
        jnc .positive
        lea rdx, [m_minus]
        mov ecx, m_minus_len
        call rt_write
        mov rcx, rsi
        xor eax, eax
        mov r8, [rbp-Q_LINE]
        call rt_big_sub
        mov rsi, rax
.positive:
        mov r13, [rsi-1]
        lea rcx, [r13+r13*4+4]          ; 20 decimal digits for each one, in qwords and rounded up
        shr rcx, 1
        push rcx
        inc rcx                         ; what is past the end can be read
        mov r8, [rbp-Q_LINE]
        call arena_take
        pop rcx
        lea rdi, [rax+rcx*8+8]          ; written backwards
        mov [rbp-Q_A], rdi
        mov ecx, -1
        cmp r13, SHOWN_CUT
        jb .cut
        mov ecx, 64
        call arena_take
        mov r15, rax                    ; the powers, each one the square of the one before
        mov ecx, 19*SHOWN_TOGETHER
        call power_ten
        xor r14d, r14d
.power: mov [r15+r14*8], rax
        mov rcx, [rax-1]
        add rcx, rcx
        cmp rcx, r13
        ja .known
        inc r14
        mov rcx, rax
        mov r8, [rbp-Q_LINE]
        call rt_big_mul
        jmp .power
.known: mov ecx, r14d
.cut:   mov rax, rsi
        xor edx, edx
        call decimal_digits
        mov rdx, rdi
        mov rcx, [rbp-Q_A]
        sub rcx, rdi
        call rt_write
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        dec_leave

; rax = integer, not negative, ecx = power to cut it by, or less than 0, edx = digits to fill with zeros, or 0, rdi = end
; of its digits, r15 = powers, frame of dec_enter -> rdi = the first one
decimal_digits:
        push rsi
        push r13
        push r14
        push qword [rbx+ATOP]
        mov rsi, rax
        movsxd r13, ecx
        mov r14d, edx
.next:  test r13, r13
        js .last
        mov rcx, [r15+r13*8]
        mov rax, rsi
        mov r8, [rbp-Q_LINE]
        call rt_div_rem
        dec r13
        test rax, rax
        jz .next                        ; shorter than that power
        push rax
        mov rax, rdx
        mov edx, 19*SHOWN_TOGETHER
        lea ecx, [r13+1]
        shl edx, cl
        mov esi, edx
        mov ecx, r13d
        call decimal_digits
        pop rax
        mov edx, r14d
        sub edx, esi
        test r14d, r14d
        cmovz edx, r14d
        mov ecx, r13d
        call decimal_digits
        jmp .end
.last:  push rdi
        mov rax, rsi
        call few_digits
        pop rcx
        sub rcx, r14
        jmp .filled
.zero:  dec rdi
        mov byte [rdi], '0'
.filled:
        cmp rdi, rcx
        ja .zero
.end:   pop qword [rbx+ATOP]
        pop r14
        pop r13
        pop rsi
        ret

few_digits:                             ; rax = integer, not negative, rdi = end of its digits -> rdi = the first one
        push rsi
        push r13
        push r14
        sub rsp, 8
        mov rdx, rsp
        call big_view
        mov r13, rcx
        mov rsi, rdx
        mov r8, [rbp-Q_LINE]
        call arena_take                 ; a copy to be used up
        mov r14, rax
        mov rcx, r13
        jmp .copied
.copy:  mov rax, [rsi+rcx*8]
        mov [r14+rcx*8+8], rax
.copied:
        dec rcx
        jns .copy
        test r13, r13
        jz .none
.chunk: mov r10, 10000000000000000000
        xor edx, edx
        mov rcx, r13
.divide:
        mov rax, [r14+rcx*8]
        div r10
        mov [r14+rcx*8], rax
        dec rcx
        jnz .divide
        cmp qword [r14+r13*8], 0
        jne .same
        dec r13
.same:  mov rax, rdx
        mov ecx, 19
        mov r10, TENTH                  ; as in show_small
.digit: mov r8, rax
        mul r10
        shr rdx, 3
        mov rax, rdx
        lea rdx, [rdx+rdx*4]
        add rdx, rdx
        sub r8d, edx
        add r8b, '0'
        dec rdi
        mov [rdi], r8b
        dec ecx
        jz .chunked
        test r13, r13                   ; the first group has no zeros in front
        jnz .digit
        test rax, rax
        jnz .digit
.chunked:
        test r13, r13
        jnz .chunk
.end:   add rsp, 8
        pop r14
        pop r13
        pop rsi
        ret
.none:  dec rdi
        mov byte [rdi], '0'
        jmp .end

; rsi = first decimal digit, rdi = their end, r9d = 1 if negative, r8d = line -> rax. All of them are digits.
big_read:
        push r12
        push r13
        push r14
        push r15
        push r9
        mov rax, rdi                    ; 19 decimal digits always fit in one of 64 bits
        sub rax, rsi
        xor edx, edx
        mov ecx, 19
        div rcx
        mov r15, rdx                    ; the first group takes what is left over
        lea rcx, [rax+1]
        call arena_take
        mov r13, rax                    ; room
        xor r14d, r14d                  ; digits in use
        test r15, r15
        jnz .group
.next:  cmp rsi, rdi
        jae .end
        mov r15d, 19
.group: xor r10d, r10d
        mov r11d, 1
.digit: movzx eax, byte [rsi]
        inc rsi
        lea r10, [r10+r10*4]
        lea r10, [r10*2+rax-'0']
        lea r11, [r11+r11*4]
        add r11, r11
        dec r15
        jnz .digit
        xor ecx, ecx                    ; everything so far times 10^digits, plus the group
.times: cmp rcx, r14
        jae .top
        mov rax, [r13+rcx*8+8]
        mul r11
        add rax, r10
        adc rdx, 0
        mov [r13+rcx*8+8], rax
        mov r10, rdx
        inc rcx
        jmp .times
.top:   test r10, r10
        jz .next
        mov [r13+rcx*8+8], r10
        inc r14
        jmp .next
.end:   mov rdi, r13
        mov rcx, r14
        pop rax
        call big_finish
        pop r15
        pop r14
        pop r13
        pop r12
        ret
