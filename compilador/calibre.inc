; A matrix with one denominator for all of it. Idea of Nicolas Astorga: a value is a double variable, with its numerator
; and its denominator, and if the denominator is 1 it is an integer; so the places keep their numerators and the whole
; matrix is linked to a single denominator. Then its operations are the ones of integers.
;
; D_DENOM is that denominator, of one digit, less than SMALL_TOP. 0 says the same as 1, that each place is worth what it
; keeps, because the memory comes zeroed. With another one every place holds an integer, D_DEF too.
;
; It is not seen from outside: only how the values are kept changes. A matrix finds its measure when a whole operation
; asks for it, and lets it go when something that does not fit is written: a root, or a denominator that does not divide
; it. That goes over all the places, but so did the operation that found it. One of integers is never linked in place,
; because whoever lent it may read it as such.

; rax = numerator, any integer, rcx = denominator, r8d = line -> rax = the number
place_value:
        test al, 1
        jnz .any
        test rax, rax
        jz .end
        mov r9, rax
        sar rax, 2
        cqo
        idiv rcx
        test rdx, rdx
        jnz .fraction
        shl rax, 2
.end:   ret
.fraction:
        mov rax, r9
        dec_enter
        sar rax, 2
        mov r13, rax
        mov r14, rcx
        cqo
        xor rax, rdx
        sub rax, rdx
        call common_digit
        mov r15, rax
        mov rax, r14
        xor edx, edx
        div r15
        mov rcx, rax
        mov rax, r13
        cqo
        idiv r15
        call small_fraction
        dec_leave
.any:   shl rcx, 2
        jmp rt_dec_div

; rax = number, rcx = by how much, a multiple of its denominator, r8d = line -> rax = it that many times
place_scaled:
        test al, 1
        jz .small
        mov rdx, 4 or (1 shl FRACTION)  ; one digit above and one below
        cmp [rax-1], rdx
        jne .any
        push rax
        push rcx
        mov r10, rax
        mov r11, [rax+31]
        mov rax, rcx
        xor edx, edx
        div r11
        mul qword [r10+15]
        jo .again
        mov rdx, SMALL_TOP
        cmp rax, rdx
        jae .again
        mov rdx, [r10+7]
        sar rdx, 63
        xor rax, rdx
        sub rax, rdx
        shl rax, 2
        add rsp, 16
        ret
.again: pop rcx
        pop rax
        jmp .any
.small: mov rdx, rax
        imul rdx, rcx
        jo .any
        mov rax, rdx
        ret
.any:   shl rcx, 2
        jmp int_mul

; rax = integer, rcx = a number that divides it, r8d = line -> rax = how many times
place_shrunk:
        test al, 1
        jnz .any
        cqo
        idiv rcx
        ret
.any:   shl rcx, 2
        jmp rt_div

; rdx = structure, r10 = one of the three above, rcx = what it takes, r8d = line: each place becomes that. Keeps rdx.
C_LINE = 48                     ; below rbp
C_TOP  = 56
C_WHAT = 64
C_BY   = 72
C_OLD  = 80                     ; D_DEF as it was: the untouched places of a dense one share its digits
C_NEW  = 88
each_becomes:
        push rbp
        mov rbp, rsp
        push rsi rdi r13 r14 r15
        sub rsp, 56
        mov r8d, r8d
        mov [rbp-C_LINE], r8
        mov rax, [rbx+ATOP]
        mov [rbp-C_TOP], rax
        mov [rbp-C_WHAT], r10
        mov [rbp-C_BY], rcx
        mov r14, rdx
        mov rax, [rdx+D_DEF]
        mov [rbp-C_OLD], rax
        call .become
        mov [rbp-C_NEW], rax
        mov rdx, r14
        call each_place
        mov r15, rdi
.next:  dec r15
        js .end
        mov rax, [rsi]
        test rax, rax
        jz .skip
        cmp rax, [rbp-C_OLD]
        jne .own
        mov rax, [rbp-C_NEW]
        mov [rsi], rax
        jmp .skip
.own:   mov rdi, rax
        call .become
        mov [rsi], rax
        mov rax, rdi
        call .leave
.skip:  add rsi, r13
        jmp .next
.end:   mov rax, [rbp-C_NEW]
        mov [r14+D_DEF], rax
        mov rax, [rbp-C_OLD]
        call .leave
        mov rdx, r14
        lea rsp, [rbp-40]
        pop r15 r14 r13 rdi rsi rbp
        ret
.become:                                ; rax -> rax, with digits of its own if it needs them
        mov rcx, [rbp-C_BY]
        mov r8, [rbp-C_LINE]
        call qword [rbp-C_WHAT]
        test al, 1
        jz .small
        mov r8, [rbp-C_LINE]
        call big_clone
        inc qword [r14+D_BIGS]
        mov rcx, [rbp-C_TOP]
        mov [rbx+ATOP], rcx
.small: ret
.leave: test al, 1
        jz .small
        dec qword [r14+D_BIGS]
        dec rax
        jmp free_text

; rdx = structure, r8d = line: each place is worth what it keeps again. Keeps rax, rcx, rdx.
let_go:
        cmp qword [rdx+D_ROOT], 0
        jne unite
let_measure_go:                         ; only the denominator, and its root stays
        cmp qword [rdx+D_DENOM], 0
        je .end
        push rax
        push rcx
        mov rcx, [rdx+D_DENOM]
        lea r10, [place_value]
        call each_becomes
        mov qword [rdx+D_DENOM], 0
        pop rcx
        pop rax
.end:   ret

; ---------------------------------------------------------------- one place, from outside

; rdx = structure of decimals, rax = position, r8d = line -> rax = value
rt_get_dec:
        cmp qword [rdx+D_ROOT], 0
        jne layers_get
        call rt_get
        mov rcx, [rdx+D_DENOM]
        test rcx, rcx
        jnz place_value
        ret

; rdx = structure -> r9 = places that each_becomes goes over
places_of:
        mov r9, [rdx+D_CAP]
        cmp qword [rdx+D_MODE], LIST
        jne .end
        mov r9, [rdx+D_USED]
.end:   ret

; rax = value for a place of rdx, r8d = line -> rax = what is kept. Keeps rcx, rdx, and r8.
;
; It is a hybrid, always exact, and also an idea of Nicolas Astorga: an integer is kept as an integer; a number that is not
; one, as an integer over the measure of its matrix, like whoever counts in cents by hand; and as a fraction only if there
; is no measure for it. The measure is found with the first number that needs it, and grows with the ones that do not fit.
;
; Growing goes over all the places, so each value written pays for WRITE_PAYS of them, and it only grows if that is paid.
WRITE_PAYS = 16                 ; measured with 1, 4, 8, 16, 64 and no limit, in four ways to fill
kept_value:
        push rcx
        push rdx
        push r8
        add qword [rdx+D_PAID], WRITE_PAYS
        cmp qword [rdx+D_ROOT], 0
        jne .rooted
.ready: mov r8, [rsp]
        mov rcx, [rdx+D_DENOM]
        test al, 1
        jz .whole
        mov r9, [rax-1]
        bt r9, FRACTION
        jnc .whole
        mov r10, rax
        bt r9, ROOTS
        jc .no
        call parts_of
        mov rax, r10
        cmp qword [rdx-1], 1
        jne .no
        mov r9, [rdx+7]                 ; its denominator
        mov rdx, [rsp+8]
        test rcx, rcx
        jnz .linked
        cmp qword [rdx+D_BIGS], 0       ; there are fractions, or integers that are too long
        jne .end
        mov ecx, 1
.linked:
        mov r11, rdx
        mov rax, rcx
        xor edx, edx
        div r9
        mov rax, r10
        test rdx, rdx
        jz .scale
        push r10
        push rcx
        push r11
        mov rax, r9
        call common_multiple
        pop rdx
        pop rcx
        pop r10
        jc .no
        call places_of
        cmp [rdx+D_PAID], r9
        jl .no
        sub [rdx+D_PAID], r9
        push r10
        push rax
        xor edx, edx
        div rcx
        mov rcx, rax
        mov rdx, [rsp+24]
        mov r8, [rsp+16]
        lea r10, [place_scaled]
        call each_becomes
        pop rcx
        mov [rdx+D_DENOM], rcx
        pop rax
        mov r8, [rsp]
        jmp .scale
.whole: test rcx, rcx
        jz .end
.scale: call place_scaled
        jmp .end
.no:    mov rax, r10
        mov rdx, [rsp+8]
        call let_measure_go
.end:   pop r8
        pop rdx
        pop rcx
        ret

.rooted:                                ; what goes with its only root is kept, if there is nothing else
        cmp qword [rdx+D_NEXT], 0
        jne .united
        call count_terms
        cmp rcx, 1
        jb .ready
        ja .united
        mov r10, rax
        xor ecx, ecx
        call term_of
        mov rcx, rdx
        mov rdx, [rsp+8]
        mov r9, [rdx+D_ROOT]
        cmp rcx, r9
        je .ready
        mov r11d, ecx
        and r11d, r9d
        test r11d, 1                    ; two big ones, with the same digits
        jz .other
        mov r11, [rcx-1]
        only_count r11
.digit: mov r8, [rcx+r11*8-1]
        cmp r8, [r9+r11*8-1]
        jne .other
        dec r11
        jns .digit
        jmp .ready
.other: mov rax, r10
.united:
        mov r8, [rsp]
        call let_go
        jmp .ready

; Same arguments as rt_set_int and rt_append_int
rt_set_dec:
        call kept_value
        jmp rt_set_int
rt_append_dec:
        xchg rcx, rdx
        call kept_value
        xchg rcx, rdx
        jmp rt_append_int

; ---------------------------------------------------------------- the whole one

; rdx = structure -> rax = the smallest number that all its denominators divide. Carry set if it does not fit in the
; processor, or there are roots.
shared_denominator:
        cmp qword [rdx+D_ROOT], 0
        stc
        jne .end
        mov rax, [rdx+D_DENOM]
        test rax, rax
        jnz .known
        mov eax, 1
        cmp qword [rdx+D_BIGS], 0
        jne .look
.known: clc
.end:   ret
.look:  push rsi
        push rdi
        push r13
        push r14
        call each_place
        mov r9d, 1
        xor r14d, r14d                  ; the last one looked at
        mov rax, [rdx+D_DEF]
        jmp .value
.next:  mov rax, [rsi]
        add rsi, r13
.value: test al, 1
        jz .skip
        mov rcx, [rax-1]
        bt rcx, FRACTION
        jnc .skip
        bt rcx, ROOTS
        jc .no
        mov rcx, [rax+7]
        only_count rcx
        lea rcx, [rax+rcx*8+15]
        cmp qword [rcx], 1
        jne .no
        mov r10, [rcx+8]
        cmp r10, r14
        je .skip
        mov r14, r10
        mov rax, r9
        mov rcx, r10
        call common_digit
        mov rcx, rax
        mov rax, r10
        xor edx, edx
        div rcx
        mul r9
        jo .no
        mov r9, rax
        shr rax, 61
        jnz .no
.skip:  dec rdi
        jns .next
        mov rax, r9
        clc
        jmp .out
.no:    stc
.out:   pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rcx, rax = denominators -> rax = the smallest number that both divide, carry set if it does not fit
common_multiple:
        cmp rax, rcx
        je .same
        push rax
        push rcx
        call common_digit
        mov rcx, rax
        pop rax
        xor edx, edx
        div rcx
        pop rcx
        mul rcx
        jo .no
        mov rdx, rax
        shr rdx, 61
        jnz .no
.same:  clc
        ret
.no:    stc
        ret

; ---------------------------------------------------------------- operations (matrices.inc), with the frame of rt_math

; eax = its flag, rdx = where the structure is written, rcx = a multiple of its denominators: it keeps its numerators over
; that. One of integers is changed only if it belongs to nobody.
over:
        push rsi
        push rdi
        mov rsi, rdx
        mov rdi, rcx
        mov rdx, [rdx]
        mov r10, [rdx+D_DENOM]
        test r10, r10
        jnz .linked
        cmp rcx, 1
        je .end
        push rax
        call shared_denominator
        cmp rax, 1
        pop rax
        jne .scale
        mov rdx, rsi
        call owned_one
.scale: mov rdx, [rsi]
        mov rcx, rdi
        jmp .change
.linked:
        mov rax, rcx
        xor edx, edx
        div r10
        mov rcx, rax
        mov rdx, [rsi]
        cmp rcx, 1
        je .end
.change:
        lea r10, [place_scaled]
        mov r8, [rbp-M_LINE]
        call each_becomes
        mov [rdx+D_DENOM], rdi
        call places_of                  ; the operation goes over all of them, so it pays
        mov [rdx+D_PAID], r9
.end:   pop rdi
        pop rsi
        ret

; Before the operation in r9d, with M_A and M_B: leaves integers in both, and in M_DENOM the denominator of the result.
; If there are roots, the operation goes by layers, and it is done. If that cannot be either, both are let go.
; -> r9d = the operation, or -1 if the result is already in M_C
calibrate:
        push rsi
        push rdi
        push r13
        mov r13d, r9d
        cmp r9d, OP_DIVIDE              ; only among integers
        je .out
        mov rdx, [rbp-M_A]
        call shared_denominator
        jc .apart
        mov rsi, rax
        mov rdx, [rbp-M_B]
        cmp r13d, OP_SUB
        jbe .same
        cmp r13d, OP_MATRIX
        je .product

        mov rax, rdx                    ; with a number: its numerator and its denominator
        test al, 1
        jz .parts
        bt qword [rax-1], FRACTION
        jnc .parts
        bt qword [rax-1], ROOTS
        jc .apart
.parts: call parts_of
        mov rdi, rax
        push rdx
        call one_digit                  ; a small one written as big goes back to small
        pop rdx
        jc .above
        mov rcx, rax
        shl rcx, 2
        mov r9, rcx
        sar r9, 2
        cmp r9, rax
        cmove rdi, rcx
.above: mov rax, rdx
        call one_digit
        jc .apart
        cmp r13d, OP_REST
        je .rest
        cmp r13d, OP_TIMES
        je .times
        xchg rax, rdi                   ; dividing: they trade places, and the sign stays above
        call one_digit
        jc .apart
        test rax, rax
        jz .apart                       ; it fails there, with its line
        cqo
        xor rax, rdx
        sub rax, rdx
        xor rdi, rdx
        sub rdi, rdx
        mov rcx, SMALL_TOP
        cmp rdi, rcx
        jge .apart
        neg rcx
        cmp rdi, rcx
        jl .apart
        shl rdi, 2
        mov r13d, OP_TIMES
.times: mul rsi
        jo .apart
        mov rcx, SMALL_TOP
        cmp rax, rcx
        jae .apart
        mov [rbp-M_B], rdi              ; the digits of a big one are still where they were
        mov [rbp-M_DENOM], rax
        mov rcx, rsi
        jmp .left
.rest:  mov rcx, rax
        push rax
        mov rax, rsi
        call common_multiple
        pop rcx
        jc .apart
        mov rsi, rax
        test dil, 1
        jnz .apart
        xor edx, edx
        div rcx
        imul rdi, rax
        jo .apart
        mov [rbp-M_B], rdi
        mov [rbp-M_DENOM], rsi
        mov rcx, rsi
        jmp .left
.product:
        call shared_denominator
        jc .apart
        mov rdi, rax
        mul rsi
        jo .apart
        mov rcx, SMALL_TOP
        cmp rax, rcx
        jae .apart
        mov [rbp-M_DENOM], rax
        jmp .both
.same:  call shared_denominator
        jc .apart
        mov rcx, rsi
        call common_multiple
        jc .apart
        mov [rbp-M_DENOM], rax
        mov rsi, rax
        mov rdi, rax
.both:  mov rcx, rdi
        mov eax, FREE_RIGHT
        lea rdx, [rbp-M_B]
        call over
        mov rcx, rsi
.left:  mov eax, FREE_LEFT
        lea rdx, [rbp-M_A]
        call over
        jmp .out
.apart: mov edx, [rbp-M_FLAGS]          ; the one that was asked for
        and edx, 15
        mov r13d, edx
        mov rax, [rbp-M_A]
        mov rcx, [rbp-M_B]
        mov r8, [rbp-M_LINE]
        call layers_math
        mov [rbp-M_C], rax
        test rax, rax
        mov eax, -1
        cmovnz r13d, eax
        jnz .out
        mov r8, [rbp-M_LINE]
        mov rdx, [rbp-M_A]
        call let_go
        cmp r13d, OP_SUB
        jbe .right
        cmp r13d, OP_MATRIX
        jne .out
.right: mov rdx, [rbp-M_B]
        mov r8, [rbp-M_LINE]
        call let_go
.out:   mov r9d, r13d
        pop r13
        pop rdi
        pop rsi
        ret

; The result in M_C is linked to M_DENOM, without what all its numerators have in common with it. So if it goes down to 1,
; it is one of integers again.
link_result:
        push rsi
        push rdi
        push r13
        push r14
        push r15
        mov r14, [rbp-M_DENOM]
        mov r15, [rbp-M_C]
        mov ecx, [rbp-M_FLAGS]
        and ecx, 15
        cmp ecx, OP_SUB                 ; adding, the measure stays: whoever adds again will want it
        jbe .link
        mov rdx, r15
        call each_place
        mov rax, [r15+D_DEF]
        jmp .value
.next:  mov rax, [rsi]
        add rsi, r13
.value: test rax, rax
        jz .skip
        test al, 1
        jz .small
        lea rcx, [r14*4]
        mov r8, [rbp-M_LINE]
        call rt_rem
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
.small: sar rax, 2
        cqo
        xor rax, rdx
        sub rax, rdx
        mov rcx, r14
        call common_digit
        mov r14, rax
        cmp rax, 1
        je .link_whole
.skip:  dec rdi
        jns .next
        mov rcx, r14
        lea r10, [place_shrunk]
        mov r8, [rbp-M_LINE]
        mov rdx, r15
        call each_becomes
        mov rax, [rbp-M_DENOM]
        xor edx, edx
        div r14
        mov r14, rax
        jmp .link
.link_whole:
        mov r14, [rbp-M_DENOM]
.link:  xor eax, eax
        cmp r14, 1
        cmovbe r14, rax
        mov [r15+D_DENOM], r14
        mov rdx, r15
        call places_of
        mov [r15+D_PAID], r9
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; ---------------------------------------------------------------- two totals (totales.inc)

SPLIT_WHOLE = 0                 ; the integers, as a small one
SPLIT_TOP = 8                   ; the numerators, from -SMALL_TOP to SMALL_TOP - 1
SPLIT_MEASURE = 16              ; their denominator
SPLIT_JOINED = 24               ; how many fractions are there

; rax = number, rdx = the places of the total, r8d = line -> rax = what does not fit in them, to be added apart, or 0
rt_split_add:
        test al, 1
        jnz .long
        mov rcx, [rdx+SPLIT_WHOLE]
        add rcx, rax
        jo .full
        mov [rdx+SPLIT_WHOLE], rcx
        xor eax, eax
.end:   ret
.full:  xchg rax, [rdx+SPLIT_WHOLE]
        ret
.long:  mov rcx, 4 or (1 shl FRACTION)  ; one digit above and one below
        cmp [rax-1], rcx
        jne .end
        push rax
        call .fits
        pop rcx
        cmp rax, NOT_NUMBER
        cmove rax, rcx
        ret
.fits:  mov r9, [rax+15]
        mov r10, [rax+31]
        mov rcx, r9
        or rcx, r10
        shr rcx, 61
        jnz .apart
        mov r11, [rax+7]
        sar r11, 63
        xor r9, r11
        sub r9, r11
        mov r11, rdx
        mov rcx, [r11+SPLIT_MEASURE]
        mov eax, 1
        cmp rcx, r10
        je .times
        mov rax, rcx
        mov rdx, rcx
        or rdx, r10
        shr rdx, 32
        jnz .wide
        div r10d
        jmp .tried
.wide:  xor edx, edx
        div r10
.tried: test rdx, rdx
        jnz .other
.times: imul rax, r9
        jo .spill
        add rax, [r11+SPLIT_TOP]        ; if it passes, what is left is too large for the next ones
        mov rcx, rax
        add rcx, rcx
        jo .spill
        add rcx, rcx
        jo .spill
        mov [r11+SPLIT_TOP], rax
        inc qword [r11+SPLIT_JOINED]
        xor eax, eax
        ret
.other: mov rax, r10                    ; the measure grows
        call common_multiple
        jc .spill
        push rax
        xor edx, edx
        div qword [r11+SPLIT_MEASURE]
        imul rax, [r11+SPLIT_TOP]
        jo .too_long
        mov rcx, rax
        add rcx, rcx
        jo .too_long
        add rcx, rcx
        jo .too_long
        mov [r11+SPLIT_TOP], rax
        mov rax, [rsp]
        mov [r11+SPLIT_MEASURE], rax
        xor edx, edx
        div r10
        pop rcx
        jmp .times
.too_long:
        pop rax
; It does not fit with what is there. Taking that out costs reducing it, so it goes only if it saved an addition: if there
; are two or more. Otherwise this one is added apart, that is already reduced.
.spill: mov rdx, r11
        cmp qword [rdx+SPLIT_JOINED], 2
        jb .apart
        push r9
        push r10
        call split_value
        pop qword [r11+SPLIT_MEASURE]
        pop qword [r11+SPLIT_TOP]
        mov qword [r11+SPLIT_JOINED], 1
        ret
.apart: mov eax, NOT_NUMBER
        ret

; rdx = the places of a total, r8d = line -> rax = its numerators over its measure, reduced. Keeps r11.
split_value:
        push r11
        mov rax, [rdx+SPLIT_TOP]
        mov rcx, [rdx+SPLIT_MEASURE]
        cmp qword [rdx+SPLIT_JOINED], 1
        je .one
        shl rax, 2
        call place_value
        pop r11
        ret
.one:   call .made                      ; it came reduced
        pop r11
        ret
.made:  dec_enter
        call small_fraction
        dec_leave

; rdx = the places of a total, r8d = line -> rax = all that is there
rt_split_end:
        push qword [rdx+SPLIT_WHOLE]
        push r8
        call split_value
        pop r8
        pop rcx
        test rcx, rcx
        jz .end
        test rax, rax
        jnz rt_big_add
        mov rax, rcx
.end:   ret
