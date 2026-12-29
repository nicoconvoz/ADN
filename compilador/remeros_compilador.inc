; Rowers and greetings (remeros.inc):
; (FP row TYPE A is one too, for the card: placa_compilador.inc)
;   FR row TYPE A            an empty row of works whose answers are of that type; without it, they answer nothing
;   FB row MI name (...) A   a rower will do it, in its own cabin
;   LF row which             its answer: if it is not there yet, sleeps until it is
;   FH row                   how many works it has
;   FL row A                 sleeps until all have ended
;   FS box TYPE A            an empty box of greetings
;   FB box value A           greets: it does not wait for anybody
;   LF box                   the oldest greeting, that leaves the box
;   FH box                   how many there are. If there is none, sleeps until there is; 0 = nobody is left to send any
; A box goes to a function through L name FS TYPE.

is_crew:                                ; the current token names a row or a box: zero flag set, and rax = its variable
        cmp [tok], K_NAME
        jne .end
        call find_var
        test rax, rax
        jz .no
        test dword [rax+V_TYPE], T_ROW + T_BOX
        jz .no
        cmp eax, eax
.end:   ret
.no:    or eax, 1
        ret

; The type of a value, written -> eax
whole_type:
        mov eax, T_UNION
        cmp [tok], K_OB
        je next_token
        xor ecx, ecx
        cmp [tok], K_F
        jne .single
        mov ecx, dword [tok_val]
        shl ecx, 8
        push rcx
        call next_token
        pop rcx
        cmp ecx, T_MAP
        jne .single
        mov eax, ecx
        ret
.single:
        push rcx
        call type_name
        pop rcx
        or eax, ecx
        ret

; From s_struct, with the name kept in r13 and r14d and the word after it in the current token
declare_crew:
        mov [has_crew], 1
        mov eax, T_VOID
        cmp [tok], K_A
        jne .typed
        cmp [s_dims], ROW_DIMS
        je .known
.typed: call whole_type
.known: mov [s_type], eax
        call emit_variable_address
        emit 0B9h                       ; mov ecx, type
        mov eax, [s_type]
        or eax, [card_mark]
        emit_d eax
        mov ecx, B_ROW
        mov edx, B_BOX
        cmp [s_dims], BOX_DIMS
        cmove ecx, edx
        call emit_runtime
        jmp s_struct.named

; The rest are reached from the words, with rbx and r13 kept, the line in r13d and the variable in rax
greet_or_hire:                          ; FB
        mov rbx, rax
        call note_write
        call next_token
        test dword [rbx+V_TYPE], T_ROW
        jnz hire
        call expression
        mov ecx, [rbx+V_TYPE]
        xor ecx, T_BOX
        call fit_type
        call emit_give
        mov ecx, [rbx+V_SLOT]
        call emit_list
        mov ecx, r13d
        call emit_line
        runtime B_SAY
        pop r13
        pop rbx
        jmp sentence_end

emit_give:                              ; eax = type of the value in rax: it is made fit for another cabin. Line in r13d
        emit 0B9h                       ; mov ecx, type
        emit_d eax
        movzx eax, [owned]
        emit 0BAh                       ; mov edx, 1 if it has no owner
        emit_d eax
        mov ecx, r13d
        call emit_line
        runtime B_GIVE
        ret

hire:   cmp [tok], K_MI
        require e, t_need_call
        call hired_function             ; its arguments pushed; r8 = the function
        mov eax, [r8+F_RET]
        mov ecx, [rbx+V_TYPE]
        xor ecx, T_ROW
        push r8
        cmp r8, [func]                  ; its answer is not known yet, but cortes.inc wrote it
        je .same
        cmp eax, ecx
        je .same
        call join_numbers               ; an integer already is a decimal
        mov ecx, [rbx+V_TYPE]
        xor ecx, T_ROW
        cmp eax, ecx
        require e, t_type
.same:  pop r8
        push r8
        mov edx, [r8+F_ARGS]
        mov r8d, [r8+F_NARGS]
        shl rdx, 3
        add rdx, [args]
        shl r8d, 3
        mov rax, [rsp]
        cmp rax, [func]
        jne .types
        push rdi                        ; the lists of a part belong to who gave it: nothing to give back
        mov rdi, [nest_types]
        test rdi, rdi
        jnz .place
        push rdx r8
        mov ecx, 8
        call reserve_table
        pop r8 rdx
        mov [nest_types], rax
        mov rdi, rax
.place: xor ecx, ecx
.type:  cmp ecx, r8d
        jae .typed
        mov rax, [rdx+rcx]
        cmp eax, 0FFh
        jbe .put
        shr rax, 32
        shl rax, 32
        or rax, T_LOG
.put:   mov [rdi+rcx], rax
        add ecx, 8
        jmp .type
.typed: mov rdx, rdi
        pop rdi
.types: call add_text                   ; their types and slots go with the texts
        mov ecx, 2
        call emit_load
        emit 48h, 89h, 0C2h             ; mov rdx,rax
        mov ecx, [rbx+V_SLOT]
        call emit_list
        mov ecx, r13d
        call emit_line
        pop r8
        call card_hire
        setnc al
        movzx eax, al
        push rax
        emit 4Ch, 8Dh, 0Dh              ; lea r9,[the function]
        mov rcx, rdi
        sub rcx, [code]
        mov eax, [r8+F_CODE]
        sub eax, ecx
        sub eax, 4
        emit_d eax
        pop rdx
        push qword [r8+F_NARGS]
        mov ecx, B_HIRE_CARD
        test edx, edx
        jnz .whole_work
        mov ecx, B_HIRE
        mov eax, [loop_id]
        test eax, eax
        jz .now
        mov edx, [depth]
        cmp edx, [turn_depth]           ; not inside an S or a U: there could be many turns without hiring
        jne .now
        shl rax, 4
        add rax, [gates]
        mov dword [rax+G_HIRES], 1
        mov ecx, B_HIRE_MORE
.now:   cmp r8, [func]                  ; half of what is left of a loop (cortes.inc)
        jne .whole_work
        mov ecx, B_HIRE_PART
.whole_work:
        call emit_runtime
        pop rax
        mov eax, eax
        test eax, eax
        jz .end
        call emit_unpush
.end:   mov [load_end], 0
        mov [value_now], 0
        pop r13
        pop rbx
        jmp sentence_end

; What follows may take long: if the loop where it is written hires in each turn, now it greets. The mark is from the first pass.
emit_greet:
        mov ecx, [loop_id]
emit_greet_of:                          ; ecx = loop
        test ecx, ecx
        jz .none
        shl rcx, 4
        add rcx, [gates]
        cmp dword [rcx+G_HIRES], 0
        je .none
        runtime B_GREET
        mov [load_end], 0
.none:  ret

answer_or_greeting:                     ; LF
        mov rbx, rax
        call note_read
        call next_token
        test dword [rbx+V_TYPE], T_ROW
        jz .box
        cmp dword [rbx+V_TYPE], T_ROW + T_VOID
        require ne, t_no_value
        call value
        call need_whole
        mov ecx, B_ANSWER
        jmp .call
.box:   mov rax, rbx
        call note_write
        mov ecx, B_GREETING
.call:  push rcx
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        pop rcx
        call emit_runtime
        mov eax, [rbx+V_TYPE]
        and eax, not (T_ROW + T_BOX)
        mov [owned], 1
.end:   mov [value_now], 0
        mov [load_end], 0
        pop r13
        pop rbx
        ret

count_crew:                             ; FH
        mov rbx, rax
        call note_read
        call next_token
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        mov ecx, B_ROW_COUNT
        mov edx, B_HEARD
        test dword [rbx+V_TYPE], T_BOX
        cmovnz ecx, edx
        call emit_runtime
        mov eax, T_INT
        jmp answer_or_greeting.end

wait_row:                               ; FL, from s_struct
        test dword [rax+V_TYPE], T_ROW
        require nz, t_crew
        mov ecx, [rax+V_SLOT]
        call emit_structure
        call next_token
        runtime B_ROW_WAIT
        jmp s_struct.end
