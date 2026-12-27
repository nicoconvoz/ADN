; The remainder that walks, an idea of Nicolas Astorga: 53 is 7 x 7 + 4, so the sevens that fit do not matter, only what
; is left. In a loop the numbers move at an even pace: x OJ d is not worked out again in each turn, what is left walks.
; It adds what x moves in one step, and when it reaches d, takes one d away. One rule for x OJ 7 H== 0 and for the
; value of x OJ 1000003.
;
; It is done in the trusted copy of a loop with a counter (puerta.inc), where x OJ d is worked out in every turn, d is
; a number that is not a power of two (those are only bits), and x only adds, subtracts and multiplies numbers, variables
; that the loop does not write and the counter, which is never multiplied by itself. So x moves always the same.
;
; What walks is from 0 to d-1. The one of OJ has the sign of x, so before the loop the gate asks that x is not negative
; at the start nor at the end; as it moves evenly, it is not in between either. To compare with 0 it makes no difference.
;
; The first pass finds them; the other two write them.

W_LOOP  = 0
W_D     = 4                     ; d, times 4
W_ZERO  = 8                     ; 1 = only compared with 0
W_REST  = 12                    ; hidden variables: what is left, and what it moves in each turn
W_MOVE  = 16
W_STEP  = 20                    ; of the counter, times 4 and with its sign
W_TEXT  = 24                    ; first word of x, its OJ and its d in the source
W_OJ    = 32
W_END   = 40
W_PLACE = 48                    ; to read x again
W_BARE  = 104                   ; 1 = the loop is G i, which ends at 0
W_AFTER = 108                   ; 1 = it is used after the counter moves, so it goes one step past the end
W_SIZE  = 128
WALK_PLACES = 6                 ; as many as registers

; ---------------------------------------------------------------- first pass

; After a gate was found: the remainders of the loop at r12. r13d = variables outside, r14d = writes before the loop
find_rests:
        cmp [counter_at], 0
        je .out
        cvttsd2si rax, [step]
        shl rax, 2
        jz .out
        mov rcx, rax
        sar rcx, 31
        jnz .out
        push rbx
        push r15
        mov rdx, r12
        call load_place
        xor ebx, ebx                    ; blocks open
        mov r15d, 1                     ; 1 = what is here is worked out in every turn
        mov [rest_prev], 0
        mov [rest_prev2], 0
        mov [rest_after], 0
        call .advance
.word:  mov eax, [tok]
        cmp eax, K_EOF
        je .end
        cmp eax, K_S
        je .opens
        cmp eax, K_U
        je .opens
        cmp eax, K_T
        je .sometimes
        cmp eax, K_X
        je .sometimes
        cmp eax, K_TAA
        je .closes
        cmp eax, K_A
        jne .no_end
        cmp [rest_after], 2
        jne .next
        mov [rest_after], 1
        jmp .next
.no_end:
        test r15d, r15d
        jz .next
        cmp eax, K_NAME
        je .may
        cmp eax, K_NUM
        je .may
        cmp eax, K_OPEN
        jne .next
.may:   cmp eax, K_NAME
        jne .may_start
        cmp [rest_prev], K_Z
        jne .may_start
        call find_var
        cmp rax, [counter_at]
        jne .next
        mov [rest_after], 2             ; from the end of this sentence on
        jmp .next
.may_start:
        call .starts
        jne .next
        call .try
.next:  call .advance
        jmp .word
.opens: test ebx, ebx
        jnz .inner
        mov r15d, 1
.inner: inc ebx
        jmp .next
.sometimes:
        xor r15d, r15d
        jmp .next
.closes:
        dec ebx
        js .end
        jnz .next
        mov r15d, 1
        jmp .next
.end:   pop r15
        pop rbx
.out:   ret

.advance:
        mov eax, [rest_prev]
        mov [rest_prev2], eax
        mov eax, [tok]
        mov [rest_prev], eax
        jmp next_token

.starts:                                ; zero flag set if a term can start at this word
        mov eax, [rest_prev]
        cmp eax, K_NAME
        je .after_name
        cmp eax, K_BJ
        je .yes
        cmp eax, K_JB
        je .yes
        cmp eax, K_CMP
        je .yes
        cmp eax, K_C
        je .yes
        cmp eax, K_NQ
        je .yes
        cmp eax, K_P
        je .yes
        cmp eax, K_OPEN
        je .yes
        cmp eax, K_COMMA
        je .yes
        cmp eax, K_V
        je .yes
        cmp eax, K_S
        je .yes
        cmp eax, K_U
.yes:   ret
.after_name:                            ; Z name x
        cmp [rest_prev2], K_Z
        ret

.try:                                   ; one that starts here is noted; stays at the same word
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .term
        cmp eax, 1
        jne .back
        cmp [tok], K_OJ
        jne .back
        mov r8, [tok_ptr]
        push r8
        call next_token
        pop r8
        cmp [tok], K_NUM
        jne .back
        cmp [tok_big], 0
        jne .back
        mov rcx, [tok_val]
        cmp rcx, 3
        jl .back
        cmp rcx, 1FFFFFFFh              ; times 4 it is still a number of 32 bits
        ja .back
        lea rdx, [rcx-1]
        test rdx, rcx
        jz .back
        mov eax, [nwalks]
        inc [nwalks]
        shl rax, 7                      ; W_SIZE
        add rax, [walks]
        shl ecx, 2
        mov [rax+W_D], ecx
        mov [rax+W_OJ], r8
        mov rcx, [tok_ptr]
        mov [rax+W_END], rcx
        mov ecx, [loop_id]
        mov [rax+W_LOOP], ecx
        mov dword [rax+W_ZERO], 0
        cvttsd2si rcx, [step]
        shl ecx, 2
        cmp [counter_way], 1
        je .goes_up
        neg ecx
.goes_up:
        mov [rax+W_STEP], ecx
        xor ecx, ecx
        cmp [counter_way], 0
        sete cl
        mov [rax+W_BARE], ecx
        mov ecx, [rest_after]
        mov [rax+W_AFTER], ecx
        push rax
        call next_token
        call .only_zero
        pop rax
        jne .value
        mov dword [rax+W_ZERO], 1
.value: push rax
        lea rdx, [rsp+8]
        call load_place
        pop rax
        mov rcx, [tok_ptr]
        mov [rax+W_TEXT], rcx
        lea rdx, [rax+W_PLACE]
        call save_place
.back:  mov rdx, rsp
        call load_place
        add rsp, 64
        ret

.only_zero:                             ; at the word after d: zero flag set if it is only compared with 0
        cmp [rest_prev], K_BJ
        je .no
        cmp [rest_prev], K_JB
        je .no
        cmp [rest_prev], K_CMP
        je .no
        cmp [rest_prev], K_P            ; it may have a value before
        je .no
        cmp [tok], K_P
        je .different
        cmp [tok], K_CMP
        jne .no
        cmp [tok_val], CC_E
        jne .no
.different:
        call next_token
        cmp [tok], K_NUM
        jne .no
        cmp [tok_val], 0
        jne .no
        cmp [tok_big], 0
        jne .no
        call next_token
        mov eax, [tok]
        cmp eax, K_BJ
        jb .fine
        cmp eax, K_OJ
        jbe .no
.fine:  cmp eax, eax
        ret
.no:    or eax, 1
        ret

; From the current word, goes past a term up to its OJ: eax = 1 if it moves evenly with the counter, 0 if it does not
; move, 2 or more if it is anything else
.term:  call .factor
.times: cmp [tok], K_BO
        jne .done
        push rax
        call next_token
        call .factor
        pop rcx
        add eax, ecx                    ; the counter by itself is 2
        jmp .times
.done:  ret
.sum:   call .term
.more:  cmp [tok], K_BJ
        je .another
        cmp [tok], K_JB
        jne .done
.another:
        push rax
        call next_token
        call .term
        pop rcx
        cmp eax, ecx
        cmovb eax, ecx
        jmp .more
.factor:
        cmp [tok], K_NAME
        je .name
        cmp [tok], K_NUM
        je .number
        cmp [tok], K_OPEN
        jne .other
        call next_token
        call .sum
        cmp [tok], K_CLOSE
        jne .other
        jmp next_token
.number:
        cmp [tok_big], 0
        jne .other
        xor eax, eax
        jmp next_token
.name:  call find_var
        test rax, rax
        jz .other
        cmp rax, [counter_at]
        je .counter
        cmp dword [rax+V_TYPE], T_INT
        jne .other
        mov rcx, rax
        sub rcx, [vars]
        cmp ecx, [outer_limit]
        jae .other
        call find_counter.written
        test ecx, ecx
        jnz .other
        xor eax, eax
        jmp next_token
.counter:
        mov eax, 1
        jmp next_token
.other: mov eax, 1000h                  ; it does not matter where it stops
        ret

; ---------------------------------------------------------------- writing them

; Before the trusted copy: its hidden variables
walks_born:
        push rbx
        push r13
        mov [walk_counter], 0
        mov [walk_nth], 0
        xor r13d, r13d
.next:  call next_walk
        jc .end
        mov ecx, W_REST
        call .variable
        mov ecx, W_MOVE
        call .variable
        mov eax, [loop_id]
        shl rax, 4
        add rax, [gates]
        mov rcx, [rax+G_COUNT]
        mov rax, [vars]
.find:  cmp [rax+V_NAME], rcx
        je .found
        add rax, V_SIZE
        jmp .find
.found: mov [walk_counter], rax
        jmp .next
.end:   pop r13
        pop rbx
        ret
.variable:
        push rcx
        xor r8d, r8d
        xor r9d, r9d
        call add_named_var
        mov dword [rax+V_TYPE], T_INT
        mov ecx, [walk_nth]             ; two of these loops never run at the same time, so they share the places
        inc [walk_nth]
        cmp ecx, WALK_PLACES
        jae .own
        lea r8, [walk_places+rcx*8]
        cmp ecx, [walk_known]
        jb .shared
        inc [walk_known]
        mov edx, [rax+V_ORDER]
        mov [r8], edx
        mov edx, [rax+V_SLOT]
        mov [r8+4], edx
        jmp .own
.shared:
        mov edx, [r8+4]
        mov [rax+V_SLOT], edx
        mov ecx, [r8]
        mov [rax+V_ORDER], ecx
        mov r8, [regs]
        movzx ecx, byte [r8+rcx*2]
        mov [rax+V_REG], ecx
.own:   sub rax, [vars]
        pop rcx
        mov [rbx+rcx], eax
        ret

next_walk:                              ; r13d = where to look from -> rbx = the next one of this loop, or carry set
        cmp r13d, [nwalks]
        jae .none
        mov ebx, r13d
        inc r13d
        shl rbx, 7
        add rbx, [walks]
        mov eax, [rbx+W_LOOP]
        cmp eax, [loop_id]
        jne next_walk
        clc
        ret
.none:  stc
        ret

; In the trusted copy, at the first word of a term: if its remainder walks, takes it, goes past x OJ d and clears the
; carry flag
walked:
        cmp [trusted], 0
        je .no
        cmp [walk_counter], 0
        je .no
        cmp [walk_setup], 0
        jne .no
        push rbx
        push r13
        xor r13d, r13d
.next:  call next_walk
        jc .none
        mov rax, [tok_ptr]
        cmp rax, [rbx+W_TEXT]
        jne .next
.past:  cmp [tok], K_NAME               ; the gate has to ask for the variables of x too
        jne .no_name
        call find_var
        call note_read
.no_name:
        mov rax, [tok_ptr]
        cmp rax, [rbx+W_END]
        je .last
        call next_token
        jmp .past
.last:  call next_token
        mov eax, [rbx+W_REST]
        call load_hidden
        mov [value_now], 0
        mov eax, T_INT
        pop r13
        pop rbx
        clc
        ret
.none:  pop r13
        pop rbx
.no:    stc
        ret

load_hidden:                            ; eax = variable, by its distance
        add rax, [vars]
load_var:
        call count_use
        mov edx, [rax+V_SLOT]
        mov eax, [rax+V_REG]
        jmp emit_load_from
store_hidden:
        add rax, [vars]
store_var:
        call count_use
        mov ecx, [rax+V_SLOT]
        mov eax, [rax+V_REG]
        jmp emit_store_at
right_hidden:                           ; as right operand
        add rax, [vars]
        call count_use
        mov ecx, [rax+V_REG]
        mov [right_val], rcx
        mov [right_kind], 3
        test ecx, ecx
        jnz .end
        mov ecx, [rax+V_SLOT]
        mov [right_val], rcx
        mov [right_kind], 0
.end:   ret

; After the counter moves: what is left moves too
walks_step:
        push rbx
        push r13
        xor r13d, r13d
.next:  call next_walk
        jc .end
        mov eax, [rbx+W_REST]
        call load_hidden
        mov eax, [rbx+W_MOVE]
        call right_hidden
        mov r8b, 01h
        call emit_alu
        emit 48h, 89h, 0C1h             ; mov rcx,rax
        emit 48h, 81h, 0E9h             ; sub rcx,d
        mov eax, [rbx+W_D]
        emit_d eax
        emit 48h, 0Fh, 49h, 0C1h        ; cmovns rax,rcx
        mov eax, [rbx+W_REST]
        call store_hidden
        jmp .next
.end:   pop r13
        pop rbx
        ret

; At the gate, after its questions. ecx = chain to the usual loop; r12 = place of the G -> ecx
walks_start:
        cmp [walk_counter], 0
        je .out
        push rbx
        push r13
        push r14
        mov r14d, ecx
        mov [walk_setup], 1
        xor r13d, r13d
.next:  call next_walk
        jc .end
        call .value                     ; at the start
        cmp dword [rbx+W_ZERO], 0
        jne .start_known
        call .ask
.start_known:
        call .rest
        mov eax, [rbx+W_REST]
        call store_hidden

        mov rax, [walk_counter]         ; one step later
        call load_var
        emit 50h                        ; push rax
        emit 48h, 05h                   ; add rax,step
        mov eax, [rbx+W_STEP]
        emit_d eax
        mov rax, [walk_counter]
        call store_var
        call .value
        call .rest
        mov eax, [rbx+W_REST]
        call right_hidden
        mov r8b, 29h
        call emit_alu
        call .positive
        mov eax, [rbx+W_MOVE]
        call store_hidden

        cmp dword [rbx+W_ZERO], 0
        jne .restore
        call .last_count                ; at the end
        cmp dword [rbx+W_BARE], 0       ; there the last step stops at 0
        jne .there
        cmp dword [rbx+W_AFTER], 0
        je .there
        emit 48h, 05h                   ; add rax,step
        mov eax, [rbx+W_STEP]
        emit_d eax
.there:
        mov rax, [walk_counter]
        call store_var
        call .value
        emit 48h, 89h, 0C1h             ; mov rcx,rax
.restore:
        emit 58h                        ; pop rax
        mov rax, [walk_counter]
        call store_var
        cmp dword [rbx+W_ZERO], 0
        jne .next
        emit 48h, 85h, 0C9h             ; test rcx,rcx
        call .leave
        jmp .next
.end:   mov [walk_setup], 0
        call forget
        mov ecx, r14d
        pop r14
        pop r13
        pop rbx
.out:   ret

.value:                                 ; x, with the counter as it is
        call forget
        lea rdx, [rbx+W_PLACE]
        call load_place
        push [stop_at]
        mov rax, [rbx+W_OJ]
        mov [stop_at], rax
        call product
        pop [stop_at]
        jmp forget
.ask:   emit 48h, 85h, 0C0h             ; test rax,rax
.leave: emit 0Fh, 88h                   ; js to the usual loop
        mov ecx, r14d
        call emit_link
        mov r14d, ecx
        ret
.rest:  mov eax, [rbx+W_D]
        mov [right_val], rax
        mov [right_kind], 1
        mov edx, K_OJ
        call emit_divide_by
.positive:                              ; from -d+1 to d-1 -> from 0 to d-1
        emit 48h, 8Dh, 88h              ; lea rcx,[rax+d]
        mov eax, [rbx+W_D]
        emit_d eax
        emit 48h, 85h, 0C0h             ; test rax,rax
        emit 48h, 0Fh, 48h, 0C1h        ; cmovs rax,rcx
        ret
.last_count:                            ; the end of the loop
        cmp dword [rbx+W_BARE], 0
        je .written
        mov ecx, 1
        xor edx, edx
        jmp emit_load
.written:                               ; G i comparison end
        mov rdx, r12
        call load_place
        call next_token
        call next_token
        call next_token
        jmp value
