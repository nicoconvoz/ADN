; Lists as sets (venn.inc), with the words of the conditions: C, NQ and P say of each element if it is in one list and in the
; other, in one or in the other, or not there.
;   a C b      what both have              a NQ b     all: first the ones of a
;   a C P b    what only a has             P a C b    what only b has
;   H< a       a in order, from the smallest to the largest         H> a       the other way round
;   LF a (from, how many)
ALL_BUT = 8000000h                      ; in a type: all that is not in that list. It only means something at a side of C.

is_set:                                 ; eax = type: zero flag set if it is of a list. Keeps all.
        push rax
        and eax, not ALL_BUT
        shr eax, 8
        cmp eax, 1
        pop rax
        ret

; After an operand of type eax that is a list, at C: sets it aside. The other operand is next.
set_left:
        pop rdx
        movzx ecx, [owned]
        shl ecx, 4                      ; LET_LEFT
        push rax
        push rcx
        mov ecx, [tok_line]
        push rcx
        push rdx
        call next_token
        jmp emit_push

; eax = type of the right operand, ecx = regions, or 0 = the ones of C -> eax = type of the new list
set_right:
        pop r10
        pop r8                          ; line
        pop r9                          ; LET_LEFT
        pop rdx                         ; type of the left one
        push r10
        call is_set
        require e, t_set
        test ecx, ecx
        jnz .asked
        mov ecx, 1                      ; IN_BOTH
        test eax, ALL_BUT
        jz .left
        add ecx, ecx                    ; IN_LEFT
        test edx, ALL_BUT
        require z, t_rest
.left:  test edx, ALL_BUT
        jz .asked
        mov ecx, 4                      ; IN_RIGHT
.asked: and eax, not ALL_BUT
        and edx, not ALL_BUT
        or r9d, ecx
        mov ecx, edx
        call join_numbers
        cmp eax, ecx
        require e, t_type
        movzx ecx, [owned]
        shl ecx, 5                      ; LET_RIGHT
        or r9d, ecx
        mov ecx, eax
        shl ecx, 8
        movzx ecx, cx
        or r9d, ecx
        push rax
        push r9
        mov ecx, r8d
        call emit_line
        pop r9
        emit 48h, 89h, 0C1h, 58h        ; mov rcx,rax / pop rax
        emit 41h, 0B9h                  ; mov r9d, what is asked
        emit_d r9d
        runtime B_VENN
new_set:
        mov [owned], 1
        mov [value_now], 0
        mov [load_end], 0
        mov [cmp_end], 0
        pop rax
        ret

in_order:                               ; H< list, or H> list, from the comparison
        mov rax, [tok_val]
        cmp eax, 0Ch
        je .way
        cmp eax, 0Fh
        require e, t_need_value
.way:   push rax
        call next_token
        call value
        call is_set
        require e, t_set
        pop rcx
        push rax
        push rcx
        movzx eax, al
        emit 0B9h                       ; mov ecx, type
        emit_d eax
        pop rcx
        movzx eax, [owned]
        shl eax, 4                      ; LET_LEFT
        cmp ecx, 0Fh
        jne .up
        inc eax
.up:    emit 0BAh                       ; mov edx, which way
        emit_d eax
        mov ecx, [prev_line]
        call emit_line
        runtime B_ORDER
        jmp new_set

; What goes after LF name. rbx = the variable, r13d = line. A place, in rax, as coordinates; or (from, how many) of a list: that
; one goes back to who called read_place.
place_or_part:
        cmp byte [rbx+V_TYPE+1], 1
        jne coordinates
        cmp [tok], K_OPEN
        jne coordinates
        call next_token
        call expression
        call need_whole
        cmp [tok], K_COMMA
        je .part
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        runtime B_KEY1
        ret
.part:  pop rax
        call emit_push
        call next_token
        call expression
        call need_whole
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        emit 59h                        ; pop rcx
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        movzx eax, byte [rbx+V_TYPE]
        emit 41h, 0B9h                  ; mov r9d, type
        emit_d eax
        mov ecx, r13d
        call emit_line
        runtime B_SOME
        mov [owned], 1
        mov [value_now], 0
        mov [load_end], 0
        mov [cmp_end], 0
        mov eax, [rbx+V_TYPE]
        pop r13
        pop rbx
        ret
