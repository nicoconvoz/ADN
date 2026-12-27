; Decimals in the compiler (their form is in decimales.inc). An integer is already a decimal, so the code written in
; place for the small ones is the same: only what does not fit goes to the runtime, which looks at what it was given.
; What changes is the division, which is exact as soon as one of the two is a decimal.
;
; The copy of a loop that does not look (puerta.inc) is only for integers: any decimal takes it away.

LITERAL_DIGITS = 18             ; up to these, numerator and denominator fit in one digit each

; eax = type: a number of any kind
macro require_number { local .number
  cmp eax, T_INT
  je .number
  cmp eax, T_DEC
  require e, t_need_int
  .number: }

need_whole:                             ; eax = type: an integer
        cmp eax, T_INT
        je .end
        cmp eax, T_DEC
        require ne, t_need_whole
        lea rdx, [t_need_int]
        jmp compile_error
.end:   ret

need_numbers:                           ; al = type of the values of a structure
        cmp al, T_INT
        je .end
        cmp al, T_DEC
        require e, t_need_int
.end:   ret

; eax, ecx = types: if one is of integers and the other of decimals, with the same dimensions, both become the one of
; decimals. An integer already is one, alone or inside a structure.
join_numbers:
        push rdx
        mov edx, eax
        xor edx, ecx
        cmp edx, T_INT xor T_DEC
        jne .end
        cmp al, T_INT
        je .both
        cmp al, T_DEC
        jne .end
.both:  or eax, ecx
        mov ecx, eax
.end:   pop rdx
        ret

base_type:                              ; eax = type of a value -> eax = the one the runtime has to know
        cmp eax, T_DEC
        jne .end
        mov eax, T_INT
.end:   ret

written_type:                           ; the current word -> eax = its type; carry set if it is not a type
        mov eax, T_DEC
        cmp [tok], K_DEC
        je .end
        mov eax, [tok]
        sub eax, K_INT - T_INT
        cmp eax, T_INT
        jb .end
        cmp eax, T_LOG + 1
        cmc
.end:   ret

; At the point, in rsi: goes past the digits after it, and the ones that repeat. Zero flag clear if something is missing.
lex_decimal:
        inc rsi
        call .digits
        cmp byte [rsi], '('
        je .repeat
        test ecx, ecx
        jz .bad
.good:  cmp eax, eax
        ret
.repeat:
        inc rsi
        call .digits
        test ecx, ecx
        jz .bad
        cmp byte [rsi], ')'
        jne .end
        inc rsi
        jmp .good
.bad:   or eax, 1
.end:   ret
.digits:
        xor ecx, ecx
.digit: movzx eax, byte [rsi]
        sub eax, '0'
        cmp eax, 9
        ja .end
        inc rsi
        inc ecx
        jmp .digit

; The value of the current word, a decimal -> eax = T_DEC. Short ones are worked out here.
decimal_value:
        push rsi
        push rbx
        push r12
        push r13
        mov [never], 1
        mov [value_now], 0
        mov rsi, [tok_ptr]
        mov ebx, [tok_len]
        add rbx, rsi
        xor r8d, r8d                    ; all its digits
        xor r9d, r9d                    ; without the ones that repeat
        xor r10d, r10d                  ; 1 = past the point, 2 = in the ones that repeat
        mov r11d, 1                     ; 1 and a zero for each digit after the point that does not repeat
        mov r12d, 1                     ; the same for the ones that repeat
        xor r13d, r13d                  ; how many digits
.next:  cmp rsi, rbx
        jae .read
        movzx eax, byte [rsi]
        inc rsi
        cmp al, '.'
        je .part
        cmp al, '('
        je .part
        sub eax, '0'
        cmp eax, 9
        ja .next                        ; the sign and the last parenthesis
        inc r13d
        cmp r13d, LITERAL_DIGITS
        ja .long
        imul r8, r8, 10
        add r8, rax
        cmp r10d, 1
        jb .whole
        ja .repeats
        imul r11, r11, 10
.whole: mov r9, r8
        jmp .next
.repeats:
        imul r12, r12, 10
        jmp .next
.part:  inc r10d
        jmp .next
.read:  cmp r10d, 2                     ; x with its repetition once, less x without it, leaves nothing behind
        jne .plain
        sub r8, r9
        dec r12
        imul r11, r12
.plain: mov rax, r8                     ; without what both have in common
        mov rcx, r11
.common:
        test rcx, rcx
        jz .found
        xor edx, edx
        div rcx
        mov rax, rcx
        mov rcx, rdx
        jmp .common
.found: mov rcx, rax
        mov rax, r8
        xor edx, edx
        div rcx
        mov r8, rax
        mov rax, r11
        xor edx, edx
        div rcx
        mov r11, rax
        mov rax, [tok_ptr]
        xor r9d, r9d
        cmp byte [rax], '-'
        sete r9b
        cmp r11, 1
        je .integer
        mov edx, [texts_len]
        add [texts_len], 5*8
        mov rax, [texts]
        add rax, rdx
        mov rcx, 4 or (1 shl FRACTION)
        mov [rax], rcx
        shl r9, 63
        or r9, 1
        mov [rax+8], r9
        mov [rax+16], r8
        mov qword [rax+24], 1
        mov [rax+32], r11
        inc edx
        mov ecx, 2
        call emit_load
        jmp .end
.integer:
        neg r9
        xor r8, r9
        sub r8, r9
        mov [tok_val], r8
        mov [tok_big], 0
        pop r13
        pop r12
        pop rbx
        pop rsi
        call value.number
        jmp .typed
.long:  mov rdx, [tok_ptr]
        mov r8d, [tok_len]
        call add_text
        mov ecx, 2
        call emit_load
        mov ecx, [tok_line]
        call emit_line
        runtime B_TEXT_DEC
.end:   pop r13
        pop r12
        pop rbx
        pop rsi
        call next_token
.typed: mov eax, T_DEC
        ret

; INT value: its whole part, cut towards zero
to_whole:
        call next_token
        call sign
        require_number
        cmp eax, T_INT
        je .end
        mov ecx, [prev_line]
        call emit_line
        runtime B_WHOLE
        mov [value_now], 0
        mov eax, T_INT
.end:   ret

; DEC value: the same number, and what is done with it is exact. DEC (value, n): it with n digits after the point, which is
; when those of a root come out.
to_decimal:
        call next_token
        cmp [tok], K_OPEN
        je .group
        call sign
        require_number
.exact: mov [never], 1
        mov eax, T_DEC
        ret
.group: call next_token
        call expression
        require_number
        cmp [tok], K_COMMA
        je .digits
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        jmp .exact
.digits:
        call emit_push
        call next_token
        call expression
        call need_whole
        emit 48h, 89h, 0C1h, 58h        ; mov rcx,rax / pop rax
        mov [load_end], 0
        mov [cmp_end], 0
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        mov ecx, [prev_line]
        call emit_line
        runtime B_DIGITS
        mov [value_now], 0
        jmp .exact

; RZ value: its square root, exact, whose digits do not come out here (raices.inc). RZ (value, n): the one of index n
to_root:
        call next_token
        cmp [tok], K_OPEN
        je .group
        call sign
.square:
        require_number
        mov ecx, [prev_line]
        call emit_line
        runtime B_ROOT
        mov [value_now], 0
        jmp to_decimal.exact
.group: call next_token
        call expression
        cmp [tok], K_COMMA
        je .index
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        jmp .square
.index: require_number
        call emit_push
        call next_token
        call expression
        require_number
        emit 48h, 89h, 0C1h, 58h        ; mov rcx,rax / pop rax
        mov [load_end], 0
        mov [cmp_end], 0
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        mov ecx, [prev_line]
        call emit_line
        runtime B_ROOT_OF
        mov [value_now], 0
        jmp to_decimal.exact

; edx = K_EXACT or K_TIMES, ecx = line
emit_exact:
        push rdx
        push rcx
        call right_to_rcx
        pop rcx
        call emit_line
        pop rdx
        mov ecx, B_DEC_DIV
        cmp edx, K_EXACT
        je emit_runtime
        mov ecx, B_TIMES
        jmp emit_runtime
