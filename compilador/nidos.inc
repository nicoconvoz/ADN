; Loops in one line, an idea of Nicolas Astorga:
;       G i, j H<= 5 KR found, k H> n
; is one loop inside another, and each number goes its own way: alone or with H> or H>= it goes down, with H< or H<=
; it goes up, always one by one. A loop has a lock, how far it goes, and may have a key, KR: a condition that opens it
; before. The key is tried at the end of each turn, from the outer loop to the inner one; the one that turns opens its
; loop and all of those inside it, and the numbers stay where they were.
;
; Before compiling, each one is written again as plain loops, so everything the compiler knows about them is worth here
; too. Nothing inside may move those numbers or their ends: with one step at a time towards a fixed end, it always
; finishes. The names made here start with byte 1, and byte 2 gives the line of what follows. Nobody can write either:
; they are only known once the source is rewritten.
;
; The source is read twice: the first time only measures.

N_KIND  = 0                     ; 0 = another block, 1 = the outer loop of a line, 2 = one inside
N_WAY   = 4                     ; condition code of its comparison
N_ID    = 8
N_BLEN  = 12
N_NAME  = 16
N_LEN   = 24
N_BLINE = 28
N_BOUND = 32                    ; its end, 0 if it is the number 0
N_KEY   = 40                    ; 0 if it has none
N_KLEN  = 48
N_KLINE = 52
N_FIXED = 56                    ; 1 = the end is an operation, kept in a hidden variable; 2 = it is a variable
N_HALF  = 60                    ; 1 = the half of the table was written before (atajos.inc)
N_SIZE  = 64

expand_loops:
        mov [any_structs], 0
        call rewind
.look:  mov eax, [tok]
        cmp eax, K_EOF
        je .looked
        cmp eax, K_F
        je .struct
        cmp eax, K_OB
        je .struct
        call next_token
        jmp .look
.struct:
        mov [any_structs], 1
.looked:
        mov [nest_out], 0
        call nest_pass
        cmp [nests], 0
        je .end
        lea rdx, [t_too_big]
        cmp rdi, 800000h
        ja plain_error
        lea rcx, [rdi+16]
        call reserve
        mov [nest_out], rax
        call nest_pass
        mov [src_len], rdi
        mov rax, [nest_out]
        mov [src], rax
        mov [nested], 1
.end:   ret

nest_pass:                              ; -> rdi = size. rbx = first byte not copied yet; blocks are kept from rbp down
        push rbp
        mov rbp, rsp
        xor edi, edi
        mov [nest_ids], 0
        mov [in_struct], 0
        mov rbx, [src]
        call rewind
.word:  cmp rsp, [stack_limit]
        lea rdx, [t_deep]
        jb compile_error
        mov eax, [tok]
        cmp eax, K_EOF
        je .finish
        cmp eax, K_G
        je .loop
        cmp eax, K_TAA
        je .close
        cmp eax, K_Z
        je .let
        cmp eax, K_S
        je .block
        cmp eax, K_U
        je .block
        cmp eax, K_F
        jne .no_struct
        mov [in_struct], 1              ; there Z is the value of every place
.no_struct:
        cmp eax, K_A
        jne .no_end
        mov [in_struct], 0
.no_end:
        cmp eax, K_M
        jne .next
        mov rsp, rbp                    ; what was left open is told when it is compiled
.next:  call next_token
        jmp .word
.finish:
        mov rcx, [src]
        add rcx, [src_len]
        call .copy
        mov rsp, rbp
        pop rbp
        ret
.block: sub rsp, N_SIZE
        mov dword [rsp+N_KIND], 0
        jmp .next

.copy:                                  ; from rbx to rcx
        mov rdx, rbx
        sub rcx, rbx
        jmp put_text

.let:   cmp [in_struct], 0
        jne .next
        call next_token
        cmp [tok], K_NAME
        jne .word
        mov r10, rsp
        call moved_name
        jmp .word

.loop:  mov r14, [tok_ptr]
        mov r15d, [tok_line]
        sub rsp, 64                     ; is it one of these? a number, maybe its end, and a comma or a key
        mov rdx, rsp
        call save_place
        call next_token
        cmp [tok], K_NAME
        jne .plain
        call next_token
        cmp [tok], K_CMP
        jne .after
        call next_token
        call negative_number
        jc .plain
        call skip_operand
        jc .plain
.after: cmp [tok], K_COMMA
        je .nest
        cmp [tok], K_KR
        je .nest
.plain: mov rdx, rsp
        call load_place
        add rsp, 64
        call last_turn                  ; only the last turn may count
        lea r10, [put_last_turn]
        jnc .shortcut
        call even_total                 ; or the total may come from its two ends
        lea r10, [put_total]
        jc .block
.shortcut:
        push r10
        inc [nests]
        mov rcx, r14
        call .copy
        mov rbx, r14
        mov eax, r15d
        call put_line
        pop r10
        call r10
        jmp .block

.nest:  mov rdx, rsp
        call load_place
        add rsp, 64
        inc [nests]
        mov r12d, 1
        xor r13d, r13d                  ; how many
.item:  call next_token
        cmp [tok], K_NAME
        require e, t_need_name
        mov r10, rsp
        call moved_name
        cmp rsp, [stack_limit]
        lea rdx, [t_deep]
        jb compile_error
        sub rsp, N_SIZE
        inc r13d
        mov [rsp+N_KIND], r12d
        inc [nest_ids]
        mov eax, [nest_ids]
        mov [rsp+N_ID], eax
        mov rax, [tok_ptr]
        mov [rsp+N_NAME], rax
        mov eax, [tok_len]
        mov [rsp+N_LEN], eax
        mov dword [rsp+N_WAY], 0Fh
        mov qword [rsp+N_BOUND], 0
        mov dword [rsp+N_FIXED], 0
        mov dword [rsp+N_HALF], 0
        mov qword [rsp+N_KEY], 0
        call next_token
        cmp [tok], K_CMP
        jne .no_bound
        mov rax, [tok_val]
        mov [rsp+N_WAY], eax
        sub eax, 0Ch                    ; H< H>= H<= H> are 0Ch to 0Fh
        cmp eax, 3
        require be, t_way
        call next_token
        mov rax, [tok_ptr]
        mov [rsp+N_BOUND], rax
        mov eax, [tok_line]
        mov [rsp+N_BLINE], eax
        cmp [tok], K_NAME
        jne .not_name
        mov dword [rsp+N_FIXED], 2
.not_name:
        cmp [tok], K_OPEN
        jne .bound
        mov dword [rsp+N_FIXED], 1
.bound: call negative_number
        jc .no_value
        call skip_operand
.no_value:
        require nc, t_need_value
        mov rax, [skipped_end]
        sub rax, [rsp+N_BOUND]
        mov [rsp+N_BLEN], eax
.no_bound:
        cmp [tok], K_KR
        jne .no_key
        call next_token
        mov rax, [tok_ptr]
        mov [rsp+N_KEY], rax
        mov eax, [tok_line]
        mov [rsp+N_KLINE], eax
        call skip_value
        mov rax, [skipped_end]
        sub rax, [rsp+N_KEY]
        mov [rsp+N_KLEN], eax
.no_key:
        mov r12d, 2
        cmp [tok], K_COMMA
        je .item

        ; no end can be a number that moves in its own loop or in one inside
        mov r8, rsp
        xor ecx, ecx
.check: mov r9, rsp
        cmp dword [r8+N_FIXED], 2
        jne .checked
.against:
        push rcx
        push rsi
        push rdi
        mov ecx, [r8+N_BLEN]
        cmp ecx, [r9+N_LEN]
        jne .different
        mov rsi, [r8+N_BOUND]
        mov rdi, [r9+N_NAME]
        repe cmpsb
.different:
        pop rdi
        pop rsi
        pop rcx
        require ne, t_moved
        cmp r9, r8
        je .checked
        add r9, N_SIZE
        jmp .against
.checked:
        add r8, N_SIZE
        inc ecx
        cmp ecx, r13d
        jb .check

        mov rcx, r14
        call .copy
        cmp r13d, 2
        jne .no_half
        mov r10, rsp
        lea r11, [rsp+N_SIZE]
        call half_table
        jc .no_half
        mov dword [rsp+N_SIZE+N_HALF], 1
        mov eax, r15d
        call put_half
.no_half:
        mov eax, r13d                   ; r12 = the entry of each one, from the outer one
        dec eax
        shl eax, 6                      ; N_SIZE
        lea r12, [rsp+rax]
        push r12
        sub r12, N_SIZE
        mov r14d, r13d
.starts:                                ; where each inner one starts, to go back there
        dec r14d
        jz .started
        mov eax, r15d
        call put_line
        put 'Z '
        mov al, 'a'
        call put_hidden
        call put_name
        put 'A '
        sub r12, N_SIZE
        jmp .starts
.started:
        pop r12
.open:  mov eax, r15d
        call put_line
        cmp dword [r12+N_KIND], 1
        je .outer
        put 'Z '
        call put_name
        mov al, 'a'
        call put_hidden
        put 'A '
.outer: cmp dword [r12+N_FIXED], 1
        jne .no_fixed
        put 'Z '
        mov al, 'b'
        call put_hidden
        mov eax, [r12+N_BLINE]
        call put_line
        mov rdx, [r12+N_BOUND]
        mov ecx, [r12+N_BLEN]
        call put_text
        put ' A '
.no_fixed:
        cmp qword [r12+N_KEY], 0
        je .no_lock
        put 'Z '
        mov al, 'f'
        call put_hidden
        put 'no A '
.no_lock:
        put 'G '
        call put_name
        mov eax, [r12+N_WAY]
        lea rdx, [ways+rax*4-0Ch*4]
        mov ecx, 4
        call put_text
        cmp dword [r12+N_FIXED], 1
        jne .as_written
        mov al, 'b'
        call put_hidden
        jmp .keys
.as_written:
        lea rdx, [t_zero_end]
        mov ecx, 1
        cmp qword [r12+N_BOUND], 0
        je .end_text
        mov rdx, [r12+N_BOUND]
        mov ecx, [r12+N_BLEN]
.end_text:
        call put_text
        put ' '
.keys:  mov r14, r12
        lea rdx, [t_and_not]
        mov [key_link], rdx
        call put_locked
        sub r12, N_SIZE
        dec r13d
        jnz .open
        mov eax, [tok_line]
        call put_line
        mov rbx, [tok_ptr]
        jmp .word

.close: cmp rsp, rbp
        je .next
        cmp dword [rsp+N_KIND], 0
        jne .moved
        add rsp, N_SIZE
        jmp .next
.moved: mov rcx, [tok_ptr]
        call .copy
        put ' '
        mov r12, rsp                    ; the outer one of this line
        xor r13d, r13d
.find:  cmp dword [r12+N_KIND], 1
        je .found
        add r12, N_SIZE
        jmp .find
.found: mov r14, r12
.try:   cmp qword [r12+N_KEY], 0        ; S key T Z open si A Y ...
        je .no_try
        inc r13d
        put 'S '
        mov eax, [r12+N_KLINE]
        call put_line
        mov rdx, [r12+N_KEY]
        mov ecx, [r12+N_KLEN]
        call put_text
        put ' T Z '
        mov al, 'f'
        call put_hidden
        put 'si A Y '
.no_try:
        cmp r12, rsp
        je .tried
        sub r12, N_SIZE
        jmp .try
.tried: mov eax, [tok_line]
        call put_line
        call put_step
.shut:  dec r13d
        js .turned
        put 'TAA '
        jmp .shut
.turned:
        put 'TAA '
        mov eax, [rsp+N_KIND]
        mov ecx, [rsp+N_HALF]
        add rsp, N_SIZE
        cmp eax, 1
        je .closed
        mov r12, rsp                    ; the loop around: it moves on unless a key opened it
        mov r14, rsp
        lea rdx, [t_if_not]
        mov [key_link], rdx
        call put_locked
        mov r12, rsp
        xor r13d, r13d
        lea rdx, [t_if_not]
        cmp [key_link], rdx
        je .free
        inc r13d
        put 'T '
.free:  call put_step
        jmp .shut
.closed:
        test ecx, ecx
        jz .no_other
        put 'TAA '
.no_other:
        mov rbx, rsi                    ; past the TAA
        jmp .next

; The current word is a name: a mistake if one of the loops open from r10 to rbp moves it or ends there
moved_name:
        cmp r10, rbp
        jae .end
        cmp dword [r10+N_KIND], 0
        je .next
        mov r8, [r10+N_NAME]
        mov ecx, [r10+N_LEN]
        call .same
        require ne, t_moved
        cmp dword [r10+N_FIXED], 2
        jne .next
        mov r8, [r10+N_BOUND]
        mov ecx, [r10+N_BLEN]
        call .same
        require ne, t_moved
.next:  add r10, N_SIZE
        jmp moved_name
.end:   ret
.same:  cmp ecx, [tok_len]
        jne .end
        push rsi
        push rdi
        mov rsi, r8
        mov rdi, [tok_ptr]
        repe cmpsb
        pop rdi
        pop rsi
        ret

; Goes past one operand, from its first word. Carry flag set if there is none. [skipped_end] = where it ends,
; [skipped_len] = its size
skip_operand:
        mov rax, [tok_ptr]
        push rax
.start: mov eax, [tok]
        cmp eax, K_NAME
        je .last
        cmp eax, K_NUM
        je .last
        cmp eax, K_DECIMAL
        je .last
        cmp eax, K_INT
        je .prefix
        cmp eax, K_DEC
        je .prefix
        cmp eax, K_RZ
        je .prefix
        cmp eax, K_STR
        je .last
        cmp eax, K_YESNO
        je .last
        cmp eax, K_OPEN
        je .group
        cmp eax, K_FH
        je .prefix
        cmp eax, K_LF
        je .named
        cmp eax, K_FJ                   ; takes out the last one of a list
        je .prefix
        cmp eax, K_MI
        jne .none
.named: call next_token
        cmp [tok], K_NAME
        jne .none
.prefix:
        call next_token
        jmp .start
.group: xor ecx, ecx
.inside:
        cmp [tok], K_OPEN
        jne .no_open
        inc ecx
.no_open:
        cmp [tok], K_CLOSE
        jne .no_close
        dec ecx
        jz .last
.no_close:
        cmp [tok], K_EOF
        je .none
        push rcx
        call next_token
        pop rcx
        jmp .inside
.last:  mov rax, [tok_ptr]
        mov ecx, [tok_len]
        add rax, rcx
        mov [skipped_end], rax
        pop rcx
        sub rax, rcx
        mov [skipped_len], eax
        call next_token
        clc
        ret
.none:  pop rax
        stc
        ret

skip_value:                             ; goes past operands joined by operators
        cmp [tok], K_P
        jne .operand
        call next_token
        jmp skip_value
.operand:
        call skip_operand
        require nc, t_need_value
        mov eax, [tok]
        cmp eax, K_CMP
        je .joined
        cmp eax, K_C
        je .joined
        cmp eax, K_P
        je .joined
        cmp eax, K_NQ
        jb .end
        cmp eax, K_OJ
        ja .end
.joined:
        call next_token
        jmp skip_value
.end:   ret

put_text:                               ; rdx, ecx
        cmp [nest_out], 0
        je .counted
        push rsi
        push rdi
        push rcx
        add rdi, [nest_out]
        mov rsi, rdx
        rep movsb
        pop rcx
        pop rdi
        pop rsi
.counted:
        add rdi, rcx
        ret
put_z:  xor ecx, ecx
.len:   cmp byte [rdx+rcx], 0
        je put_text
        inc ecx
        jmp .len
put_number:                             ; eax, and a space
        lea rdx, [nest_digits+15]
        mov byte [rdx], ' '
        mov ecx, 1
.next:  push rcx
        push rdx
        xor edx, edx
        mov ecx, 10
        div ecx
        mov r8d, edx
        pop rdx
        pop rcx
        add r8b, '0'
        dec rdx
        inc ecx
        mov [rdx], r8b
        test eax, eax
        jnz .next
        jmp put_text
put_line:                               ; eax = line of what follows
        push rax
        put 2
        pop rax
        jmp put_number
put_hidden:                             ; al = letter; the variable of that use, of the loop r12
        mov byte [nest_name], 1
        mov [nest_name+1], al
        lea rdx, [nest_name]
        mov ecx, 2
        call put_text
        mov eax, [r12+N_ID]
        jmp put_number
put_name:                               ; the number of the loop r12
        mov rdx, [r12+N_NAME]
        mov ecx, [r12+N_LEN]
        call put_text
        put ' '
        ret
put_step:                               ; one step of the loop at r12
        put 'Z '
        call put_name
        call put_name
        lea rdx, [t_step_up]
        test dword [r12+N_WAY], 1       ; 0Ch H< and 0Eh H<= go up
        jz .way
        lea rdx, [t_step_down]
.way:   jmp put_z
put_locked:                             ; [key_link] before each lock from the loop r14 out to the outer one
        push r12
        mov r12, r14
.next:  cmp qword [r12+N_KEY], 0
        je .none
        mov rdx, [key_link]
        call put_z
        mov al, 'f'
        call put_hidden
        lea rdx, [t_and_not]
        mov [key_link], rdx
.none:  cmp dword [r12+N_KIND], 1
        je .end
        add r12, N_SIZE
        jmp .next
.end:   pop r12
        ret
