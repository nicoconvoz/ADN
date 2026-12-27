; The relation is kept and applied once, an idea of Nicolas Astorga: 3x1 + 3x2 + 3x3 is 3 x (1 + 2 + 3), one product
; instead of three. Integers have no limit, so the result is always the same.
;
; In one expression, consecutive terms with the same factor, written first or last, become one product.
; In a loop, Z t t BJ k BO x with k fixed keeps the sum of x in a hidden variable, and the product is done when
; the loop ends. It asks that nothing else in the loop reads or writes t.
;
; Both look ahead in the source, without compiling. The first pass of a function compiles everything as it is
; written, so mistakes are found there, and notes which sentences of its loops can wait.

LOOK_AHEAD = 256                ; words looked at from one point; criterion: a longer sum is compiled as written

; A sentence of a loop that adds a product
R_LOOP  = 0
R_PICK  = 4                     ; which factor is the relation: 1 first, 2 last, 0 neither
R_VAR   = 8                     ; variable that accumulates
R_FIRST = 12                    ; variable of each factor; IS_NUMBER or NOT_SIMPLE
R_LAST  = 16
R_HELD  = 20                    ; hidden variable
R_NAME  = 24                    ; where the accumulator and the factors are written in the source
R_TEXT1 = 32
R_TEXT2 = 40
R_BO    = 48                    ; the BO before the last factor
R_SIZE  = 64
IS_NUMBER  = -1
NOT_SIMPLE = -2

macro token_copy to, from { push rsi
  push rdi
  lea rsi, [from]
  lea rdi, [to]
  mov ecx, token_end - token_state
  rep movsb
  pop rdi
  pop rsi }

peek_start:                             ; looks at the words ahead until peek_end
        mov [peek_source], rsi
        token_copy token_peek, token_state
        ret
peek_end:                               ; keeps rax
        mov rsi, [peek_source]
        token_copy token_state, token_peek
        ret

peek_next:                              ; zero flag set when it has looked too far
        dec [peek_left]
        jz .end
        call next_token
        or eax, 1
.end:   ret

; From the first word of a term, looks at it: operands joined by BO. eax = 1 if it is a product of that kind; its
; first and last factors, if they are a name or a number, stay in [first_at], [first_len], [last_at], [last_len],
; and the last BO in [last_bo].
scan_term:
        mov [first_at], 0
        mov [operands], 0
.operand:
        mov [composed], 0
.start: mov eax, [tok]
        cmp eax, K_NAME
        je .simple
        cmp eax, K_NUM
        je .simple
        cmp eax, K_OPEN
        je .group
        mov [composed], 1
        cmp eax, K_FH
        je .prefix
        cmp eax, K_LF
        je .named
        cmp eax, K_MI
        jne .no
.named: push rax
        call peek_next
        pop rax
        jz .no
        cmp eax, K_MI
        jne .prefix
        call gives_structure
        je .no
.prefix:
        call peek_next
        jz .no
        jmp .start
.group: xor eax, eax
.inside:
        cmp [tok], K_OPEN
        jne .no_open
        inc eax
.no_open:
        cmp [tok], K_CLOSE
        jne .no_close
        dec eax
.no_close:
        jz .grouped
        cmp [tok], K_EOF
        je .no
        cmp [tok], K_LF                 ; LF name is the value of a place
        je .past
        cmp [tok], K_MI
        je .past
        cmp [tok], K_NAME
        jne .step
        push rax
        call names_structure
        pop rax
        je .no
        jmp .step
.past:  push qword [tok]
        push rax
        call peek_next
        pop rax
        pop rcx
        jz .no
        cmp ecx, K_MI
        jne .step
        push rax
        call gives_structure
        pop rax
        je .no
.step:
        dec [peek_left]
        jz .no
        call next_token
        test eax, eax
        jmp .inside
.grouped:
        mov [composed], 1
        jmp .whole
.simple:
        cmp [tok], K_NAME
        jne .whole
        cmp [composed], 0
        jne .whole
        call names_structure
        je .no
.whole:
        mov r8, [tok_ptr]
        mov ecx, [tok_len]
        xor eax, eax
        cmp [composed], 0
        cmovne r8, rax
        mov [last_at], r8
        mov [last_len], ecx
        cmp [operands], 0
        jne .counted
        mov [first_at], r8
        mov [first_len], ecx
.counted:
        inc [operands]
        call peek_next
        jz .no
        mov eax, [tok]
        cmp eax, K_JO
        je .no
        cmp eax, K_OJ
        je .no
        cmp eax, K_BO
        jne .end
        mov r8, [tok_ptr]
        mov [last_bo], r8
        call peek_next
        jz .no
        jmp .operand
.end:   xor eax, eax
        cmp [operands], 2
        setae al
        ret
.no:    xor eax, eax
        ret

; The word is a variable with a structure, or a function that returns one: zero flag set. Those are not looked at,
; because the order of a product of matrices counts.
names_structure:
        call find_var
        test rax, rax
        jz .no
        cmp dword [rax+V_TYPE], 0FFh
        jbe .no
        cmp eax, eax
        ret
.no:    or eax, 1
        ret
gives_structure:
        call find_func
        test rax, rax
        jz names_structure.no
        cmp dword [rax+F_RET], 0FFh
        jbe names_structure.no
        cmp eax, eax
        ret

; r8, ecx = a text of the source (r8 may be 0): zero flag set if it is a factor of the term just looked at.
; eax = 1 if it is the first one, 2 if it is the last one
is_factor:
        test r8, r8
        jz .no
        mov r9, [first_at]
        mov edx, [first_len]
        call .same
        mov eax, 1
        je .end
        mov r9, [last_at]
        mov edx, [last_len]
        call .same
        mov eax, 2
.end:   ret
.no:    or eax, 1
        ret
.same:  test r9, r9
        jz .no
        cmp ecx, edx
        jne .end
        push rsi
        push rdi
        push rcx
        mov rsi, r8
        mov rdi, r9
        repe cmpsb
        pop rcx
        pop rdi
        pop rsi
        ret

; At the first word of a term: eax = how many terms from here share a factor (0 if it is not worth it), which is
; left in [factor_at] and [factor_len]
find_factor:
        xor eax, eax
        cmp [finding], 0
        jne .end
        cmp [tok], K_NAME
        je .look
        cmp [tok], K_NUM
        je .look
.end:   ret
.look:  mov [peek_left], LOOK_AHEAD
        call peek_start
        mov [run_first], 0
        mov [run_last], 0
        call scan_term
        test eax, eax
        jz .done
        mov rax, [first_at]
        mov [try_first], rax
        mov eax, [first_len]
        mov [try_first_len], eax
        mov rax, [last_at]
        mov [try_last], rax
        mov eax, [last_len]
        mov [try_last_len], eax
        mov [terms_seen], 1
        inc [run_first]
        inc [run_last]
.term:  cmp [tok], K_BJ
        je .next
        cmp [tok], K_JB
        jne .done
.next:  call peek_next
        jz .done
        call scan_term
        test eax, eax
        jz .done
        mov r8, [try_first]
        mov ecx, [try_first_len]
        call is_factor
        jne .other
        mov eax, [terms_seen]           ; only without gaps
        cmp eax, [run_first]
        jne .other
        inc [run_first]
.other: mov r8, [try_last]
        mov ecx, [try_last_len]
        call is_factor
        jne .seen
        mov eax, [terms_seen]
        cmp eax, [run_last]
        jne .seen
        inc [run_last]
.seen:  inc [terms_seen]
        mov eax, [terms_seen]
        cmp eax, [run_first]
        je .term
        cmp eax, [run_last]
        je .term
.done:  call peek_end
        mov eax, [run_first]
        mov r8, [try_first]
        mov ecx, [try_first_len]
        cmp eax, [run_last]
        jae .chosen
        mov eax, [run_last]
        mov r8, [try_last]
        mov ecx, [try_last_len]
.chosen:
        mov [factor_at], r8
        mov [factor_len], ecx
        cmp eax, 2
        jae .end
        xor eax, eax
        ret

; Compiles the term at the current word without its relation. ecx = 1 if it is the first factor, 2 if it is the
; last one, whose BO is at rdx
rest_of_term:
        cmp ecx, 1
        jne .last
        call next_token
        call next_token
        call product
        jmp .check
.last:  push [stop_at]
        mov [stop_at], rdx
        call product
        pop [stop_at]
        push rax
        call next_token
        call next_token
        pop rax
.check: require_number
        ret

load_from_text:                         ; rdx = a name or number in the source, already compiled once: loads it
        push rsi
        mov rsi, rdx
        sub rsp, (token_end - token_state + 7) and -8
        mov [rsp], rsi
        push rsi
        push rdi
        lea rdi, [rsp+16]
        lea rsi, [token_state]
        mov ecx, token_end - token_state
        rep movsb
        pop rdi
        pop rsi
        call next_token
        call value
        push rsi
        push rdi
        lea rsi, [rsp+16]
        lea rdi, [token_state]
        mov ecx, token_end - token_state
        rep movsb
        pop rdi
        pop rsi
        add rsp, (token_end - token_state + 7) and -8
        pop rsi
        require_number
        ret

; A term of a sum, or several with a relation in common -> eax = type
term:   call find_factor
        test eax, eax
        jz product
        push rbx
        push r13
        push r14
        push r15
        mov ebx, eax                    ; terms left
        mov r13, [factor_at]
        mov r14d, [factor_len]
        xor r15d, r15d                  ; type: 5 as soon as there is a decimal, and 1 otherwise
        call .one
.next:  dec ebx
        jz .apply
        mov ecx, [tok]
        push rcx
        mov ecx, [tok_line]
        push rcx
        call next_token
        call emit_push
        push rdi
        call .one
        pop rcx
        call join_operands
        pop rcx
        pop rdx
        call emit_sum
        jmp .next
.apply: call emit_push
        push rdi
        mov rdx, r13
        call load_from_text
        or r15d, eax
        pop rcx
        call join_operands
        mov ecx, [prev_line]
        call emit_product
        mov [value_now], 0
        mov [cost_now], COST_PRODUCT
        mov eax, r15d
        pop r15
        pop r14
        pop r13
        pop rbx
        ret
.one:   mov [peek_left], LOOK_AHEAD
        call peek_start
        call scan_term
        call peek_end
        mov r8, r13
        mov ecx, r14d
        call is_factor
        mov ecx, eax
        mov rdx, [last_bo]
        call rest_of_term
        or r15d, eax
        ret

; ---------------------------------------------------------------- loops

; At the first word after Z name: is it the same name, BJ or JB, one product and A? rbx = the variable
; -> rax = its record, or 0
accumulation:
        xor eax, eax
        cmp [loop_id], 0
        je .none
        cmp dword [rbx+V_TYPE], T_INT
        jne .none
        cmp [tok], K_NAME
        jne .none
        call find_var
        cmp rax, rbx
        mov eax, 0
        jne .none
        mov [peek_left], LOOK_AHEAD
        mov rax, [tok_ptr]
        push rax
        call peek_start
        call peek_next
        cmp [tok], K_BJ
        je .sum
        cmp [tok], K_JB
        jne .no
.sum:   call peek_next
        call scan_term
        test eax, eax
        jz .no
        cmp [tok], K_A
        jne .no
        call peek_end
        mov eax, [records_seen]
        inc [records_seen]
        shl rax, 6                      ; R_SIZE
        add rax, [records]
        pop rcx
        mov rdx, rbx                    ; in every pass: hidden variables of outer loops move the ones born later
        sub rdx, [vars]
        mov [rax+R_VAR], edx
        cmp [finding], 0
        je .none
        cmp [bounding], 0               ; it was decided before
        jne .none
        mov [rax+R_NAME], rcx
        mov ecx, [loop_id]
        mov [rax+R_LOOP], ecx
        mov dword [rax+R_PICK], 0
        mov rcx, [last_bo]
        mov [rax+R_BO], rcx
        push rax
        mov rdx, [first_at]
        mov [rax+R_TEXT1], rdx
        mov ecx, [first_len]
        call .factor
        mov ecx, eax
        mov rax, [rsp]
        mov [rax+R_FIRST], ecx
        mov rdx, [last_at]
        mov [rax+R_TEXT2], rdx
        mov ecx, [last_len]
        call .factor
        mov ecx, eax
        pop rax
        mov [rax+R_LAST], ecx
.none:  ret
.no:    call peek_end
        pop rcx
        xor eax, eax
        ret
.factor:                                ; rdx, ecx = text -> eax = its variable, IS_NUMBER or NOT_SIMPLE
        mov eax, NOT_SIMPLE
        test rdx, rdx
        jz .known
        mov eax, IS_NUMBER
        cmp byte [rdx], '9'
        jbe .known
        push qword [tok_ptr]
        mov eax, [tok_len]
        push rax
        mov [tok_ptr], rdx
        mov [tok_len], ecx
        call find_var
        pop rcx
        mov [tok_len], ecx
        pop [tok_ptr]
        test rax, rax
        jz .unknown                     ; the mistake is told when it is compiled
        sub rax, [vars]
        ret
.unknown:
        mov eax, NOT_SIMPLE
.known: ret

; rax = record of an accumulation that waits, at the word after Z name: the hidden variable adds what the relation
; multiplies
s_held: push rbx
        push r13
        mov r13, rax
        call next_token
        mov eax, [tok]
        push rax
        mov eax, [tok_line]
        push rax
        call next_token
        mov [let_code], rdi
        mov ebx, [r13+R_HELD]
        cmp [bounding], 0
        je .hidden
        mov ebx, [r13+R_VAR]            ; the hidden variable does not exist yet: the accumulator in its place
        add rbx, [vars]
        mov [write_kind], ACCUMULATOR
        mov qword [rbx+V_MAG], 0
        mov eax, [nrefs]
        mov [let_refs], eax
        mov rax, rbx
        call note_read
        jmp .held
.hidden:
        add rbx, [vars]
.held:  call .load
        call emit_push
        push rdi
        mov ecx, [r13+R_PICK]
        mov rdx, [r13+R_BO]
        call rest_of_term
        pop rcx
        call join_operands
        pop rcx
        pop rdx
        call emit_sum
        mov [value_now], 0
        mov rax, rbx
        call store_variable
        pop r13
        pop rbx
        ret
.load:  mov rax, rbx                    ; the variable in rbx
        call count_use
        mov edx, [rax+V_SLOT]
        mov eax, [rax+V_REG]
        jmp emit_load_from

; Before a loop: its hidden variables start at 0
loop_start:
        cmp [finding], 0
        jne .end
        push rbx
        push r13
        xor r13d, r13d
.next:  cmp r13d, [nrecords]
        jae .done
        mov ebx, r13d
        inc r13d
        shl rbx, 6
        add rbx, [records]
        mov eax, [rbx+R_LOOP]
        cmp eax, [loop_id]
        jne .next
        cmp dword [rbx+R_PICK], 0
        je .next
        xor r8d, r8d
        xor r9d, r9d
        call add_named_var
        mov dword [rax+V_TYPE], T_INT
        push rax
        sub rax, [vars]
        mov [rbx+R_HELD], eax
        mov ecx, 1
        xor edx, edx
        call emit_load
        mov [value_now], 0
        pop rax
        call store_variable
        jmp .next
.done:  pop r13
        pop rbx
.end:   ret

; After a loop: the relations are applied. While finding, decides instead which sentences of the loop can wait;
; r8d, r9d, r10d = variables, reads and writes there were before it
loop_end:
        push rbx
        push r12
        push r13
        push r14
        push r15
        shl r8d, 6                      ; V_SIZE
        mov r12d, r8d
        mov r14d, r9d
        mov r15d, r10d
        xor r13d, r13d
.next:  mov eax, [nrecords]
        cmp [finding], 0
        je .limit
        mov eax, [records_seen]
.limit: cmp r13d, eax
        jae .done
        mov ebx, r13d
        inc r13d
        shl rbx, 6
        add rbx, [records]
        mov eax, [rbx+R_LOOP]
        cmp eax, [loop_id]
        jne .next
        cmp [finding], 0
        jne .find
        cmp dword [rbx+R_PICK], 0
        je .next
        mov rdx, [rbx+R_NAME]           ; t BJ k BO held
        call load_from_text
        call emit_push
        push rdi
        push rbx
        mov ebx, [rbx+R_HELD]
        add rbx, [vars]
        call s_held.load
        pop rbx
        call emit_push
        push rdi
        mov rdx, [rbx+R_TEXT1]
        cmp dword [rbx+R_PICK], 1
        je .relation
        mov rdx, [rbx+R_TEXT2]
.relation:
        call load_from_text
        pop rcx
        call join_operands
        mov ecx, [prev_line]
        call emit_product
        pop rcx
        call join_operands
        mov ecx, [prev_line]
        mov edx, K_BJ
        call emit_sum
        mov [value_now], 0
        mov eax, [rbx+R_VAR]
        add rax, [vars]
        call note_write
        call store_variable
        jmp .next

.find:  mov edx, [rbx+R_VAR]
        cmp edx, r12d                   ; it has to exist outside
        jae .next
        xor r9d, r9d                    ; sentences of this loop that add to it
        mov ecx, [records_seen]
        mov r8, [records]
.count: dec ecx
        js .counted
        mov eax, [r8+R_LOOP]
        cmp eax, [loop_id]
        jne .skip
        cmp [r8+R_VAR], edx
        jne .skip
        inc r9d
.skip:  add r8, R_SIZE
        jmp .count
.counted:
        mov r8, [refs]                  ; read and written that many times, and no more
        mov ecx, r14d
        mov r11d, [nrefs]
        call .times
        cmp eax, r9d
        jne .next
        call .writes
        cmp eax, r9d
        jne .next
        mov edx, [rbx+R_FIRST]
        call .fixed
        mov ecx, 1
        je .pick
        mov edx, [rbx+R_LAST]
        call .fixed
        mov ecx, 2
        jne .next
.pick:  mov [rbx+R_PICK], ecx
        jmp .next
.done:  pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        ret
.fixed:                                 ; edx = factor: zero flag set if the loop does not change it
        cmp edx, IS_NUMBER
        je .yes
        cmp edx, r12d                   ; NOT_SIMPLE is above every variable
        jae .no
        call .writes
        test eax, eax
.yes:   ret
.no:    or eax, 1
        ret
.writes:
        mov r8, [writes]
        mov ecx, r15d
        mov r11d, [nwrites]
.times: xor eax, eax                    ; how many times edx is in r8 from ecx to r11d
.each:  cmp ecx, r11d
        jae .yes
        cmp [r8+rcx*4], edx
        jne .other
        inc eax
.other: inc ecx
        jmp .each
