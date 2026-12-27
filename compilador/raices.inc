; Roots that travel without being worked out: their digits come out only when somebody asks for them. The idea is Nicolas
; Astorga's: work from the root, and give the result when the expression is asked for.
;
; A number with roots is a sum of terms, each one a decimal by the root of an integer: 1/2 + 3 x root of 2. It is kept
; like a fraction (decimales.inc), with the bit ROOTS on besides FRACTION: how many terms, then for each one its
; coefficient and what is under its root, and then the digits of the big ones. Each of those two is a small integer, or
; where its digits are, counted from the start of the number, plus 1. So the whole can be copied and moved as it is.
;
; The terms go from the smallest root to the largest, and 1 is the root of 1. No coefficient is 0, and no root is another
; one by a fraction, so a sum with terms is never 0: two numbers are equal when their difference has none left.
;
; A root is a base with a fraction as its exponent. Under a square one there is just an integer, and any other one is a pair,
; written like a fraction: the integer N and the index n of N^(1/n). There is one way only to write each: no nth power is left
; in N, and n is as small as it can be, so 4^(1/4) is the root of 2. To multiply is to add the exponents (root_product).
;
; Under a root there are no squares left: they go out when it is made. Looking for them in a very large number would take
; too long, so there it stops at ROOT_TRIES divisions. What is below SURE_ROOT is always finished; above it, two roots are
; the same one if the product of both is a square, which needs no search.
ROOT_TRIES = 65536              ; divisions of one digit
SURE_ROOT = 1 shl 50            ; 2^48 as a small integer: a number below has no square left without a divisor up to 2^16

; rax, rcx = numbers: zero flag clear if one of them has roots. Uses rdx.
any_roots:
        test al, 1
        jz .right
        mov rdx, [rax-1]
        shl rdx, 63 - ROOTS
        shr rdx, 63
        jnz .end
.right: test cl, 1
        jz .none
        mov rdx, [rcx-1]
        shl rdx, 63 - ROOTS
        shr rdx, 63
.end:   ret
.none:  cmp eax, eax
        ret

; rax = number -> rcx = how many terms. Keeps rax.
count_terms:
        xor ecx, ecx
        test rax, rax
        setnz cl
        test al, 1
        jz .end
        bt qword [rax-1], ROOTS
        jnc .end
        mov rcx, [rax+7]
.end:   ret

; rax = number, rcx = which term, from 0 -> rax = its coefficient, rdx = what is under its root
term_of:
        mov edx, ONE
        test al, 1
        jz .end
        bt qword [rax-1], ROOTS
        jnc .end
        lea r9, [rax-1]
        shl rcx, 4
        mov rax, [r9+rcx+16]
        mov rdx, [r9+rcx+24]
        test al, 1
        jz .under
        add rax, r9
.under: test dl, 1
        jz .end
        add rdx, r9
.end:   ret

; From here on, what is called uses the frame of dec_enter of its caller

new_list:                               ; rcx = terms at most -> r15 = list without any: how many, and two values for each
        lea rcx, [rcx*2+1]
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov r15, rax
        mov qword [r15], 0
        ret

; r15 = list, rax = coefficient, rcx = what is under its root: adds it to the term with that root, or puts it in its place
add_term:
        push rsi
        push rdi
        push r13
        push r14
        mov r13, rax
        mov r14, rcx
.again: test r13, r13
        jz .end
        mov rdi, r15
        mov rsi, [r15]
.next:  dec rsi
        js .place
        add rdi, 16                     ; rdi = the coefficient less 8
        mov rax, [rdi]
        cmp rax, r14
        je .same
        call sure_root
        jnc .unsure
        mov rax, r14
        call sure_root
        jc .next
.unsure:
        mov rax, [rdi]
        mov rcx, r14
        call root_ratio
        test rax, rax
        jz .next
        cmp rax, ONE
        je .same
        push rax
        mov rax, [rdi]
        mov rcx, r14
        call key_compare
        pop rax
        jg .largest
        int_operation rt_dec_div, r13, rax
        mov r13, rax
.same:  int_operation rt_big_add, [rdi-8], r13
        mov [rdi-8], rax
        test rax, rax
        jnz .end
        call .remove
        jmp .end
.largest:                               ; the smallest of the two stays
        int_operation rt_big_mul, rax, [rdi-8]
        int_operation rt_big_add, rax, r13
        mov r13, rax
        call .remove
        jmp .again
.place: mov rsi, [r15]                  ; from the last one down, until one that is smaller
        inc qword [r15]
        shl rsi, 4
        lea rsi, [r15+rsi]              ; its root, or the count itself
.down:  cmp rsi, r15
        je .put
        mov rax, [rsi]
        mov rcx, r14
        call key_compare
        jl .put
        mov rax, [rsi]
        mov [rsi+16], rax
        mov rax, [rsi-8]
        mov [rsi+8], rax
        sub rsi, 16
        jmp .down
.put:   mov [rsi+8], r13
        mov [rsi+16], r14
.end:   pop r14
        pop r13
        pop rdi
        pop rsi
        ret
.remove:                                ; rdi = its root, rsi = how many there are after it
        dec qword [r15]
        mov rcx, rsi
        add rcx, rcx
        lea rsi, [rdi+8]
        sub rdi, 8
        rep movsq
        ret

sure_root:                              ; rax = what is under a root: carry set if it is known to have no square
        test al, 1
        jnz .end
        mov rdx, SURE_ROOT
        cmp rax, rdx
.end:   ret

; r15 = list -> rax = the number
list_number:
        xor eax, eax
        mov rcx, [r15]
        test rcx, rcx
        jz .end
        cmp rcx, 1
        jne .pack
        cmp qword [r15+16], ONE
        jne .pack
        mov rax, [r15+8]
.end:   ret
.pack:  push rsi
        push rdi
        push r13
        push r14
        lea r13, [rcx+rcx]
        lea rcx, [r13+1]
        xor r9d, r9d
.size:  mov rax, [r15+r9*8+8]
        test al, 1
        jz .sized
        mov rdx, [rax-1]
        only_count rdx
        lea rcx, [rcx+rdx+1]
.sized: inc r9
        cmp r9, r13
        jb .size
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov r14, rax
        bts rcx, FRACTION
        bts rcx, ROOTS
        mov [r14], rcx
        mov rax, [r15]
        mov [r14+8], rax
        lea rdi, [r14+r13*8+16]
        xor r9d, r9d
.put:   mov rax, [r15+r9*8+8]
        test al, 1
        jz .written
        lea rsi, [rax-1]
        mov rcx, [rsi]
        only_count rcx
        inc rcx
        mov rax, rdi
        sub rax, r14
        inc rax
        rep movsq
.written:
        mov [r14+r9*8+16], rax
        inc r9
        cmp r9, r13
        jb .put
        lea rax, [r14+1]
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax, rcx = numbers, r8d = line -> rax
roots_sub:
        dec_enter
        mov qword [rbp-Q_G], 1
        jmp roots_add.both
roots_add:
        dec_enter
        mov qword [rbp-Q_G], 0
.both:  mov [rbp-Q_A], rax
        mov [rbp-Q_B], rcx
        call count_terms
        mov r13, rcx
        mov rax, [rbp-Q_B]
        call count_terms
        mov r14, rcx
        add rcx, r13
        call new_list
        xor esi, esi
.left:  cmp rsi, r13
        jae .others
        mov rax, [rbp-Q_A]
        mov rcx, rsi
        call term_of
        mov rcx, rdx
        call add_term
        inc rsi
        jmp .left
.others:
        xor esi, esi
.right: cmp rsi, r14
        jae roots_end
        mov rax, [rbp-Q_B]
        mov rcx, rsi
        call term_of
        mov rdi, rdx
        cmp qword [rbp-Q_G], 0
        je .add
        int_operation rt_big_sub, 0, rax
.add:   mov rcx, rdi
        call add_term
        inc rsi
        jmp .right
roots_end:
        call list_number
        call lower_number
.zero:  dec_leave

; Each term by each one. A number by itself is mirrored: the terms on one side of the diagonal are counted twice.
roots_mul:
        dec_enter
        mov [rbp-Q_A], rax
        mov [rbp-Q_B], rcx
        call count_terms
        mov [rbp-Q_C], rcx
        mov rax, [rbp-Q_B]
        call count_terms
        mov [rbp-Q_D], rcx
        imul rcx, [rbp-Q_C]
        call new_list
        xor r13d, r13d
.row:   cmp r13, [rbp-Q_C]
        jae roots_end
        xor r14d, r14d
        mov rax, [rbp-Q_A]
        cmp rax, [rbp-Q_B]
        cmove r14, r13
.next:  cmp r14, [rbp-Q_D]
        jae .row_end
        mov rax, [rbp-Q_B]
        mov rcx, r14
        call term_of
        mov rdi, rax
        push rdx
        mov rax, [rbp-Q_A]
        mov rcx, r13
        call term_of
        mov rsi, rax
        mov rax, rdx
        pop rcx
        call root_product
        push rax
        push rdx
        int_operation rt_big_mul, rsi, rdi
        pop rcx
        cmp rcx, ONE
        je .scaled
        int_operation rt_big_mul, rax, rcx
.scaled:
        cmp r13, r14
        je .add
        mov rcx, [rbp-Q_A]
        cmp rcx, [rbp-Q_B]
        jne .add
        int_operation rt_big_add, rax, rax
.add:   pop rcx
        call add_term
        inc r14
        jmp .next
.row_end:
        inc r13
        jmp .row

; rax, rcx = what is under two roots -> rax = what is under the root of their product, rdx = what goes out of it
root_product:
        mov edx, ONE
        cmp rcx, ONE
        je .end
        cmp rax, ONE
        jne .both
        mov rax, rcx
.end:   ret
.both:  call any_fraction
        jnz .exponents
        push rsi
        push rdi
        push r13
        mov rsi, rax
        mov rdi, rcx
        int_operation common, rsi, rdi
        mov r13, rax                    ; what both have, twice, is a square
        mov rcx, rax
        mov rax, rsi
        call by_common
        push rax
        mov rax, rdi
        mov rcx, r13
        call by_common
        pop rcx
        int_operation rt_big_mul, rax, rcx
        mov rcx, rax
        mov rax, rsi
        call sure_root
        jnc .search
        mov rax, rdi
        call sure_root
        jnc .search
        mov rax, rcx
        mov rdx, r13
        jmp .out
.search:
        mov rax, rcx
        call pull_squares
        mov rsi, rax
        int_operation rt_big_mul, rdx, r13
        mov rdx, rax
        mov rax, rsi
.out:   pop r13
        pop rdi
        pop rsi
        ret
.exponents:                             ; N^(1/n) x M^(1/m), over the common multiple of n and m
        push rsi
        push rdi
        push r13
        push r14
        push r15
        push rcx
        call key_parts
        mov rsi, rax
        mov r13, rdx
        pop rax
        call key_parts
        mov rdi, rax
        mov r14, rdx
        mov rax, r13
        mov rcx, r14
        call common_digit
        mov rcx, rax
        mov rax, r14
        xor edx, edx
        div rcx
        mov r14, rax
        mov rax, r13
        div rcx                         ; its rest was 0
        mov r15, rax
        mov rax, r13
        mul r14
        mov r13, rax
        shr rax, INDEX_BITS
        or rax, rdx
        jnz no_memory
        mov rax, rsi
        mov rcx, r14
        call int_power
        mov rsi, rax
        mov rax, rdi
        mov rcx, r15
        call int_power
        int_operation rt_big_mul, rax, rsi
        mov rcx, r13
        call make_key
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

no_memory:
        mov r8, [rbp-Q_LINE]
        fail m_memory

INDEX_BITS = 59                 ; an index is always a small integer
POWER_BITS = 37                 ; a power with 2^37 bits takes 16 GB: more than there are

; rax = what is under a root -> rax = the integer, rdx = its index, as the processor has it
key_parts:
        mov edx, 2
        test al, 1
        jz .end
        bt qword [rax-1], FRACTION
        jnc .end
        call parts_of
        push rdx
        int_operation rt_big_add, rax, 0
        xchg rax, [rsp]
        call one_digit
        mov rdx, rax
        pop rax
.end:   ret

; rax, rcx = what is under two roots -> flags as their order in a number: first by the index, then by the integer
key_compare:
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz .long
        cmp rax, rcx                    ; two square ones
        ret
.long:  push rax
        mov rax, rcx
        call key_parts
        xchg rax, [rsp]
        push rdx
        call key_parts
        pop rcx
        cmp rdx, rcx
        lea rsp, [rsp+8]
        jne .end
        mov rcx, [rsp-8]
        mov r8, [rbp-Q_LINE]
        jmp rt_compare
.end:   ret

; rax, rcx = what is under two roots -> rax = the first root over the second one if that is a fraction, or 0
root_ratio:
        push rsi
        push rdi
        push r13
        mov rsi, rcx
        call key_parts
        mov rdi, rax
        mov r13, rdx
        mov rax, rsi
        call key_parts
        mov rsi, rax
        cmp rdx, r13
        jne .none
        int_operation rt_compare, rdi, rsi
        mov eax, ONE
        je .end
        mov rax, rdi
        call sure_root
        jnc .search
        mov rax, rsi
        call sure_root
        jc .none
.search:
        mov rax, rsi
        lea rcx, [r13-1]
        call int_power
        int_operation rt_big_mul, rax, rdi
        mov rcx, r13
        call exact_root
        test rax, rax
        jz .none
        int_operation rt_dec_div, rax, rsi
        jmp .end
.none:  xor eax, eax
.end:   pop r13
        pop rdi
        pop rsi
        ret

; rax = positive integer, rcx = index -> rax = what is under its root, as short as it can be, rdx = what goes out
make_key:
        cmp rcx, 2
        je pull_squares
        ja .root
        mov rdx, rax
        mov eax, ONE
        ret
.root:  push rsi
        push rdi
        push r13
        push r14
        mov rsi, rcx
        call pull_powers
        mov rdi, rax
        push rdx
        mov r13d, 2                     ; a square under a 4th root is a square root of its root, and so with any divisor
.next:  cmp rdi, ONE
        je .plain
        mov rax, rdi
        call bit_length
        cmp r13, rcx
        jae .lowest
        mov rax, rsi
        xor edx, edx
        div r13
        test rdx, rdx
        jnz .other
        mov r14, rax
        mov rax, rdi
        mov rcx, r13
        call exact_root
        test rax, rax
        jz .other
        mov rdi, rax
        mov rsi, r14
        jmp .next
.other: inc r13
        jmp .next
.lowest:
        cmp rsi, 2
        je .plain
        mov rax, rdi
        mov rcx, rsi
        call new_pair
        jmp .out
.plain: mov rax, rdi
.out:   pop rdx
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

new_pair:                               ; rax = integer, rcx = index -> rax = both, like a fraction
        push rsi
        push rdi
        push rcx
        sub rsp, 8
        mov rdx, rsp
        call big_view
        mov rsi, rdx
        push rcx
        add rcx, 3
        mov r8, [rbp-Q_LINE]
        call arena_take
        bts rcx, FRACTION
        mov [rax], rcx
        pop rcx
        mov [rax+8], rcx
        lea rdi, [rax+16]
        rep movsq
        mov qword [rdi], 1
        add rsp, 8
        pop rcx
        mov [rdi+8], rcx
        inc rax
        pop rdi
        pop rsi
        ret

bit_length:                             ; rax = positive integer -> rcx = its bits; rax does not stay
        push rax
        mov rdx, rsp
        call big_view
        bsr rax, [rdx+rcx*8-8]
        dec rcx
        shl rcx, 6
        lea rcx, [rcx+rax+1]
        pop rax
        ret

; rax = positive integer, rcx = exponent, not negative -> rax = the power
int_power:
        cmp rcx, 1
        je .same
        jb .one
        cmp rax, ONE
        je .same
        push rsi
        push rdi
        push r13
        push r14
        mov rsi, rax
        mov r13, rcx
        call bit_length
        mov rax, rcx
        mul r13
        shr rax, POWER_BITS
        or rax, rdx
        jnz no_memory
        bsr r14, r13
        mov rdi, rsi
.next:  dec r14
        js .end
        int_operation rt_big_mul, rdi, rdi
        mov rdi, rax
        bt r13, r14
        jnc .next
        int_operation rt_big_mul, rdi, rsi
        mov rdi, rax
        jmp .next
.end:   mov rax, rdi
        pop r14
        pop r13
        pop rdi
        pop rsi
.same:  ret
.one:   mov eax, ONE
        ret

; rax = positive integer, rcx = index -> rax = its root if it is exact, or 0
exact_root:
        cmp rcx, 2
        je square_root
        push rsi
        push rdi
        push r13
        mov rsi, rax
        mov r13, rcx
        call power_root
        mov rdi, rax
        mov rcx, r13
        call int_power
        int_operation rt_compare, rax, rsi
        mov eax, 0
        cmove rax, rdi
        pop r13
        pop rdi
        pop rsi
        ret

; rax = positive integer, rcx = index, 2 at least -> rax = its root, without what is after the point. The upper half of the
; root comes from the upper bits, and then each step has twice as many right, always from above.
power_root:
        cmp rcx, 2
        je whole_root
        push rsi
        push rdi
        push r13
        push r14
        push r15
        mov rsi, rax
        mov r13, rcx
        call bit_length
        lea rax, [rcx-1]
        xor edx, edx
        div r13
        lea r14, [rax+1]                ; bits of the root
        mov edi, ONE
        cmp r14, 1
        je .end
        bsr rcx, r13
        inc ecx
        mov r15, r14
        sub r15, rcx
        sar r15, 1
        sub r15, 2                      ; the bits left for the step: with these, the ones above are enough for it
        jg .halves
        xor edi, edi                    ; a short one, bit by bit
.bit:   dec r14
        js .end
        mov r15d, ONE
        mov ecx, r14d
        shl r15, cl
        or r15, rdi
        mov rax, r15
        mov rcx, r13
        call int_power
        int_operation rt_compare, rax, rsi
        jg .bit
        mov rdi, r15
        jmp .bit
.halves:
        mov rcx, r15
        imul rcx, r13
        neg rcx
        mov rax, rsi
        call shift_bits
        mov rcx, r13
        call power_root
        int_operation rt_big_add, rax, ONE
        mov rcx, r15
        call shift_bits
        mov rdi, rax
.step:  mov rax, rdi
        lea rcx, [r13-1]
        call int_power
        int_operation rt_div, rsi, rax
        push rax
        lea rcx, [r13*4-4]
        int_operation rt_big_mul, rdi, rcx
        pop rcx
        int_operation rt_big_add, rax, rcx
        lea rcx, [r13*4]
        int_operation rt_div, rax, rcx
        mov r14, rax
        int_operation rt_compare, r14, rdi
        jge .end
        mov rdi, r14
        jmp .step
.end:   mov rax, rdi
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; The same as pull_squares, for the powers of any index: rax = positive integer, rcx = index, 3 at least -> rax = what stays
; under its root, rdx = what goes out. A divisor whose power is larger than what is left cannot go out.
pull_powers:
        push rsi
        push rdi
        push r13
        push r14
        push r15
        sub rsp, 16                     ; the last divisor to try, and how many times one is there
        mov rsi, rax
        mov r15, rcx
        mov edi, ONE
        mov r13d, ONE
        mov r14d, 2
.changed:
        mov rax, rsi
        mov rcx, r15
        call power_root
        mov [rsp], rax
        mov rcx, r15
        call int_power
        int_operation rt_compare, rax, rsi
        jne .look
        int_operation rt_big_mul, rdi, [rsp]
        mov rdx, rax
        mov rax, r13
        jmp .end
.look:  mov rax, rsi
        call bit_length
        shr rcx, 6
        inc rcx
        mov eax, ROOT_TRIES
        xor edx, edx
        div rcx
        mov rcx, [rsp]
        test cl, 1
        jnz .limit
        shr rcx, 2
        cmp rcx, rax
        cmovb rax, rcx
.limit: mov [rsp], rax
.try:   cmp r14, [rsp]
        ja .stays
        lea rcx, [r14*4]
        int_operation rt_rem, rsi, rcx
        test rax, rax
        jz .found
        inc r14                         ; 2, 3, 5, 7, 9...
        or r14, 1
        jmp .try
.found: mov qword [rsp+8], 0
.more:  lea rcx, [r14*4]
        int_operation rt_div, rsi, rcx
        mov rsi, rax
        inc qword [rsp+8]
        lea rcx, [r14*4]
        int_operation rt_rem, rsi, rcx
        test rax, rax
        jz .more
        mov rax, [rsp+8]
        xor edx, edx
        div r15
        mov [rsp+8], rdx
        mov rcx, rax
        test rcx, rcx
        jz .rest
        lea rax, [r14*4]
        call int_power
        int_operation rt_big_mul, rdi, rax
        mov rdi, rax
.rest:  mov rcx, [rsp+8]
        test rcx, rcx
        jz .changed
        lea rax, [r14*4]
        call int_power
        int_operation rt_big_mul, r13, rax
        mov r13, rax
        jmp .changed
.stays: int_operation rt_big_mul, r13, rsi
        mov rdx, rdi
.end:   add rsp, 16
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = positive integer -> rax = what stays under its root, rdx = what goes out. Each divisor is tried from 2 on, and as
; soon as something goes out what is left may be a square: 3 x p x p ends there, however large p is.
pull_squares:
        push rsi
        push rdi
        push r13
        push r14
        push r15
        sub rsp, 8
        mov rsi, rax                    ; what is left to look at
        mov edi, ONE                    ; what goes out
        mov r13d, ONE                   ; what stays
        mov r14d, 2                     ; divisor
.changed:
        mov rax, rsi
        call square_root
        test rax, rax
        jz .look
        int_operation rt_big_mul, rdi, rax
        mov rdx, rax
        mov rax, r13
        jmp .end
.look:  mov rax, rsi
        mov rdx, rsp
        call big_view
        mov r10, rdx
        mov r11, rcx
        mov eax, ROOT_TRIES
        xor edx, edx
        div rcx
        mov r15, rax
        mov eax, r14d
        xor edx, edx
        mov ecx, 6
        div ecx
        mov r9d, 2                      ; from 6k - 1 to the next one, and 4 from 6k + 1
        cmp edx, 1
        jne .try
        mov r9d, 4
.try:   cmp r14, r15
        ja .stays
        cmp r11, 1
        jne .long
        mov rcx, [r10]                  ; without divisors up to its cube root it has two at most, and it is not a square
        mov rax, r14
        imul rax, rax
        imul rax, r14
        cmp rax, rcx
        ja .stays
        mov rax, rcx
        xor edx, edx
        shr rcx, 32
        jnz .wide
        div r14d
        jmp .tried
.wide:  div r14
.tried: test rdx, rdx
        jz .found
.other: cmp r14, 5
        jae .third
        inc r14                         ; 2, 3, 5, and then 2 and 4 more in turns: the ones that 2 and 3 do not divide
        or r14, 1
        jmp .try
.third: add r14, r9
        xor r9d, 6
        jmp .try
.long:  xor edx, edx
        mov rcx, r11
.digit: mov rax, [r10+rcx*8-8]
        div r14
        dec rcx
        jnz .digit
        jmp .tried
.found: lea rcx, [r14*4]
        int_operation rt_div, rsi, rcx
        mov rsi, rax
        lea rcx, [r14*4]
        int_operation rt_rem, rsi, rcx
        lea rcx, [r14*4]
        test rax, rax
        jnz .once
        int_operation rt_div, rsi, rcx
        mov rsi, rax
        lea rcx, [r14*4]
        int_operation rt_big_mul, rdi, rcx
        mov rdi, rax
        jmp .changed
.once:  int_operation rt_big_mul, r13, rcx
        mov r13, rax
        jmp .changed
.stays: mov rax, rsi
        cmp r13, ONE
        jne .both
        test al, 1
        jz .out
.both:  int_operation rt_big_mul, r13, rsi
.out:   mov rdx, rdi
.end:   add rsp, 8
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = positive integer -> rax = its root if it is a square, or 0
square_root:
        mov rcx, rax
        sar rcx, 2
        test al, 1
        jz .low
        mov rcx, [rax+7]
.low:   mov rdx, 0202021202030213h      ; how a square can end in base 64: 12 of them
        bt rdx, rcx
        jnc .no
        push rsi
        push rdi
        mov rsi, rax
        call whole_root
        mov rdi, rax
        int_operation rt_big_mul, rdi, rdi
        int_operation rt_compare, rax, rsi
        mov rax, rdi
        pop rdi
        pop rsi
        je .end
.no:    xor eax, eax
.end:   ret

; rax = integer, not negative -> rax = its root, without what is after the point. It starts from the root of its first bits,
; which the processor knows. In each step twice as many are right, so the last one, a single division, costs about as much
; as all the others.
whole_root:
        test al, 1
        jnz .big
        sar rax, 2
.digit: cvtsi2sd xmm0, rax              ; it may be one too many or too few
        sqrtsd xmm0, xmm0
        cvttsd2si rcx, xmm0
        mov rdx, rcx
        imul rdx, rdx
        cmp rdx, rax
        jbe .low
        dec rcx
.low:   lea rdx, [rcx+1]
        imul rdx, rdx
        cmp rdx, rax
        ja .small
        inc rcx
.small: lea rax, [rcx*4]
        ret
.big:   mov rcx, [rax-1]
        cmp rcx, 1
        jne .long
        mov rdx, SMALL_TOP
        cmp [rax+7], rdx                ; a small one written as big
        jae .long
        mov rax, [rax+7]
        jmp .digit
.long:  push rsi
        push rdi
        push r13
        push r14
        push r15
        mov rsi, rax
        bsr r13, [rax+rcx*8-1]
        dec rcx
        shl rcx, 6
        add r13, rcx
        shr r13, 1                      ; bits of the root, less 1
        bsr rcx, r13                    ; r13 is 30 at least
        sub ecx, 4
        mov r14, rcx                    ; steps, and r15 = bits right so far, less 1: up to 29, so twice as many are small
        mov r15, r13
        shr r15, cl
        cmp r15, 30
        jb .first
        shr r15, 1
        inc r14
.first: lea rcx, [r13+r13]
        sub rcx, r15
        sub rcx, r15
        neg rcx
        mov rax, rsi
        call shift_bits
        call whole_root
        mov rdi, rax
.next:  dec r14
        js .last
        mov rdx, r15
        mov rcx, r14
        mov r15, r13
        shr r15, cl
        lea rcx, [r15-1]
        sub rcx, rdx
        push rcx
        lea rcx, [r13*2+1]              ; the bits of the number for that many of the root
        sub rcx, rdx
        sub rcx, r15
        neg rcx
        mov rax, rsi
        call shift_bits
        int_operation rt_div, rax, rdi
        pop rcx
        push rax
        mov rax, rdi
        call shift_bits
        pop rcx
        int_operation rt_big_add, rax, rcx
        mov rdi, rax
        jmp .next
.last:  int_operation rt_big_mul, rdi, rdi
        int_operation rt_compare, rax, rsi
        jle .end
        int_operation rt_big_sub, rdi, ONE
        mov rdi, rax
.end:   mov rax, rdi
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = integer, not negative, rcx = bits that it moves, to the left, or to the right if less than 0 -> rax
shift_bits:
        push rsi
        push rdi
        push r13
        push r14
        push r15
        sub rsp, 8
        mov r13, rcx
        mov rdx, rsp
        call big_view
        mov rsi, rdx
        mov r14, rcx
        mov r8, [rbp-Q_LINE]
        mov r15, r13
        test r13, r13
        js .right
        shr r15, 6                      ; whole digits
        lea rcx, [r14+r15+1]
        call arena_take
        push rax
        push rcx
        lea rdi, [rax+8]
        mov rcx, r15
        xor eax, eax
        rep stosq
        mov ecx, r13d
        xor r9d, r9d
        xor r10d, r10d
.left:  xor eax, eax
        cmp r10, r14
        jae .top
        mov rax, [rsi+r10*8]
.top:   mov rdx, rax
        shld rdx, r9, cl
        mov [rdi+r10*8], rdx
        mov r9, rax
        inc r10
        cmp r10, r14
        jbe .left
        jmp .done
.right: neg r15
        neg r13
        shr r15, 6
        xor eax, eax
        mov rcx, r14
        sub rcx, r15
        jbe .end
        call arena_take
        push rax
        push rcx
        lea rdi, [rax+8]
        lea rsi, [rsi+r15*8]
        mov r14, rcx
        mov ecx, r13d
        xor r10d, r10d
.digit: xor edx, edx
        lea r9, [r10+1]
        cmp r9, r14
        jae .high
        mov rdx, [rsi+r9*8]
.high:  mov rax, [rsi+r10*8]
        shrd rax, rdx, cl
        mov [rdi+r10*8], rax
        mov r10, r9
        cmp r10, r14
        jb .digit
.done:  pop rcx
        pop rdi
        xor eax, eax
        call big_finish
.end:   add rsp, 8
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = number without roots -> eax = 1, 0 or -1
sign_of:
        test al, 1
        jnz .big
        mov rcx, rax
        sar rcx, 63
        neg rax
        shr rax, 63
        or rax, rcx
        ret
.big:   mov rdx, [rax-1]
        bt rdx, FRACTION
        jnc .known
        mov rdx, [rax+7]                ; the one of its numerator
.known: sar rdx, 63
        lea eax, [rdx*2+1]
        ret

; rax = number, r8d = line -> rax = its square root
rt_root:
        mov ecx, 2*ONE
        test al, 1
        jnz rt_root_of
        cmp rax, 0
        jle rt_root_of
        dec_enter                       ; a small integer
        call pull_squares
        mov rsi, rax
        mov r14, rdx
        jmp rt_root_of.signed

; rax = number, rcx = index, r8d = line -> rax = its root. The index p/q is the exponent q/p. Of a/b, the root is the one of
; a x b^(p - 1), over b; and if it is already c x N^(1/n), it is the one of c^n x N with the index n times p.
rt_root_of:
        dec_enter
        mov [rbp-Q_A], rax
        mov rax, rcx
        xor ecx, ecx
        call any_roots
        jnz .index
        mov [rbp-Q_B], rax
        call sign_of
        test eax, eax
        jle .index
        mov rax, [rbp-Q_B]
        call parts_of
        push rdx
        call one_digit
        jc no_memory
        mov r13, rax                    ; p
        pop rax
        call one_digit
        jc no_memory
        mov r14, rax                    ; q
        mov rax, [rbp-Q_A]
        test rax, rax
        jz roots_end.zero
        mov esi, 1                      ; n
        mov edi, ONE                    ; N
        xor ecx, ecx
        call any_roots
        jz .fraction
        call count_terms
        cmp rcx, 1
        jne .nested
        xor ecx, ecx
        call term_of
        push rax
        mov rax, rdx
        call key_parts
        mov rdi, rax
        mov rsi, rdx
        pop rax
.fraction:
        mov r15, rax
        mov qword [rbp-Q_G], 0
        call sign_of
        test eax, eax
        jns .positive
        test r13d, 1
        jz .negative
        mov [rbp-Q_G], r14              ; an odd power of it is negative
        int_operation rt_big_sub, 0, r15
        mov r15, rax
.positive:
        mov rax, rsi
        mul r13
        mov r13, rax                    ; the index
        shr rax, INDEX_BITS
        or rax, rdx
        jnz no_memory
        mov rax, rsi
        mul r14
        mov rsi, rax                    ; the power of a and of b
        shr rax, INDEX_BITS
        or rax, rdx
        jnz no_memory
        mov rax, r15
        call parts_of
        push rax
        int_operation rt_big_add, rdx, 0
        mov rcx, rsi
        call int_power
        mov r15, rax                    ; below
        pop rax
        int_operation rt_big_add, rax, 0
        mov rcx, rsi
        call int_power
        push rax
        mov rax, rdi
        mov rcx, r14
        call int_power
        pop rcx
        int_operation rt_big_mul, rax, rcx
        mov r14, rax                    ; and above
        cmp r15, ONE
        je .above
        cmp r13, 2
        je .squares
        mov rax, r15
        lea rcx, [r13-1]
        call int_power
        int_operation rt_big_mul, rax, r14
        mov r14, rax
.above: mov rax, r14
        mov rcx, r13
        call make_key
        mov rsi, rax
        mov r14, rdx
        jmp .below
.squares:                               ; each one by itself, which are shorter: they have no common factor
        mov rax, r15
        call pull_squares
        mov rsi, rax
        int_operation rt_big_mul, rdx, rsi
        mov r15, rax
        mov rax, r14
        call pull_squares
        mov r14, rdx
        int_operation rt_big_mul, rax, rsi
        mov rsi, rax
.below: cmp r15, ONE
        je .put
        int_operation rt_dec_div, r14, r15
        mov r14, rax
.put:   test byte [rbp-Q_G], 1
        jz .signed
        int_operation rt_big_sub, 0, r14
        mov r14, rax
.signed:
        mov ecx, 1
        call new_list
        mov rax, r14
        mov rcx, rsi
        call add_term
        jmp roots_end
.negative:
        mov r8, [rbp-Q_LINE]
        fail m_negative
.nested:
        mov r8, [rbp-Q_LINE]
        fail m_nested
.index: mov r8, [rbp-Q_LINE]
        fail m_index

; To divide, the roots below go away one by one: with b = u + v, where v has the terms with the root of p, b x (u - v) has
; none of them left. p is a divisor of what is under the roots that shares nothing with what it leaves in any of them; v
; has the ones where it is an odd number of times. That is for square roots; any other ones go by inverse_of.
roots_div:
        dec_enter
        mov [rbp-Q_A], rax
        mov [rbp-Q_B], rcx
.next:  mov rax, [rbp-Q_B]
        call count_terms
        mov [rbp-Q_D], rcx
        dec rcx
        call term_of
        cmp rdx, ONE
        je .last
        mov r13, rdx                    ; the last term has the largest index
        test dl, 1
        jz .refine
        bt qword [rdx-1], FRACTION
        jc .others
                                        ; p: the largest one, or what it has in common with others
.refine:
        xor r14d, r14d
.look:  cmp r14, [rbp-Q_D]
        jae .chosen
        call .split
        int_operation common, rax, r13
        inc r14
        cmp rax, ONE
        je .look
        mov r13, rax
        jmp .refine
.chosen:
        mov rcx, [rbp-Q_D]
        call new_list
        xor r14d, r14d
.term:  cmp r14, [rbp-Q_D]
        jae .built
        call .split
        mov rsi, rdx
        mov rax, [rbp-Q_B]
        mov rcx, r14
        call term_of
        mov rdi, rdx
        test esi, 1
        jz .add
        int_operation rt_big_sub, 0, rax
.add:   mov rcx, rdi
        call add_term
        inc r14
        jmp .term
.built: call list_number
        mov rdi, rax
        int_operation rt_big_mul, [rbp-Q_A], rdi
        mov [rbp-Q_A], rax
        int_operation rt_big_mul, [rbp-Q_B], rdi
        mov [rbp-Q_B], rax
        jmp .next
.others:
        call inverse_of
        int_operation rt_big_mul, [rbp-Q_A], rax
        call lower_number
        dec_leave
.last:  int_operation rt_dec_div, ONE, [rbp-Q_B]
        int_operation rt_big_mul, [rbp-Q_A], rax
        call lower_number
        dec_leave
.split:                                 ; r14 = which term -> rax = what is under its root without p, rdx = times p was there
        mov rax, [rbp-Q_B]
        mov rcx, r14
        call term_of
        mov rsi, rdx
        xor edi, edi
.divide:
        int_operation rt_rem, rsi, r13
        test rax, rax
        jnz .rest
        int_operation rt_div, rsi, r13
        mov rsi, rax
        inc rdi
        jmp .divide
.rest:  mov rax, rsi
        mov rdx, rdi
        ret

; Q_B = x, a number with roots -> rax = 1/x. It keeps pairs v = x times y, where each v gives away one root of its own: the
; next one starts as x times the last v and takes from it the ones already given. There are only so many different roots, so
; in the end some v has none left, and then 1/x is y/v.
inverse_of:
        mov rax, [rbp-Q_B]
        call count_terms
        cmp rcx, 1
        je .one
        lea r9, [rbp-Q_C]
        mov qword [r9], 0               ; the first pair
        mov [rbp-Q_D], r9               ; where the next one goes
        mov rsi, [rbp-Q_B]              ; v
        mov edi, ONE                    ; y
.next:  mov r13, [rbp-Q_C]
.pair:  test r13, r13
        jz .reduced
        xor r14d, r14d                  ; how much v has of the root of this pair
.term:  mov rax, rsi
        call count_terms
        cmp r14, rcx
        jae .clean
        mov rcx, r14
        call term_of
        mov r15, rax
        mov rax, rdx
        mov rcx, [r13+24]
        call root_ratio
        inc r14
        test rax, rax
        jz .term
        int_operation rt_big_mul, rax, r15
        mov r15, rax
        int_operation rt_big_mul, r15, [r13+8]
        int_operation rt_big_sub, rsi, rax
        mov rsi, rax
        int_operation rt_big_mul, r15, [r13+16]
        int_operation rt_big_sub, rdi, rax
        mov rdi, rax
.clean: mov r13, [r13]
        jmp .pair
.reduced:
        mov rax, rsi
        xor ecx, ecx
        call any_roots
        jz .found
        call count_terms
        dec rcx
        call term_of
        push rdx
        int_operation rt_dec_div, ONE, rax
        mov r15, rax
        int_operation rt_big_mul, rsi, r15
        mov rsi, rax
        int_operation rt_big_mul, rdi, r15
        mov rdi, rax
        mov ecx, 3
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov qword [rax], 0
        mov [rax+8], rsi
        mov [rax+16], rdi
        pop qword [rax+24]
        mov r9, [rbp-Q_D]
        mov [r9], rax
        mov [rbp-Q_D], rax
        mov rdi, rsi
        int_operation rt_big_mul, rsi, [rbp-Q_B]
        mov rsi, rax
        jmp .next
.found: int_operation rt_dec_div, rdi, rsi
        ret
.one:   xor ecx, ecx                    ; 1 / (c x N^(1/n)) is N^((n - 1)/n) / (c x N)
        call term_of
        push rax
        mov rax, rdx
        call key_parts
        mov rsi, rax
        mov rdi, rdx
        lea rcx, [rdi-1]
        call int_power
        mov rcx, rdi
        call make_key
        mov rdi, rax
        mov r14, rdx
        pop rax
        int_operation rt_big_mul, rax, rsi
        int_operation rt_dec_div, r14, rax
        mov r14, rax
        mov ecx, 1
        call new_list
        mov rax, r14
        mov rcx, rdi
        call add_term
        jmp list_number

roots_rem:
        dec_enter
        mov [rbp-Q_A], rax
        mov [rbp-Q_B], rcx
        call rt_times
        int_operation rt_big_mul, rax, [rbp-Q_B]
        int_operation rt_big_sub, [rbp-Q_A], rax
        call lower_number
        dec_leave

; rax = number, rcx = how many digits after the point, r8d = line -> rax = it with those, cut towards zero
rt_digits:
        test cl, 1
        jz .small
        bt qword [rcx-1], SIGN_BIT
        jc .negative
        fail m_memory
.small: sar rcx, 2
        js .negative
        test al, 1
        jz .end
        dec_enter
        mov [rbp-Q_A], rax
        mov r13, rcx
        call power_ten
        mov r14, rax
        mov rax, [rbp-Q_A]
        call count_terms
        mov rsi, rcx
        xor ecx, ecx
        call any_roots
        jnz .roots
        call parts_of
        mov [rbp-Q_B], rdx
        int_operation rt_big_mul, rax, r14
        mov rsi, rax
        int_operation rt_rem, rsi, [rbp-Q_B]
        test rax, rax
        jz .same                        ; it has no more digits than those
        int_operation rt_div, rsi, [rbp-Q_B]
        jmp .cut
.same:  mov rax, [rbp-Q_A]
        call lower_number
        dec_leave
.roots: cmp rsi, 1                      ; one term is known digit by digit; of several, each one may be off by one
        jne .several
        mov rcx, r13
        call scaled
        jmp .cut
.several:
        shl rsi, 2
        mov edi, 9                      ; digits to spare: twice as many until all that it can be gives the same
.more:  mov rax, [rbp-Q_A]
        lea rcx, [r13+rdi]
        call scaled
        push rax
        mov rcx, rdi
        call power_ten
        mov [rbp-Q_G], rax
        pop rax
        push rax
        int_operation rt_big_sub, rax, rsi
        int_operation rt_div, rax, [rbp-Q_G]
        mov [rbp-Q_B], rax
        pop rax
        int_operation rt_big_add, rax, rsi
        int_operation rt_div, rax, [rbp-Q_G]
        int_operation rt_compare, rax, [rbp-Q_B]
        je .known
        add rdi, rdi
        jmp .more
.known: mov rax, [rbp-Q_B]
.cut:   mov rsi, rax                    ; over 10...0: only 2 and 5 can be in both
        test rax, rax
        jz dec_add.zero
        mov rdi, r14
        mov r15d, 2*4
        call .strip
        mov r15d, 5*4
        call .strip
        mov rax, rsi
        mov rcx, rdi
        call large_fraction
        dec_leave
.strip: push r13
.once:  dec r13
        js .stripped
        int_operation rt_rem, rsi, r15
        test rax, rax
        jnz .stripped
        int_operation rt_div, rsi, r15
        mov rsi, rax
        int_operation rt_div, rdi, r15
        mov rdi, rax
        jmp .once
.stripped:
        pop r13
.end:   ret
.negative:
        fail m_digits

; rax = number, rcx = digits after the point -> rax = the integer with all of them. Each term is cut towards zero, so it is
; off by less than how many there are.
scaled:
        push rsi
        push rdi
        push r13
        push r14
        push r15
        mov rsi, rax
        call power_ten
        mov rdi, rax
        mov rax, rsi
        call count_terms
        mov r13, rcx
        xor r14d, r14d
        xor r15d, r15d
.next:  mov rax, rsi
        mov rcx, r14
        call term_of
        mov [rbp-Q_C], rdx
        call parts_of
        mov [rbp-Q_D], rdx
        int_operation rt_big_mul, rax, rdi
        cmp qword [rbp-Q_C], ONE
        je .whole
        push rax
        call sign_of
        xchg rax, [rsp]
        test rax, rax
        jz .under
        cmp dword [rsp], 0
        jns .positive
        int_operation rt_big_sub, 0, rax
.positive:
        push rax
        mov rax, [rbp-Q_C]
        call key_parts
        mov [rbp-Q_C], rax
        mov [rbp-Q_X], rdx
        pop rax
        mov rcx, rdx
        call int_power
        int_operation rt_big_mul, rax, [rbp-Q_C]
        cmp qword [rbp-Q_D], ONE
        je .divided
        push rax
        int_operation rt_big_add, [rbp-Q_D], 0
        mov rcx, [rbp-Q_X]
        call int_power
        pop rcx
        xchg rax, rcx
        mov r8, [rbp-Q_LINE]
        call rt_div
.divided:
        test rax, rax
        jz .under
        mov rcx, [rbp-Q_X]
        call power_root
.under:
        pop rcx
        test ecx, ecx
        jns .add
        int_operation rt_big_sub, 0, rax
        jmp .add
.whole: int_operation rt_div, rax, [rbp-Q_D]
.add:   int_operation rt_big_add, rax, r15
        mov r15, rax
        inc r14
        cmp r14, r13
        jb .next
        mov rax, r15
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax, rcx = numbers -> flags as their signed comparison: the sign of the difference. Two terms are compared by their
; squares; with more, digits come out until they tell it, and they always do because it is not 0.
roots_compare:
        dec_enter
        call rt_big_sub
        mov rsi, rax
        xor ecx, ecx
        call any_roots
        jnz .roots
        call sign_of
        jmp .end
.roots: call count_terms
        mov r13, rcx
        xor ecx, ecx
        call term_of
        mov [rbp-Q_A], rax
        mov [rbp-Q_C], rdx
        call sign_of
        cmp r13, 1
        je .end
        cmp r13, 2
        ja .several
        mov r14d, eax
        mov ecx, 1
        mov rax, rsi
        call term_of
        mov [rbp-Q_B], rax
        mov [rbp-Q_D], rdx
        call sign_of
        cmp eax, r14d
        je .end
        mov rdx, [rbp-Q_D]
        test dl, 1
        jz .squares
        bt qword [rdx-1], FRACTION
        jc .several
.squares:
        mov r15d, eax
        int_operation rt_big_mul, [rbp-Q_A], [rbp-Q_A]
        int_operation rt_big_mul, rax, [rbp-Q_C]
        mov rdi, rax
        int_operation rt_big_mul, [rbp-Q_B], [rbp-Q_B]
        int_operation rt_big_mul, rax, [rbp-Q_D]
        int_operation rt_compare, rdi, rax
        mov eax, r14d
        cmovl eax, r15d
        jmp .end
.several:
        shl r13, 2
        mov r14d, 9
.more:  mov rax, rsi
        mov rcx, r14
        call scaled
        mov rdi, rax
        int_operation rt_compare, rdi, r13
        mov eax, 1
        jg .end
        mov rcx, r13
        neg rcx
        int_operation rt_compare, rdi, rcx
        mov eax, -1
        jl .end
        add r14, r14
        jmp .more
.end:   mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        jmp dec_compare.end

macro write_message text { lea rdx, [text]
  mov ecx, text#_len
  call rt_write }

; rax = number with roots, r8d = line: 1/2+3√2-√5/7
show_roots:
        dec_enter
        mov rsi, rax
        call count_terms
        mov r13, rcx
        xor r14d, r14d
.next:  mov rax, rsi
        mov rcx, r14
        call term_of
        mov rdi, rdx
        cmp rdx, ONE
        jne .root
        mov r8, [rbp-Q_LINE]
        call rt_int
        jmp .shown
.root:  call parts_of
        mov [rbp-Q_B], rdx
        mov r15, rax
        call sign_of
        test eax, eax
        js .minus
        test r14, r14
        jz .first
        write_message m_plus
.first: int_operation rt_big_add, r15, 0
        jmp .times
.minus: write_message m_minus
        int_operation rt_big_sub, 0, r15
.times: mov r15, rax
        mov rax, rdi
        xor ecx, ecx
        call any_fraction
        jnz .exponent
        mov rax, r15
        cmp rax, ONE
        je .one
        mov r8, [rbp-Q_LINE]
        call rt_int
.one:   write_message m_root
        mov rax, rdi
        mov r8, [rbp-Q_LINE]
        call rt_int
.below: int_operation rt_big_add, [rbp-Q_B], 0
        cmp rax, ONE
        je .shown
        mov r15, rax
        write_message m_over
        mov rax, r15
        mov r8, [rbp-Q_LINE]
        call rt_int
.shown: inc r14
        cmp r14, r13
        jb .next
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        dec_leave
.exponent:                              ; 32^(1/6) is 2^(5/6)
        call key_parts
        mov rdi, rax
        mov [rbp-Q_C], rdx
        mov rax, r15
        cmp rax, ONE
        je .base
        mov r8, [rbp-Q_LINE]
        call rt_int
        write_message m_times
.base:  mov r15d, ONE
        mov qword [rbp-Q_D], 2
.power: mov rax, rdi
        call bit_length
        cmp [rbp-Q_D], rcx
        jae .written
        mov rax, rdi
        mov rcx, [rbp-Q_D]
        call exact_root
        test rax, rax
        jz .larger
        mov rdi, rax
        imul r15, [rbp-Q_D]
        jmp .power
.larger:
        inc qword [rbp-Q_D]
        jmp .power
.written:
        mov rax, rdi
        mov r8, [rbp-Q_LINE]
        call rt_int
        write_message m_raised
        mov rax, r15
        mov r8, [rbp-Q_LINE]
        call rt_int
        write_message m_over
        mov rax, [rbp-Q_C]
        shl rax, 2
        mov r8, [rbp-Q_LINE]
        call rt_int
        write_message m_close
        jmp .below
