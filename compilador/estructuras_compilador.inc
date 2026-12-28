; Lists and grids: declaration, access and changes. A type with structure is the type of its values plus the
; number of dimensions in the bits from 8 up.

single_value:                           ; eax = type: anything but a structure. A union is its text.
        cmp eax, T_UNION
        je union_as_text
        cmp eax, 0FFh
        require be, t_single
        ret

fit_type:                               ; eax = type of the value in rax, ecx = the one that is asked for -> eax = that one
        cmp eax, ecx
        je .end
        cmp cl, T_DEC
        jne .text
        push rcx
        call join_numbers
        pop rcx
        cmp eax, ecx
        require e, t_type
        mov [never], 1
        ret
.text:
        cmp eax, T_UNION
        require e, t_type
        cmp ecx, T_TX
        require e, t_type
        jmp union_as_text
.end:   ret

union_as_text:                          ; where a text is asked for, a union is the text that it shows. Keeps rcx.
        push rcx
        movzx eax, [owned]
        emit 0B9h                       ; mov ecx, 1 if it has no owner
        emit_d eax
        mov ecx, [prev_line]
        call emit_line
        runtime B_UNION_TEXT
        mov [value_now], 0
        mov eax, T_TX
        pop rcx
        ret

note_read:                              ; rax = variable, for the check of G. Keeps rax.
        push rax
        sub rax, [vars]
        mov ecx, [nrefs]
        mov r8, [refs]
        mov [r8+rcx*4], eax
        inc [nrefs]
        pop rax
        ret

note_write:
        push rax
        sub rax, [vars]
        mov ecx, [nwrites]
        mov r8, [writes]
        mov [r8+rcx*4], eax
        inc [nwrites]
        pop rax
        ret

writable:                               ; rax = variable
        cmp dword [rax+V_CONST], 1
        require ne, t_const
        cmp dword [rax+V_CONST], V_LENT
        require ne, t_read_only
        ret

; The current token names a structure -> rax = its variable; the token is consumed
structure:
        cmp [tok], K_NAME
        require e, t_need_name
        call find_var
        test rax, rax
        require nz, t_no_var
        cmp dword [rax+V_TYPE], 0FFh
        require a, t_struct
        test dword [rax+V_TYPE], T_ROW + T_BOX
        require z, t_crew
        jmp next_token

; A structure about to change, whose name is the current token -> rax = its variable
changed_structure:
        cmp [tok], K_NAME
        require e, t_need_name
        call find_var
        test rax, rax
        require nz, t_no_var
        call writable
        call structure
        jmp note_write

emit_structure:                         ; ecx = slot: mov rdx,[rbx+slot]
        emit 48h, 8Bh, 93h
        emit_d ecx
        ret

emit_list:                              ; ecx = slot: mov rcx,[rbx+slot]
        emit 48h, 8Bh, 8Bh
        emit_d ecx
        ret

emit_unpush:                            ; eax = how many: add rsp, 8 * eax
        shl eax, 3
        emit 48h, 81h, 0C4h
        emit_d eax
        ret

; Coordinates of the structure in rbx, line in r13d. One: a value. More: (value, value...).
; The generated code leaves the position in rax.
coordinates:
        push r14
        mov r14d, [rbx+V_TYPE]
        shr r14d, 8
        cmp r14d, 1
        jne .many
        call value
        call need_whole
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        runtime B_KEY1
        pop r14
        ret
.many:  cmp [tok], K_OPEN
        require e, t_need_open
        push r14
        call next_token
.next:  call expression
        call need_whole
        call emit_push
        dec r14d
        jz .all
        cmp [tok], K_COMMA
        require e, t_need_comma
        call next_token
        jmp .next
.all:   cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        runtime B_KEY
        pop rax
        call emit_unpush
        pop r14
        ret

read_place:                             ; LF name coordinates
        push rbx
        push r13
        mov r13d, [tok_line]
        call next_token
        call is_label
        je read_file
        call is_crew
        je answer_or_greeting
        call names_text
        je read_letters
        call structure
        call note_read
        mov rbx, rax
        cmp dword [rbx+V_TYPE], T_MAP
        je ask_map
        cmp dword [rbx+V_TYPE], T_UNION
        je read_piece
        call place_or_part
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        mov ecx, B_GET
        mov edx, B_GET_DEC
        cmp byte [rbx+V_TYPE], T_DEC
        cmove ecx, edx
        call emit_runtime
        mov [value_now], 0
        movzx eax, byte [rbx+V_TYPE]
        pop r13
        pop rbx
        ret

names_text:                             ; zero flag set if the current token is a variable with a text
        cmp [tok], K_NAME
        jne .end
        call find_var
        test rax, rax
        jz .no
        cmp dword [rax+V_TYPE], T_TX
.end:   ret
.no:    test rsp, rsp
        ret

read_letters:                           ; LF name, of a text: a new list with its letters
        call value
        mov ecx, r13d
        call emit_line
        runtime B_LETTERS
        mov [value_now], 0
        mov [owned], 1
        mov eax, 100h + T_TX
        pop r13
        pop rbx
        ret

measure:                                ; FH name, or FH (name, dimension)
        push rbx
        push r13
        mov r13d, [tok_line]
        call next_token
        cmp [tok], K_STR
        je measure_file
        cmp [tok], K_OPEN
        je .which
        call is_crew
        je count_crew
        call structure
        call note_read
        mov ecx, [rax+V_SLOT]
        call emit_structure
        runtime B_LEN
        jmp .end
.which: call holds_structure
        jne measure_file
        call next_token
        call structure
        call note_read
        mov rbx, rax
        cmp [tok], K_COMMA
        require e, t_need_comma
        call next_token
        call expression
        call need_whole
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        runtime B_DIM
.end:   mov [value_now], 0
        mov eax, T_INT
        pop r13
        pop rbx
        ret

s_put:                                  ; FZ name coordinates value A, or FZ label value A
        push rbx
        push r13
        mov r13d, [tok_line]
        xor ebx, ebx
        call next_token
        call is_label
        je write_file
        call changed_structure
        mov rbx, rax
        cmp dword [rax+V_TYPE], T_MAP
        je put_map
        cmp dword [rax+V_TYPE], T_UNION
        require ne, t_only_more
        call coordinates
        call emit_push
        call expression
        movzx ecx, byte [rbx+V_TYPE]
        call fit_type
        emit 59h                        ; pop rcx
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        mov ecx, B_SET
        mov edx, B_SET_INT
        cmp byte [rbx+V_TYPE], T_INT
        cmove ecx, edx
        mov edx, B_SET_TEXT
        cmp byte [rbx+V_TYPE], T_TX
        cmove ecx, edx
        mov edx, B_SET_DEC
        cmp byte [rbx+V_TYPE], T_DEC
        cmove ecx, edx
        call emit_runtime
        pop r13
        pop rbx
        jmp sentence_end

one_dimension:                          ; rax = variable
        mov ecx, [rax+V_TYPE]
        shr ecx, 8
        cmp ecx, 1
        require e, t_one_dim
        ret

s_append:                               ; FB name value A, or FB label value A
        push rbx
        push r13
        mov r13d, [tok_line]
        mov ebx, 1
        call next_token
        call is_label
        je write_file
        call is_crew
        je greet_or_hire
        call changed_structure
        mov rbx, rax
        cmp dword [rax+V_TYPE], T_MAP
        je join_map
        cmp dword [rax+V_TYPE], T_UNION
        je join_more
        call one_dimension
        call expression
        movzx ecx, byte [rbx+V_TYPE]
        call fit_type
        mov ecx, [rbx+V_SLOT]
        call emit_list
        mov ecx, r13d
        call emit_line
        mov ecx, B_APPEND
        mov edx, B_APPEND_INT
        cmp byte [rbx+V_TYPE], T_INT
        cmove ecx, edx
        mov edx, B_APPEND_TEXT
        cmp byte [rbx+V_TYPE], T_TX
        cmove ecx, edx
        mov edx, B_APPEND_DEC
        cmp byte [rbx+V_TYPE], T_DEC
        cmove ecx, edx
        call emit_runtime
        pop r13
        pop rbx
        jmp sentence_end

s_drop:                                 ; FJ name A, or FJ label A
        push rbx
        push r13
        mov r13d, [tok_line]
        call next_token
        call is_label
        je drop_file
        call changed_structure
        mov rbx, rax
        cmp dword [rax+V_TYPE], T_MAP
        je cut_map
        cmp dword [rax+V_TYPE], T_UNION
        require ne, t_only_more
        call one_dimension
        mov ecx, [rax+V_SLOT]
        call emit_list
        mov ecx, r13d
        call emit_line
        runtime B_DROP
        pop r13
        pop rbx
        jmp sentence_end

emit_variable_address:                  ; lea rdx,[rbx+slot of the structure being declared], and the line r15d
        mov ecx, [s_slot]
        emit 48h, 8Dh, 93h
        emit_d ecx
        mov ecx, r15d
        jmp emit_line

; FV and FL: the window (ventana.inc). They are also Roman numerals, 5 and 50 dimensions, but a declaration has a new name.
; Inside s_struct, with the name in the current token.
DIMS_V = 5
DIMS_L = 50
show_image:                             ; FV matrix A
        call structure
        call note_read
        cmp dword [rax+V_TYPE], T_INT + 200h
        require e, t_image
        mov ecx, [rax+V_SLOT]
        call emit_structure
        mov ecx, r15d
        call emit_line
        runtime B_IMAGE
        jmp s_struct.end
listen:                                 ; FL list A, or FL list time A
        call writable
        call structure
        call note_write
        cmp dword [rax+V_TYPE], T_INT + 100h
        require e, t_events
        mov r13d, [rax+V_SLOT]
        xor r14d, r14d
        cmp [tok], K_A
        je .ready
        inc r14d
        call expression
        call need_whole
.ready: emit 0B9h                       ; mov ecx, 1 if there is a time
        emit_d r14d
        mov [s_slot], r13d
        call emit_variable_address
        runtime B_LISTEN
        jmp s_struct.end

; FW name A                        an empty map (mapa.inc)
; OB name A                        an empty union (uniones.inc)
; F name TYPE A                    an empty list
; F name value value... A          a list; with more dimensions, rows between parentheses
; F name (size, size...) Z value A a grid where every place starts with that value
s_struct:
        push rbx
        push r13
        push r14
        push r15
        mov r15d, [tok_line]
        mov eax, dword [tok_val]
        mov [s_dims], eax
        call next_token
        cmp [s_dims], DIMS_L
        jne .named_one
        call is_label
        je wait_file
        call is_crew
        je wait_row
.named_one:
        cmp [tok], K_NAME
        require e, t_need_name
        call find_var
        test rax, rax
        jz .new
        cmp [s_dims], DIMS_V            ; with a name that already exists they are not dimensions
        je show_image
        cmp [s_dims], DIMS_L
        je listen
        lea rdx, [t_repeated]
        jmp compile_error
.new:   mov r13, [tok_ptr]
        mov r14d, [tok_len]
        mov eax, [next_slot]
        add [next_slot], 8
        mov [s_slot], eax
        mov [s_type], 0
        call next_token
        test [s_dims], ROW_DIMS + BOX_DIMS
        jnz declare_crew
        cmp [s_dims], MAP_DIMS
        jne .not_map
        call emit_variable_address
        runtime B_MAP
        jmp .named
.not_map:
        cmp [s_dims], UNION_DIMS
        jne .shaped
        call emit_variable_address
        runtime B_UNION
        jmp .named
.shaped:
        call written_type
        jnc .empty
        mov eax, [tok]
        cmp eax, K_OPEN
        jne .literal
        call is_sized
        test al, al
        jnz .sized
.literal:
        cmp [tok], K_A                  ; FV or FL with a name that does not exist
        jne .values
        cmp [s_dims], DIMS_V
        require ne, t_no_var
        cmp [s_dims], DIMS_L
        require ne, t_no_var
.values:
        call emit_variable_address
        runtime B_LIST
        mov rax, [counts]               ; sizes unknown; depths beyond the source cannot be reached
        mov ecx, [s_dims]
        mov edx, dword [src_len]
        cmp ecx, edx
        cmova ecx, edx
.clear: dec ecx
        js .cleared
        mov qword [rax+rcx*8], 0
        jmp .clear
.cleared:
        xor ecx, ecx
        call row
        cmp [s_dims], 1
        je .named
        xor ebx, ebx
.size:  mov rax, [counts]
        mov eax, [rax+rbx*8]
        emit 68h                        ; push size
        emit_d eax
        inc [pushes]
        inc ebx
        cmp ebx, [s_dims]
        jb .size
        call emit_variable_address
        mov ecx, [s_dims]
        emit 0B9h                       ; mov ecx, dimensions
        emit_d ecx
        runtime B_SHAPE
        mov eax, [s_dims]
        call emit_unpush
        jmp .named
.empty: cmp [s_dims], 1
        require e, t_one_dim
        call type_name
        mov [s_type], eax
        call emit_variable_address
        runtime B_LIST
        jmp .named
.sized: xor ebx, ebx
.dim:   call next_token
        call expression
        call need_whole
        call emit_push
        inc ebx
        cmp [tok], K_COMMA
        je .dim
        cmp [tok], K_CLOSE
        require e, t_need_close
        cmp ebx, [s_dims]
        require e, t_sizes
        call next_token
        cmp [tok], K_Z
        require e, t_need_z
        call next_token
        call expression
        call single_value
        mov [s_type], eax
        call emit_variable_address
        mov ecx, [s_dims]
        emit 0B9h
        emit_d ecx
        mov ecx, B_GRID
        mov edx, B_GRID_INT
        cmp [s_type], T_INT
        cmove ecx, edx
        cmp [s_type], T_DEC
        cmove ecx, edx
        mov edx, B_GRID_TEXT
        cmp [s_type], T_TX
        cmove ecx, edx
        call emit_runtime
        mov eax, [s_dims]
        call emit_unpush
.named: mov r8, r13
        mov r9d, r14d
        call add_named_var
        mov ecx, [s_slot]
        mov [rax+V_SLOT], ecx
        mov ecx, [s_dims]
        shl ecx, 8
        or ecx, [s_type]
        mov [rax+V_TYPE], ecx
.end:   pop r15
        pop r14
        pop r13
        pop rbx
        jmp sentence_end

; Values of a literal at depth ecx, up to its closing word. All the rows of one depth have the same size.
row:
        cmp rsp, [stack_limit]
        require a, t_deep
        push rbx
        push r13
        mov ebx, ecx
        xor r13d, r13d
.next:  cmp [tok], K_A
        je .end
        cmp [tok], K_CLOSE
        je .end
        lea eax, [rbx+1]
        cmp eax, [s_dims]
        je .value
        cmp [tok], K_OPEN
        require e, t_need_open
        call next_token
        lea ecx, [rbx+1]
        call row
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        jmp .counted
.value: call expression
        call single_value
        mov ecx, [s_type]
        test ecx, ecx
        jnz .same
        mov [s_type], eax
        mov ecx, eax
.same:  cmp ecx, T_INT                  ; with one decimal, all of them are
        jne .kept
        cmp eax, T_DEC
        jne .kept
        mov [s_type], eax
        mov ecx, eax
.kept:  call fit_type
        mov ecx, [s_slot]
        call emit_list
        mov ecx, r15d
        call emit_line
        mov ecx, B_APPEND
        mov edx, B_APPEND_INT
        cmp [s_type], T_INT
        cmove ecx, edx
        mov edx, B_APPEND_TEXT
        cmp [s_type], T_TX
        cmove ecx, edx
        mov edx, B_APPEND_DEC
        cmp [s_type], T_DEC
        cmove ecx, edx
        call emit_runtime
.counted:
        inc r13d
        jmp .next
.end:   test r13d, r13d
        require nz, t_need_value
        mov rax, [counts]
        mov ecx, [rax+rbx*8]
        test ecx, ecx
        jnz .known
        mov [rax+rbx*8], r13d
        mov ecx, r13d
.known: cmp r13d, ecx
        require e, t_rows
        pop r13
        pop rbx
        ret

; At "(": al = 1 if what follows its ")" is Z, so it holds sizes and not values. The reading does not move.
is_sized:
        push rsi
        push rbx
        push qword [tok_val]
        push qword [tok_ptr]
        mov eax, [tok_len]
        push rax
        mov eax, [line]
        push rax
        mov eax, [tok_line]
        push rax
        mov eax, [prev_line]
        push rax
        xor ebx, ebx
.next:  mov eax, [tok]
        cmp eax, K_EOF
        je .end
        cmp eax, K_OPEN
        jne .no_open
        inc ebx
.no_open:
        cmp eax, K_CLOSE
        jne .no_close
        dec ebx
.no_close:
        call next_token
        test ebx, ebx
        jnz .next
.end:   xor ecx, ecx
        cmp [tok], K_Z
        sete cl
        mov [tok], K_OPEN
        pop rax
        mov [prev_line], eax
        pop rax
        mov [tok_line], eax
        pop rax
        mov [line], eax
        pop rax
        mov [tok_len], eax
        pop qword [tok_ptr]
        pop qword [tok_val]
        pop rbx
        pop rsi
        mov eax, ecx
        ret

; ---------------------------------------------------------------- operations with whole ones (matrices.inc)

; At an operator (ecx), with a structure of type eax in rax: sets it aside for whole_right
whole_left:
        pop r8
        call need_numbers
        push rcx
        push rax
        movzx edx, [owned]
        push rdx
        mov ecx, [tok_line]
        push rcx
        push r8
        call next_token
        jmp emit_push

; eax = type of the right operand -> eax = type of the result
whole_right:
        pop r8
        pop rcx                         ; line
        pop r9                          ; 1 = the left one belongs to nobody
        pop rdx                         ; its type
        pop r10                         ; operator
        push r8
        push rcx
        shl r9d, 4                      ; FREE_LEFT
        cmp r10d, K_BO
        jae .product
        mov ecx, edx
        call join_numbers
        mov edx, ecx
        cmp eax, edx
        require e, t_dims
        cmp r10d, K_JB
        jne .both
        inc r9d                         ; OP_SUB
.both:  movzx r8d, [owned]
        shl r8d, 5                      ; FREE_RIGHT
        or r9d, r8d
        jmp .emit
.product:
        cmp eax, 0FFh
        jbe .number
        cmp r10d, K_BO
        require e, t_need_int
        call need_numbers
        mov ecx, edx
        call join_numbers
        mov edx, ecx
        cmp eax, edx
        require e, t_two_dims
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 2
        require e, t_two_dims
        or r9d, 6                       ; OP_MATRIX
        jmp .both
.number:
        require_number
        or edx, eax                     ; with a decimal on either side, the result is of decimals
        sub r10d, K_BO - 2              ; OP_TIMES, OP_DIVIDE, OP_REST
        or r9d, r10d
        cmp r10d, K_JO - K_BO + 2
        jne .emit
        cmp dl, T_DEC
        jne .emit
        add r9d, 2                      ; OP_EXACT
.emit:  pop rcx
        mov eax, edx
        emit 48h, 89h, 0C1h, 58h        ; mov rcx,rax / pop rax

; The structure in rax and the other operand in rcx: ecx = line, r9d = operation, eax = type. Keeps eax.
whole_operation:
        push rax
        push r9
        call emit_line
        pop r9
        emit 41h, 0B9h                  ; mov r9d, operation
        emit_d r9d
        runtime B_MATH
        mov [owned], 1
        mov [value_now], 0
        mov [load_end], 0
        mov [cmp_end], 0
        pop rax
        ret

; ---------------------------------------------------------------- maps (mapa.inc)

; (word word...) of the map in rbx: each one pushed. A name is itself, and so is a text; the value of a variable or of
; any other expression goes between parentheses. -> [map_words] = how many, [map_comma] = 1 if two were separated by a
; comma, [map_type] = type written at the end or 0
words_of_map:
        push r14
        push r15
        xor r14d, r14d
        xor r15d, r15d
        cmp [tok], K_OPEN
        require e, t_need_open
        call next_token
.next:  mov eax, [tok]
        cmp eax, K_CLOSE
        je .end
        cmp eax, K_COMMA
        je .comma
        cmp eax, K_NAME
        je .name
        cmp eax, K_YESNO
        je .value
        cmp eax, K_STR
        je .value
        cmp eax, K_NUM
        je .value
        cmp eax, K_DECIMAL
        je .value
        call written_type
        jnc .type
        mov eax, [tok]
        cmp eax, K_OPEN
        require e, t_map_word
        call next_token
        call expression
        cmp [tok], K_CLOSE
        require e, t_need_close
        push rax
        call next_token
        pop rax
        jmp .push
.value: call value
        jmp .push
.name:  call find_var
        test rax, rax
        require z, t_map_var
        mov rdx, [tok_ptr]
        mov r8d, [tok_len]
        call add_text
        mov ecx, 2
        call emit_load
        call next_token
        mov eax, T_TX
.push:  call emit_word
        inc r14d
        jmp .next
.comma: cmp r14d, 1
        require e, t_map_comma
        test r15d, r15d
        require z, t_map_comma
        inc r15d
        call next_token
        jmp .next
.type:  push rax
        call next_token
        pop rax
        cmp [tok], K_CLOSE
        require e, t_map_type
        jmp .ends
.end:   xor eax, eax
.ends:  mov [map_type], eax
        test r15d, r15d
        jz .counted
        cmp r14d, 2
        require e, t_map_comma
.counted:
        mov [map_words], r14d
        mov [map_comma], r15d
        pop r15
        pop r14
        jmp next_token

emit_word:                              ; eax = type of the value in rax: pushed, marked with what it is (mapa.inc)
        call base_type
        cmp eax, T_INT
        je emit_push
        cmp eax, T_UNION
        jne .known
        call union_as_text
.known: cmp eax, T_TX
        je .text
        cmp eax, T_LOG
        require e, t_map_word
        emit 48h, 8Dh, 04h, 85h         ; lea rax,[rax*4+3]
        emit_d 3
        jmp emit_push
.text:  emit 48h, 83h, 0C0h, 2          ; add rax,2
        jmp emit_push

map_call:                               ; ecx = routine: with the words pushed, the map in rbx and the line r13d
        push rcx
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        emit 0B9h                       ; mov ecx, how many
        mov eax, [map_words]
        emit_d eax
        emit 41h, 0B9h                  ; mov r9d, comma
        mov eax, [map_type]
        shl eax, 8
        or eax, [map_comma]
        emit_d eax
        mov ecx, r13d
        call emit_line
        pop rcx
        call emit_runtime
        mov eax, [map_words]
        jmp emit_unpush

; The same, where a type means nothing
plain_words:
        call words_of_map
        cmp [map_type], 0
        require e, t_map_type
        ret

join_map:                               ; FB name (object relation object) A
        call plain_words
        cmp [map_words], 3
        require e, t_map_three
        mov ecx, B_MAP_ADD
        jmp change_map
cut_map:                                ; FJ name (words) A
        call plain_words
        mov eax, [map_words]
        dec eax
        cmp eax, 3
        require b, t_map_cut
        mov ecx, B_MAP_DROP
change_map:
        call map_call
        pop r13
        pop rbx
        jmp sentence_end

put_map:                                ; FZ name (object relation) value A
        call plain_words
        cmp [map_words], 2
        require e, t_map_put
        cmp [map_comma], 0
        require e, t_map_put
        call expression                 ; it may have a map inside
        call emit_word
        mov [map_words], 3
        mov [map_comma], 0
        mov [map_type], 0
        mov ecx, B_MAP_PUT
        jmp change_map

ask_map:                                ; LF name (words): a new list of texts, or with a type at the end, one value
        call words_of_map
        cmp [map_words], 2
        require ae, t_map_ask
        mov ecx, B_MAP_ASK
        call map_call
        mov [value_now], 0
        mov eax, [map_type]
        test eax, eax
        jnz .one
        mov [owned], 1
        mov eax, 100h + T_TX
.one:   pop r13
        pop rbx
        ret

; ---------------------------------------------------------------- unions (uniones.inc)

join_more:                              ; FB name value A
        call expression
        call emit_kind
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        runtime B_JOIN
        pop r13
        pop rbx
        jmp sentence_end

read_piece:                             ; LF name (which TYPE)
        cmp [tok], K_OPEN
        require e, t_piece
        call next_token
        call expression
        call need_whole
        call written_type
        require nc, t_piece
        push rax
        call next_token
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        mov ecx, [rbx+V_SLOT]
        call emit_structure
        mov ecx, r13d
        call emit_line
        mov eax, [rsp]
        emit 0B9h                       ; mov ecx, type
        emit_d eax
        runtime B_PIECE
        mov [value_now], 0
        pop rax
        pop r13
        pop rbx
        ret
