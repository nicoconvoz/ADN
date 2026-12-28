; Files (archivos.inc): a label, which is a text or any expression between parentheses, goes where a structure would go.
;   LF label                all that it says          LF label (from, how many)   some of its bytes
;   LF label (TYPE)         a list: its lines, or the values that there are between blanks
;   FH label                its bytes, -1 if there is no such file
;   FZ label value A        it says that, as V would show it
;   FB label value A        ... after what it already said
;   FJ label A              it stops existing
;   FL label A              sleeps until someone else changes it

is_label:                               ; zero flag set if the current token starts one
        cmp [tok], K_STR
        je .end
        cmp [tok], K_OPEN
.end:   ret

label_value:                            ; the current token starts one: its text in rax
        cmp [tok], K_STR
        je .text
        call next_token
        call expression
        mov ecx, T_TX
        call fit_type
        cmp [tok], K_CLOSE
        require e, t_need_close
        jmp next_token
.text:  call value
        ret

; At "(" after FH: zero flag set if the first thing inside is the name of a structure. The reading does not move.
holds_structure:
        push rsi
        push rdi
        lea rsi, [token_state]
        lea rdi, [token_label]
        mov ecx, token_end - token_state
        rep movsb
        mov rsi, [rsp+8]
        call next_token
        cmp [tok], K_NAME
        jne .end
        call names_structure            ; zero flag set if it is
.end:   pushfq
        lea rsi, [token_label]
        lea rdi, [token_state]
        mov ecx, token_end - token_state
        rep movsb
        popfq
        pop rdi
        pop rsi
        ret

; The rest are reached from the words, with rbx and r13 kept and the line in r13d
read_file:
        inc [file_reads]
        call label_value
        cmp [tok], K_OPEN
        jne .whole
        call emit_push
        call next_token
        call written_type
        jnc .list
        call expression
        call need_whole
        call emit_push
        cmp [tok], K_COMMA
        require e, t_need_comma
        call next_token
        call expression
        call need_whole
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        emit 5Ah, 59h                   ; pop rdx / pop rcx
        mov ecx, B_FILE_PIECE
        jmp .text
.whole: mov ecx, B_FILE_READ
.text:  push rcx
        mov ecx, r13d
        call emit_line
        pop rcx
        call emit_runtime
        mov eax, T_TX
        jmp .end
.list:  push rax
        call next_token
        cmp [tok], K_CLOSE
        require e, t_need_close
        call next_token
        emit 58h, 0B9h                  ; pop rax / mov ecx, type
        mov ecx, [rsp]
        emit_d ecx
        mov ecx, r13d
        call emit_line
        runtime B_FILE_LIST
        mov [owned], 1
        pop rax
        or eax, 100h
.end:   mov [value_now], 0
        pop r13
        pop rbx
        ret

measure_file:
        inc [file_reads]
        call label_value
        mov ecx, r13d
        call emit_line
        runtime B_FILE_SIZE
        mov eax, T_INT
        jmp read_file.end

write_file:                             ; ebx = 1 to add
        inc [file_writes]
        call label_value
        call emit_push
        call expression
        push rax
        emit 59h, 0BAh                  ; pop rcx / mov edx, add
        emit_d ebx
        mov ecx, r13d
        call emit_line
        runtime B_FILE_OPEN
        pop rax
        mov [space_at], 0
        cmp eax, 100h + T_TX            ; it can be read again as it was
        je .lines
        call show_value
        runtime B_LINE
        jmp .shut
.lines: cmp [owned], 0
        je .kept
        call emit_push
.kept:  runtime B_LINES
        call free_shown
.shut:  runtime B_FILE_SHUT
        jmp drop_file.end

drop_file:
        inc [file_writes]
        call label_value
        mov ecx, r13d
        call emit_line
        runtime B_FILE_DROP
.end:   pop r13
        pop rbx
        jmp sentence_end

wait_file:                              ; from s_struct, line in r15d
        inc [file_writes]
        mov [file_waits], 1
        call label_value
        mov ecx, r15d
        call emit_line
        runtime B_FILE_WAIT
        jmp s_struct.end
