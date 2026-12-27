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
        int_operation rt_compare, [rdi], r14
        je .same
        int_operation rt_big_mul, [rdi], r14
        call square_root
        test rax, rax
        jz .next
        push rax
        int_operation rt_compare, [rdi], r14
        pop rax
        jg .largest
        int_operation rt_dec_div, rax, [rdi]
        int_operation rt_big_mul, rax, r13
        mov r13, rax
.same:  int_operation rt_big_add, [rdi-8], r13
        mov [rdi-8], rax
        test rax, rax
        jnz .end
        call .remove
        jmp .end
.largest:                               ; the smallest of the two stays
        int_operation rt_dec_div, rax, r14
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
        int_operation rt_compare, [rsi], r14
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
        dec_leave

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
.both:  push rsi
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

; rax = number, r8d = line -> rax = its root: of a/b it is the one of a x b, over b
rt_root:
        test rax, rax
        jz .end
        xor ecx, ecx
        call any_roots
        jnz .nested
        push rax
        call sign_of
        test eax, eax
        pop rax
        js .negative
        dec_enter
        call parts_of
        mov r14, rax
        mov esi, ONE
        mov edi, ONE
        cmp rdx, ONE
        je .above
        mov rax, rdx
        call pull_squares
        mov rsi, rax
        int_operation rt_big_mul, rdx, rsi
        mov rdi, rax                    ; what stays below goes up, and all of it below
.above: mov rax, r14
        call pull_squares
        mov r14, rdx
        cmp rdi, ONE
        je .put
        int_operation rt_big_mul, rax, rsi
        mov rsi, rax
        int_operation rt_dec_div, r14, rdi
        mov r14, rax
        mov rax, rsi
.put:   mov rsi, rax
        mov ecx, 1
        call new_list
        mov rax, r14
        mov rcx, rsi
        call add_term
        jmp roots_end
.end:   ret
.negative:
        fail m_negative
.nested:
        fail m_nested

; To divide, the roots below go away one by one: with b = u + v, where v has the terms with the root of p, b x (u - v) has
; none of them left. p is a divisor of what is under the roots that shares nothing with what it leaves in any of them; v
; has the ones where it is an odd number of times.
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
        mov r13, rdx                    ; p: the largest one, or what it has in common with others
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
        int_operation rt_big_mul, rax, rax
        int_operation rt_big_mul, rax, [rbp-Q_C]
        cmp qword [rbp-Q_D], ONE
        je .divided
        push rax
        int_operation rt_big_mul, [rbp-Q_D], [rbp-Q_D]
        pop rcx
        xchg rax, rcx
        mov r8, [rbp-Q_LINE]
        call rt_div
.divided:
        call whole_root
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
.times: cmp rax, ONE
        je .one
        mov r8, [rbp-Q_LINE]
        call rt_int
.one:   write_message m_root
        mov rax, rdi
        mov r8, [rbp-Q_LINE]
        call rt_int
        int_operation rt_big_add, [rbp-Q_B], 0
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
