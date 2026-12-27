; Exact decimals: a numerator and a denominator, so no digit is ever lost. 0.1 is 1/10, and 1/3 is 1/3.
;
; A value has one form only: the denominator is positive, both have no common factor (idea of Yui), and with a
; denominator of 1 it is just the integer. So two equal values are written the same, and an integer is already a decimal.
;
; A fraction is kept like a big integer: a pointer plus 1 to a qword with how many follow, here with the bit FRACTION
; on. Then come the numerator and the denominator, each one written as a big integer. So whatever keeps, copies, moves
; or gives back big integers does the same with these without knowing it, and each part is used as it is.
;
; The common factor goes out before multiplying, not after: the numbers never grow more than they have to. It is the
; relation of relacion.inc, kept once: a/b + c/d with b and d multiples of g is (a x d/g + c x b/g) / g, over b/g x d/g.
SHOWN_REPEAT = 40               ; digits after the point up to which what repeats is shown. Criterion, not a measurement.
ONE = 4                         ; 1 as a small integer

NOT_NUMBER = 1                  ; no value is written like this

; rax, rcx = numbers: zero flag clear if one of them is a fraction. Uses rdx.
any_fraction:
        test al, 1
        jz .right
        mov rdx, [rax-1]
        shl rdx, 1
        shr rdx, 63
        jnz .end
.right: test cl, 1
        jz .none
        mov rdx, [rcx-1]
        shl rdx, 1
        shr rdx, 63
.end:   ret
.none:  cmp eax, eax
        ret

; rax = number -> rax = its numerator, rdx = its denominator: integers, although they may be small ones written as big
parts_of:
        mov edx, ONE
        test al, 1
        jz .end
        bt qword [rax-1], FRACTION
        jnc .end
        mov rdx, [rax+7]
        only_count rdx
        lea rdx, [rax+rdx*8+16]
        add rax, 8
.end:   ret

take_parts:                             ; rax, rcx = numbers -> Q_A to Q_D
        push rcx
        call parts_of
        mov [rbp-Q_A], rax
        mov [rbp-Q_B], rdx
        pop rax
        call parts_of
        mov [rbp-Q_C], rax
        mov [rbp-Q_D], rdx
        ret

one_digit:                              ; rax = integer -> rax = it, as the processor has it; carry set if it does not fit
        test al, 1
        jnz .big
        sar rax, 2
        clc
        ret
.big:   mov rdx, [rax-1]
        mov r9, rdx
        only_count rdx
        cmp rdx, 1
        ja .no
        mov rax, [rax+7]
        test rax, rax
        js .no
        sar r9, 63
        xor rax, r9
        sub rax, r9
        clc
        ret
.no:    stc
        ret

; Without sign: rax = rax by reg, that divides it. Halves are divided much faster. Uses rdx.
macro exact_digit reg { local .long, .end
  mov rdx, rax
  or rdx, reg
  shr rdx, 32
  jnz .long
  xor edx, edx
  div reg#d
  jmp .end
  .long:
  xor edx, edx
  div reg
  .end: }
; The same, and rax has a sign. Uses r9 too.
macro exact_signed reg { cqo
  mov r9, rdx
  xor rax, rdx
  sub rax, rdx
  exact_digit reg
  xor rax, r9
  sub rax, r9 }

take_digits:                            ; Q_A to Q_D -> r13 / r14 and rsi / rdi; carry set if they do not fit
        mov rax, [rbp-Q_A]
        call one_digit
        jc .end
        mov r13, rax
        mov rax, [rbp-Q_B]
        call one_digit
        jc .end
        mov r14, rax
        mov rax, [rbp-Q_C]
        call one_digit
        jc .end
        mov rsi, rax
        mov rax, [rbp-Q_D]
        call one_digit
        mov rdi, rax
.end:   ret

; rax, rcx = two numbers of the processor, not both 0, without sign -> rax = largest one that divides both. Uses rdx.
common_digit:
        test rcx, rcx
        jz .end
.next:  mov rdx, rax
        or rdx, rcx
        shr rdx, 32
        jz .half
        xor edx, edx
        div rcx
        mov rax, rcx
        mov rcx, rdx
        test rcx, rcx
        jnz .next
.end:   ret
.half:  xor edx, edx                    ; dividing halves is much faster
        div ecx
        mov eax, ecx
        mov ecx, edx
        test ecx, ecx
        jnz .half
        ret

; The same for integers of any size; the denominators are positive, so only rax may have a sign. r8d = line.
common:
        push rsi rdi r13 r14 r15 rbp
        mov rbp, r8
        mov r13, rax
        mov r14, rcx
        mov r15, [rbx+ATOP]
.next:  mov rax, r14
        call one_digit
        jc .divide
        mov rsi, rax
        mov rax, r13
        call one_digit
        jc .divide
        cqo
        xor rax, rdx
        sub rax, rdx
        mov rcx, rsi
        mov rsi, rcx
        sar rsi, 63
        xor rcx, rsi
        sub rcx, rsi
        call common_digit
        mov [rbx+ATOP], r15
        call digit_number
        jmp .out
.divide:
        test r14, r14
        jz .last
        mov rax, r13
        mov rcx, r14
        mov r8, rbp
        call rt_rem
        mov r13, r14
        mov r14, rax
        lea rsi, [r13-1]                ; the two that are alive go down, so the rest does not pile up
        test r13b, 1
        jz .next
        cmp rsi, r15
        jbe .next
        cmp rsi, [rbx+ALIMIT]
        jae .next
        mov rdi, r15
        lea r13, [rdi+1]
        mov rcx, [rsi]
        only_count rcx
        inc rcx
        rep movsq
        test r14b, 1
        jz .moved
        lea rsi, [r14-1]
        lea r14, [rdi+1]
        mov rcx, [rsi]
        only_count rcx
        inc rcx
        rep movsq
.moved: mov [rbx+ATOP], rdi
        jmp .next
.last:  mov rax, r13
        test al, 1
        jz .small
        bt qword [rax-1], SIGN_BIT
        jnc .out
        jmp .turn
.small: test rax, rax
        jns .out
.turn:  mov rcx, rax
        xor eax, eax
        mov r8, rbp
        call rt_big_sub
.out:   pop rbp r15 r14 r13 rdi rsi
        ret

digit_number:                           ; rax = digit, without sign -> rax = the integer. Needs no room if it is small.
        mov rdx, SMALL_TOP
        cmp rax, rdx
        jae .big
        shl rax, 2
        ret
.big:   push rdi
        push rax
        mov ecx, 1
        call arena_take
        mov rdi, rax
        pop rax
        mov [rdi+8], rax
        xor eax, eax
        mov ecx, 1
        call big_finish
        pop rdi
        ret

; rax = numerator with its sign, rcx = denominator, of one digit each and without a common factor -> rax = the number
small_fraction:
        cqo
        mov r9, rdx                     ; its sign
        xor rax, rdx
        sub rax, rdx
        cmp rcx, 1
        je .whole
        push rcx
        push rax
        mov ecx, 4
        mov r8, [rbp-Q_LINE]
        push r9
        call arena_take
        pop r9
        mov rdx, 4 or (1 shl FRACTION)
        mov [rax], rdx
        shl r9, 63
        or r9, 1
        mov [rax+8], r9
        pop qword [rax+16]
        mov qword [rax+24], 1
        pop qword [rax+32]
        inc rax
        ret
.whole: mov rdx, SMALL_TOP
        cmp rax, rdx
        jae .big
        xor rax, r9
        sub rax, r9
        shl rax, 2
        ret
.big:   push rdi
        push rax
        push r9
        mov ecx, 1
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov rdi, rax
        pop rax
        neg rax
        pop qword [rdi+8]
        mov ecx, 1
        call big_finish
        pop rdi
        ret

; rax = numerator, rcx = denominator, integers of any size without a common factor -> rax = the number, alone in the arena
large_fraction:
        cmp rcx, ONE
        je .whole
        push rcx
        lea rdx, [rbp-Q_X]
        call big_view
        mov r13, rdx
        mov r14, rcx
        mov r15, rax
        pop rax
        lea rdx, [rbp-Q_Y]
        call big_view
        mov rsi, rdx
        mov rdi, rcx
        lea rcx, [r14+rdi+2]
        push rcx
        mov r8, [rbp-Q_LINE]
        call arena_take
        pop rcx
        push rax
        bts rcx, FRACTION
        mov [rax], rcx
        shl r15, 63
        or r15, r14
        mov [rax+8], r15
        mov r9, rsi
        mov r10, rdi
        lea rdi, [rax+16]
        mov rsi, r13
        mov rcx, r14
        rep movsq
        mov [rdi], r10
        add rdi, 8
        mov rsi, r9
        mov rcx, r10
        rep movsq
        pop rax
        inc rax
        jmp lower_number
.whole: test al, 1                      ; a part of a fraction may be a small one written as big
        jz lower_number
        cmp qword [rax-1], 1
        je .digit
        mov rcx, 1 or (1 shl SIGN_BIT)
        cmp [rax-1], rcx
        jne lower_number
.digit: push rax
        lea rdx, [rbp-Q_X]
        call big_view
        mov rdi, rax
        push qword [rdx]
        mov ecx, 1
        mov r8, [rbp-Q_LINE]
        call arena_take
        pop qword [rax+8]
        xchg rax, rdi
        mov ecx, 1
        call big_finish
        pop rcx
lower_number:                           ; rax = number: only it stays in the arena
        mov rcx, [rbp-Q_TOP]
        test al, 1
        jz .small
        mov r8, [rbp-Q_LINE]
        jmp rt_lower
.small: mov [rbx+ATOP], rcx
        ret

macro int_operation routine, left, right { mov rcx, right
  mov rax, left
  mov r8, [rbp-Q_LINE]
  call routine }

by_common:                              ; rax = integer, rcx = one that divides it -> rax = how many times
        cmp rcx, ONE
        je .end
        mov r8, [rbp-Q_LINE]
        jmp rt_div
.end:   ret

; rax, rcx = numbers, r8d = line -> rax
dec_sub:
        with_roots roots_sub
        dec_enter
        call take_parts
        mov rcx, [rbp-Q_C]
        xor eax, eax
        mov r8, [rbp-Q_LINE]
        call rt_big_sub
        mov [rbp-Q_C], rax
        jmp dec_add.parts
dec_add:
        with_roots roots_add
        dec_enter
        call take_parts
.parts: call take_digits
        jc .large
        mov rcx, r14
        cmp r14, rdi
        je .same
        mov rax, rdi
        call common_digit
        mov rcx, rax
.same:  mov r15, rcx                    ; what both denominators have in common
        cmp rcx, 1
        je .cut
        mov rax, r14
        exact_digit r15
        cmp r14, rdi                    ; most of the times both are the same one
        mov r14, rax
        je .twice
        mov rax, rdi
        exact_digit r15
.twice: mov rdi, rax
.cut:   imul r13, rdi
        jo .large
        imul rsi, r14
        jo .large
        add r13, rsi
        jo .large
        jz .zero
        cmp r15, 1
        je .ready
        mov rax, r13
        cqo
        xor rax, rdx
        sub rax, rdx
        js .large
        mov rcx, r15
        call common_digit
        cmp rax, 1
        je .ready
        mov r8, rax
        mov rax, r13
        exact_signed r8
        mov r13, rax
        mov rax, r15
        exact_digit r8
        mov r15, rax
.ready: imul r14, rdi
        jo .large
        imul r14, r15
        jo .large
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        mov rax, r13
        mov rcx, r14
        call small_fraction
        dec_leave
.zero:  xor eax, eax
        call lower_number
        dec_leave
.large: int_operation common, [rbp-Q_B], [rbp-Q_D]
        mov [rbp-Q_G], rax
        mov rcx, rax
        mov rax, [rbp-Q_B]
        call by_common
        mov [rbp-Q_B], rax
        mov rax, [rbp-Q_D]
        mov rcx, [rbp-Q_G]
        call by_common
        mov [rbp-Q_D], rax
        int_operation rt_big_mul, [rbp-Q_A], [rbp-Q_D]
        mov r13, rax
        int_operation rt_big_mul, [rbp-Q_C], [rbp-Q_B]
        int_operation rt_big_add, r13, rax
        test rax, rax
        jz .zero
        mov r13, rax
        int_operation common, r13, [rbp-Q_G]
        mov r14, rax
        mov rax, [rbp-Q_G]
        mov rcx, r14
        call by_common
        int_operation rt_big_mul, [rbp-Q_D], rax
        int_operation rt_big_mul, [rbp-Q_B], rax
        mov r15, rax
        mov rax, r13
        mov rcx, r14
        call by_common
        mov rcx, r15
        call large_fraction
        dec_leave

; Dividing is multiplying by the inverse: the parts of the right one trade places
rt_dec_div:
        test rcx, rcx
        jz rt_rem.zero
        with_roots roots_div
        dec_enter
        call take_parts
        mov rax, [rbp-Q_C]
        mov rcx, [rbp-Q_D]
        mov [rbp-Q_C], rcx
        mov [rbp-Q_D], rax
        test al, 1                      ; the sign stays above
        jz .small
        bt qword [rax-1], SIGN_BIT
        jnc dec_mul.parts
        jmp .turn
.small: test rax, rax
        jns dec_mul.parts
.turn:  int_operation rt_big_sub, 0, [rbp-Q_C]
        mov [rbp-Q_C], rax
        int_operation rt_big_sub, 0, [rbp-Q_D]
        mov [rbp-Q_D], rax
        jmp dec_mul.parts
dec_mul:
        with_roots roots_mul
        dec_enter
        call take_parts
.parts: cmp qword [rbp-Q_A], 0
        je dec_add.zero
        cmp qword [rbp-Q_C], 0
        je dec_add.zero
        call take_digits
        jc .large
        cmp rdi, 1                      ; each numerator with the other denominator
        je .second
        mov rax, r13
        cqo
        xor rax, rdx
        sub rax, rdx
        mov rcx, rdi
        call common_digit
        cmp rax, 1
        je .second
        mov r15, rax
        mov rax, r13
        exact_signed r15
        mov r13, rax
        mov rax, rdi
        exact_digit r15
        mov rdi, rax
.second:
        cmp r14, 1
        je .ready
        mov rax, rsi
        cqo
        xor rax, rdx
        sub rax, rdx
        mov rcx, r14
        call common_digit
        cmp rax, 1
        je .ready
        mov r15, rax
        mov rax, rsi
        exact_signed r15
        mov rsi, rax
        mov rax, r14
        exact_digit r15
        mov r14, rax
.ready: imul r13, rsi
        jo .large
        imul r14, rdi
        jo .large
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        mov rax, r13
        mov rcx, r14
        call small_fraction
        dec_leave
.large: int_operation common, [rbp-Q_A], [rbp-Q_D]
        mov r13, rax
        mov rcx, rax
        mov rax, [rbp-Q_A]
        call by_common
        mov [rbp-Q_A], rax
        mov rax, [rbp-Q_D]
        mov rcx, r13
        call by_common
        mov [rbp-Q_D], rax
        int_operation common, [rbp-Q_C], [rbp-Q_B]
        mov r13, rax
        mov rcx, rax
        mov rax, [rbp-Q_C]
        call by_common
        int_operation rt_big_mul, [rbp-Q_A], rax
        mov [rbp-Q_A], rax
        mov rax, [rbp-Q_B]
        mov rcx, r13
        call by_common
        int_operation rt_big_mul, [rbp-Q_D], rax
        mov rcx, rax
        mov rax, [rbp-Q_A]
        call large_fraction
        dec_leave

over_same:                              ; Q_A = a x d, Q_C = c x b: the numerators over one denominator
        int_operation rt_big_mul, [rbp-Q_A], [rbp-Q_D]
        push rax
        int_operation rt_big_mul, [rbp-Q_C], [rbp-Q_B]
        mov [rbp-Q_C], rax
        pop qword [rbp-Q_A]
        ret

dec_rem:                                ; as with integers: the rest of a whole number of times, with the sign of the left one
        with_roots roots_rem
        dec_enter
        call take_parts
        call over_same
        int_operation rt_rem, [rbp-Q_A], [rbp-Q_C]
        mov [rbp-Q_A], rax
        int_operation rt_big_mul, [rbp-Q_B], [rbp-Q_D]
        mov [rbp-Q_B], rax
reduced:                                ; Q_A over Q_B, whatever they have in common
        cmp qword [rbp-Q_A], 0
        je dec_add.zero
        int_operation common, [rbp-Q_A], [rbp-Q_B]
        mov r13, rax
        mov rcx, rax
        mov rax, [rbp-Q_B]
        call by_common
        mov r14, rax
        mov rax, [rbp-Q_A]
        mov rcx, r13
        call by_common
        mov rcx, r14
        call large_fraction
        dec_leave

; rax / rcx, cut towards zero, r8d = line -> rax = integer
rt_times:
        test rcx, rcx
        jz rt_rem.zero
        call any_roots
        jnz .roots
        dec_enter
        call take_parts
        call over_same
        int_operation rt_div, [rbp-Q_A], [rbp-Q_C]
        call lower_number
        dec_leave
.roots: push r8
        call rt_dec_div
        pop r8
        xor ecx, ecx
        jmp rt_digits

; rax = number, r8d = line -> rax = its whole part
rt_whole:
        mov ecx, ONE
        jmp rt_times

; rax, rcx = numbers -> flags as the signed comparison of rax with rcx
dec_compare:
        with_roots roots_compare
        dec_enter
        call take_parts
        call take_digits
        jc .large
        mov rax, r13
        imul rdi
        mov r13, rax
        mov rdi, rdx
        mov rax, rsi
        imul r14
        cmp rdi, rdx
        jne .signed
        cmp r13, rax
        seta al
        setb cl
        sub al, cl
        movsx eax, al
        jmp .end
.signed:
        setg al
        setl cl
        sub al, cl
        movsx eax, al
        jmp .end
.large: call over_same
        int_operation rt_compare, [rbp-Q_A], [rbp-Q_C]
        setg al
        setl cl
        sub al, cl
        movsx eax, al
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
.end:   lea rsp, [rbp-40]
        pop r15 r14 r13 rdi rsi rbp
        cmp eax, 0
        ret

; ---------------------------------------------------------------- from digits and to digits

; rcx = how many, frame of here -> rax = 1 with that many zeros
power_ten:
        push rsi
        push rdi
        mov rsi, rcx
        mov edi, ONE
        jmp .more
.eighteen:
        mov rcx, 1000000000000000000*4
        int_operation rt_big_mul, rdi, rcx
        mov rdi, rax
        sub rsi, 18
.more:  cmp rsi, 18
        jae .eighteen
        mov ecx, ONE
.one:   dec rsi
        js .last
        lea rcx, [rcx+rcx*4]
        add rcx, rcx
        jmp .one
.last:  int_operation rt_big_mul, rdi, rcx
        pop rdi
        pop rsi
        ret

; rsi = first letter, rdi = their end, r8d = line -> rax = the number, or NOT_NUMBER. What V shows can be read:
; 5   -0.25   0.1(6)   22/7, and also with a comma.
text_number:
        dec_enter
        cmp rsi, rdi
        jae .bad
        xor r15d, r15d                  ; 1 = negative
        cmp byte [rsi], '-'
        jne .signed
        inc r15d
        inc rsi
.signed:
        mov [rbp-Q_X], r15
        mov r13, rsi                    ; the digits go together to a room
        lea rcx, [rdi+7]
        sub rcx, rsi
        shr rcx, 3
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov r14, rax                    ; r14 = room, r15 = its next letter
        mov r15, rax
        call .digits
        jz .bad
        xor ecx, ecx
        mov [rbp-Q_C], rcx              ; digits after the point, and how many of them repeat
        mov [rbp-Q_D], rcx
        mov qword [rbp-Q_B], ONE
        cmp rsi, rdi
        je .number
        lodsb
        cmp al, '/'
        je .divided
        cmp al, '.'
        je .point
        cmp al, ','
        jne .bad
.point: call .digits
        mov [rbp-Q_C], rcx
        cmp rsi, rdi
        jne .repeated
        test rcx, rcx
        jz .bad
        jmp .number
.repeated:
        lodsb
        cmp al, '('
        jne .bad
        call .digits
        jz .bad
        mov [rbp-Q_D], rcx
        cmp rsi, rdi
        je .bad
        lodsb
        cmp al, ')'
        jne .bad
        cmp rsi, rdi
        jne .bad
.number:
        mov rdi, r15
        call .read
        mov [rbp-Q_A], rax
        cmp qword [rbp-Q_D], 0
        je .tens
        mov rdi, r15                    ; x with its repetition once, less x without it, leaves nothing behind
        sub rdi, [rbp-Q_D]
        call .read
        int_operation rt_big_sub, [rbp-Q_A], rax
        mov [rbp-Q_A], rax
        mov rcx, [rbp-Q_D]
        call power_ten
        int_operation rt_big_sub, rax, ONE
        mov [rbp-Q_B], rax
.tens:  mov rcx, [rbp-Q_C]
        test rcx, rcx
        jz .sign
        call power_ten
        int_operation rt_big_mul, [rbp-Q_B], rax
        mov [rbp-Q_B], rax
.sign:  cmp qword [rbp-Q_X], 0
        je .reduce
        int_operation rt_big_sub, 0, [rbp-Q_A]
        mov [rbp-Q_A], rax
.reduce:
        jmp reduced
.divided:
        push rdi
        mov rdi, r15
        call .read
        mov [rbp-Q_A], rax
        pop rdi
        mov r14, r15
        call .digits
        jz .bad
        cmp rsi, rdi
        jne .bad
        mov rdi, r15
        call .read
        mov [rbp-Q_B], rax
        test rax, rax
        jnz .sign
.bad:   mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        mov eax, NOT_NUMBER
        dec_leave
.digits:                                ; -> rcx = how many, zero flag set if there are none
        xor ecx, ecx
.digit: cmp rsi, rdi
        jae .end
        movzx eax, byte [rsi]
        sub eax, '0'
        cmp eax, 9
        ja .end
        add al, '0'
        mov [r15], al
        inc r15
        inc rsi
        inc rcx
        jmp .digit
.end:   test rcx, rcx
        ret
.read:                                  ; from r14 to rdi -> rax = integer
        push rsi
        mov rsi, r14
        xor r9d, r9d
        mov r8, [rbp-Q_LINE]
        call big_read
        pop rsi
        ret

rt_read_dec:
        push rsi
        push rdi
        push r13
        push r14
        mov r14d, r8d
        call read_trimmed
        mov r13, rax
        mov r8d, r14d
        call text_number
        mov r8d, r14d
        cmp rax, NOT_NUMBER
        jne .good
        fail m_not_dec
.good:  jmp rt_read_int.ready         ; the text in r13 is given back there

; rax = text of a number written in the source, r8d = line -> rax = the number
rt_text_dec:
        push rsi
        push rdi
        lea rsi, [rax+8]
        mov rdi, rsi
        add rdi, [rax]
        call text_number
        pop rdi
        pop rsi
        ret

; rax = positive integer, rcx = divisor, edx = how many it counts for -> rax without it as many times as it divides, which
; are added to r14. Its square goes first, and the square of that: then each one is there once at most.
take_out:
        push rsi
        push rdi
        push r13
        mov rsi, rax
        mov rdi, rcx
        mov r13d, edx
        int_operation rt_compare, rdi, rsi
        jg .end
        int_operation rt_big_mul, rdi, rdi
        mov rcx, rax
        mov rax, rsi
        lea edx, [r13+r13]
        call take_out
        mov rsi, rax
        int_operation rt_rem, rsi, rdi
        test rax, rax
        jnz .end
        int_operation rt_div, rsi, rdi
        mov rsi, rax
        add r14, r13
.end:   mov rax, rsi
        pop r13
        pop rdi
        pop rsi
        ret

; rax = fraction. If its digits end, all of them. If not, the ones that repeat go between parentheses, when that is not
; long, or else its two numbers.
show_fraction:
        bt qword [rax-1], ROOTS
        jc show_roots
        dec_enter
        call parts_of
        mov [rbp-Q_A], rax
        mov [rbp-Q_B], rdx
        bt qword [rax-1], SIGN_BIT
        jnc .positive
        int_operation rt_big_sub, 0, [rbp-Q_A]
        mov [rbp-Q_A], rax
        lea rdx, [m_minus]
        mov ecx, 1
        call rt_write
.positive:
        int_operation rt_div, [rbp-Q_A], [rbp-Q_B]
        mov [rbp-Q_C], rax              ; its whole part
        int_operation rt_rem, [rbp-Q_A], [rbp-Q_B]
        mov [rbp-Q_D], rax              ; and what is left
        mov rax, [rbp-Q_B]
        xor r14d, r14d
        mov ecx, 2*4
        mov edx, 1
        call take_out
        mov r15, r14
        xor r14d, r14d
        mov ecx, 5*4
        mov edx, 1
        call take_out
        cmp r14, r15
        cmovb r14, r15                  ; digits before the ones that repeat
        xor r15d, r15d                  ; and how many repeat
        cmp rax, ONE
        je .known
        mov r13, rax
        mov esi, ONE
.turn:  inc r15
        lea rax, [r14+r15]
        cmp rax, SHOWN_REPEAT
        ja .both
        int_operation rt_big_mul, rsi, 10*4
        int_operation rt_rem, rax, r13
        mov rsi, rax
        cmp rax, ONE
        jne .turn
.known: lea rcx, [r14+r15]
        call power_ten
        int_operation rt_big_mul, [rbp-Q_D], rax
        int_operation rt_div, rax, [rbp-Q_B]
        mov r13, rax                    ; the digits after the point, as an integer
        lea rcx, [r14+r15+23]
        shr rcx, 3
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov rsi, rax
        push qword [rbx+TEXTTO]
        lea rcx, [r14+r15]
        mov rax, r13
        mov r8, [rbp-Q_LINE]
        call aside_start
        push rcx
        call rt_int
        pop rcx
        call aside_end
        pop qword [rbx+TEXTTO]
        mov rdi, rsi
        push rsi
        lea rcx, [r14+r15]
        sub rcx, [rax]
        mov rdx, rax
        mov al, '0'                     ; the zeros in front of them
        rep stosb
        lea rsi, [rdx+8]
        mov rcx, [rdx]
        rep movsb
        pop rsi
        mov rax, [rbp-Q_C]
        call rt_int
        lea rdx, [m_point]
        mov ecx, 1
        call rt_write
        mov rdx, rsi
        mov rcx, r14
        call rt_write
        test r15, r15
        jz .end
        lea rdx, [m_open]
        mov ecx, 1
        call rt_write
        lea rdx, [rsi+r14]
        mov rcx, r15
        call rt_write
        lea rdx, [m_close]
        mov ecx, 1
        call rt_write
        jmp .end
.both:  mov rax, [rbp-Q_A]
        call rt_int
        lea rdx, [m_over]
        mov ecx, 1
        call rt_write
        mov rax, [rbp-Q_B]
        call rt_int
.end:   mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        dec_leave

; rax = number -> rcx = letters it needs, at most: 20 for each digit of 64 bits, and up to 64 after the point
letters_of:
        mov ecx, 21
        test al, 1
        jz .end
        mov rcx, [rax-1]
        bt rcx, FRACTION
        only_count rcx
        jc .fraction
        lea rcx, [rcx+rcx*4+1]
        shl rcx, 2
.end:   ret
.fraction:
        add rcx, 2
        shl rcx, 6
        ret

; rax, rcx = numerator and denominator without a common factor, r8d = line -> rax = the number
fraction_from:
        dec_enter
        call large_fraction
        dec_leave
