; The gate of a loop. Integers have no limit, so each operation looks whether its result still is small. Most loops
; never leave the small ones, and that can be known before they start: the innermost loops are written twice, and
; a gate chooses. The trusted copy does not look at anything; the other one is the usual one and is always right.
;
; The first pass finds what the gate has to ask. It takes for granted that every variable that enters the loop is
; at most 2^a in size, and follows the sentences with the largest size each value can have:
;   - the counter of the loop goes from its start to its end, which bounds the number of turns;
;   - an accumulator (Z t t BJ x) grows at most turns times the size of x, and starts at most at START_SIZE;
;   - any other variable has to come out with at most 2^a again, so what was granted holds in the next turn.
; If nothing passes 2^61, the loop is safe for that a. The largest one is kept. Sizes are kept in double precision
; and at least 1; the limits leave more room than its rounding.

G_POWER = 0                     ; a, or 0 if the loop has no gate
G_HIRES = 4                     ; 1 = each turn hires somebody (remeros_compilador.inc)
G_COUNT = 8                     ; the counter, by where its name was written at birth
C_LOOP  = 0                     ; accumulator of a loop
C_NAME  = 8
OTHER = 1                       ; kinds of variable: written in any way, or only accumulated
ACCUMULATOR = 2
START_POWER = 59                ; a quarter of the small numbers for the start, the rest to grow

save_place:                             ; rdx = room: the word being read
        mov [rdx], rsi
        push rsi
        push rdi
        lea rsi, [token_state]
        lea rdi, [rdx+8]
        mov ecx, token_end - token_state
        rep movsb
        pop rdi
        pop rsi
        ret
load_place:
        push rdi
        push qword [rdx]
        lea rsi, [rdx+8]
        lea rdi, [token_state]
        mov ecx, token_end - token_state
        rep movsb
        pop rsi
        pop rdi
        ret

; ---------------------------------------------------------------- sizes

mag_variable:                           ; rax = variable. Keeps everything.
        movsd xmm0, [rax+V_MAG]
        movsd [mag_now], xmm0
        ret

mag_number:
        cmp [tok_big], 0
        jne never_safe
        cvtsi2sd xmm0, [tok_val]
        andpd xmm0, dqword [without_sign]
        maxsd xmm0, [one]
        movsd [mag_now], xmm0
        ret
never_safe:
        mov [never], 1
        ret

mag_operation:                          ; edx = operator, [left_mag] and [mag_now]. Keeps rdx.
        cmp [bounding], 0
        je .end
        movsd xmm0, [left_mag]
        movsd xmm1, [mag_now]
        cmp edx, K_BO
        je .product
        cmp edx, K_JO
        je .quotient
        cmp edx, K_OJ
        je .rest
        addsd xmm0, xmm1
        jmp .set
.product:
        mulsd xmm0, xmm1
        jmp .set
.quotient:
        cmp [right_kind], 1             ; a variable divisor may be 1
        jne .set
        divsd xmm0, xmm1
        jmp .set
.rest:  minsd xmm0, xmm1
.set:   maxsd xmm0, [one]
        movsd [mag_now], xmm0
        ucomisd xmm0, [small_top]
        jb .end
        mov [unsafe], 1
.end:   ret

; Before the value of Z, rbx = variable or 0: what kind of sentence it is
bound_let:
        mov [write_kind], OTHER
        test rbx, rbx
        jz .end
        cmp dword [rbx+V_TYPE], T_INT
        jne .end
        mov rax, rbx
        sub rax, [vars]
        cmp eax, [outer_limit]
        jae .end
        cmp rbx, [counter_at]
        je .step
        shr eax, 6                      ; V_SIZE
        mov rcx, [kinds]
        cmp byte [rcx+rax], OTHER
        je .end
        call .same_name
        jne .end
        mov [peek_left], LOOK_AHEAD
        call peek_start
        call peek_next
        mov eax, [tok]
        call peek_end
        cmp eax, K_BJ
        je .adds
        cmp eax, K_JB
        jne .end
.adds:  mov [write_kind], ACCUMULATOR
        mov qword [rbx+V_MAG], 0        ; so that only what is added counts
        mov eax, [nrefs]
        mov [let_refs], eax
.end:   ret
.same_name:                             ; zero flag set if the current word is the variable in rbx
        cmp [tok], K_NAME
        jne .end
        call find_var
        cmp rax, rbx
        ret
.step:  mov [write_kind], 0             ; the counter: only its step, once in every turn
        mov eax, [depth]
        cmp eax, [loop_depth]
        jne never_safe
        call .same_name
        jne never_safe
        mov [peek_left], LOOK_AHEAD
        call peek_start
        call peek_next
        mov eax, K_BJ
        mov ecx, K_JB
        cmp [counter_way], 1
        cmovne eax, ecx
        cmp [tok], eax
        jne .no
        call peek_next
        cmp [tok], K_NUM
        jne .no
        cmp [tok_big], 0
        jne .no
        mov rax, [tok_val]
        cmp rax, 1
        jl .no
        je .size
        cmp [counter_way], 0            ; G i has to stop exactly at 0
        je .no
.size:  cvtsi2sd xmm0, rax
        movsd [step], xmm0
        ucomisd xmm0, [granted]
        jbe .fits
        mov [unsafe], 1
.fits:  call peek_next
        cmp [tok], K_A
        jne .no
        jmp peek_end
.no:    call peek_end
        jmp never_safe

; rax = integer variable that takes a value of size [mag_now]. Keeps rax.
bound_store:
        movsd xmm0, [mag_now]
        mov rcx, rax
        sub rcx, [vars]
        cmp ecx, [outer_limit]
        jae .inner
        mov edx, ecx
        shr ecx, 6
        add rcx, [kinds]
        cmp [write_kind], OTHER
        je .other
        cmp [write_kind], ACCUMULATOR
        jne .end
        mov r8d, [let_refs]             ; it reads itself once, or it does not only add
        mov r9, [refs]
        xor r10d, r10d
.read:  cmp r8d, [nrefs]
        jae .reads
        cmp [r9+r8*4], edx
        jne .next
        inc r10d
.next:  inc r8d
        jmp .read
.reads: movsd xmm1, [small_top]
        movsd [rax+V_MAG], xmm1
        cmp r10d, 1
        jne .mixed
        mov byte [rcx], ACCUMULATOR
        addsd xmm0, [rax+V_ACC]
        movsd [rax+V_ACC], xmm0
        ret
.mixed: mov byte [rcx], OTHER
        mov [unsafe], 1
        ret
.other: cmp byte [rcx], ACCUMULATOR
        je .mixed
        mov byte [rcx], OTHER
        ucomisd xmm0, [granted]
        jbe .end
        mov [unsafe], 1
.end:   ret
.inner: maxsd xmm0, [rax+V_MAG]
        movsd [rax+V_MAG], xmm0
        ret

; ---------------------------------------------------------------- first pass

; After an innermost loop. r8d, r9d, r10d = variables, reads and writes before it; r12 = place of its G
find_gate:
        mov eax, [nloops]
        cmp eax, [loop_id]
        jne .out
        mov eax, r8d
        shl eax, 6                      ; V_SIZE
        mov [outer_limit], eax
        push rbx
        push r13
        push r14
        mov r13d, r8d                   ; variables outside
        mov r14d, r10d                  ; writes start here
        mov [trial_code], rdi
        mov [trial_source], rsi
        push rsi
        push rdi
        lea rsi, [state]
        lea rdi, [state_trial]
        mov ecx, state_end - state
        rep movsb
        mov rdi, [kinds]
        mov ecx, r13d
        xor eax, eax
        rep stosb
        pop rdi
        pop rsi
        mov [never], 0
        call find_counter
        mov [step], 0
        mov ebx, 1                      ; first look: only to know the kinds of the variables and the step
        call .try
        cmp [never], 0
        jne .end
        mov ebx, START_POWER
.power: call .try
        cmp [never], 0
        jne .end
        cmp [unsafe], 0
        je .found
        dec ebx
        jnz .power
        jmp .end
.found: mov eax, [loop_id]
        shl rax, 4
        add rax, [gates]
        mov [rax+G_POWER], ebx
        mov rcx, [counter_at]
        test rcx, rcx
        jz .no_counter
        mov rcx, [rcx+V_NAME]
.no_counter:
        mov [rax+G_COUNT], rcx
        xor ecx, ecx
        mov r8, [vars]
.keep:  cmp ecx, r13d
        jae .kept
        mov rax, [kinds]
        cmp byte [rax+rcx], ACCUMULATOR
        jne .skip
        mov eax, [naccs]
        inc [naccs]
        shl rax, 4
        add rax, [accs]
        mov edx, [loop_id]
        mov [rax+C_LOOP], edx
        mov rdx, [r8+V_NAME]
        mov [rax+C_NAME], rdx
.skip:  add r8, V_SIZE
        inc ecx
        jmp .keep
.kept:  call .restore
        call find_rests
.end:   call .restore
        call forget
        pop r14
        pop r13
        pop rbx
.out:   ret

.restore:
        lea rsi, [state_trial]
        lea rdi, [state]
        mov ecx, state_end - state
        rep movsb
        mov rdi, [trial_code]
        mov rsi, [trial_source]
        mov [cmp_end], 0
        mov [load_end], 0
        ret

.try:                                   ; ebx = power
        call .restore
        mov rdx, r12
        call load_place
        mov [unsafe], 0
        mov eax, [r12+56]
        mov [records_seen], eax
        lea eax, [rbx+1023]
        shl rax, 52
        mov [granted], rax
        xor ecx, ecx
        mov r8, [vars]
.grant: cmp ecx, r13d
        jae .granted
        mov qword [r8+V_ACC], 0
        mov rdx, [granted]
        mov rax, [kinds]
        cmp byte [rax+rcx], ACCUMULATOR
        cmove rdx, [small_top]
        mov [r8+V_MAG], rdx
        add r8, V_SIZE
        inc ecx
        jmp .grant
.granted:
        mov rax, [counter_at]
        test rax, rax
        jz .follow
        call largest_count
        cmp [counter_way], 0
        je .ends
        addsd xmm0, [step]              ; its last step goes beyond the end
.ends:  maxsd xmm0, [one]
        movsd [rax+V_MAG], xmm0
        movsd xmm0, [counter_end]
        ucomisd xmm0, [granted]
        jbe .follow
        mov [unsafe], 1
.follow:
        mov eax, [depth]
        inc eax
        mov [loop_depth], eax
        mov [bounding], 1
        call loop_condition
        call inner_block
        mov [bounding], 0
        call largest_count              ; turns
        cmp [counter_way], -1
        jne .turns
        addsd xmm0, xmm0
.turns: addsd xmm0, [one]
        xor ecx, ecx
        mov r8, [vars]
.grown: cmp ecx, r13d
        jae .tried
        mov rax, [kinds]
        cmp byte [rax+rcx], ACCUMULATOR
        jne .other
        cmp [counter_at], 0
        je never_safe
        movsd xmm1, [r8+V_ACC]
        mulsd xmm1, xmm0
        ucomisd xmm1, [growth]
        jbe .other
        mov [unsafe], 1
.other: add r8, V_SIZE
        inc ecx
        jmp .grown
.tried: ret

; xmm0 = largest value of the counter inside the loop: it starts at 0 or more, so going up it is the end if known
largest_count:
        movsd xmm0, [granted]
        cmp [counter_way], 1
        jne .end
        movsd xmm1, [counter_end]
        ucomisd xmm1, [one]
        jb .end
        movsd xmm0, xmm1
.end:   ret

; Is the condition of the loop at r12  G i , or  G i <comparison> n  with n fixed? r13d = variables outside, r14d =
; writes before the loop. -> [counter_at] or 0, [counter_way] = 0 (down to zero), 1 (up) or -1 (down)
find_counter:
        mov [counter_at], 0
        mov [counter_way], 0
        mov [counter_end], 0
        mov rdx, r12
        call load_place
        call next_token
        call .outer
        jne .no
        push rax
        call next_token
        cmp [tok], K_CMP
        jne .last
        mov rax, [tok_val]
        mov ecx, 1
        cmp eax, 0Ch                    ; H<
        je .way
        cmp eax, 0Eh                    ; H<=
        je .way
        mov ecx, -1
        cmp eax, 0Fh                    ; H>
        je .way
        cmp eax, 0Dh                    ; H>=
        jne .drop
.way:   mov [counter_way], ecx
        call next_token
        cmp [tok], K_NUM
        jne .name
        cmp [tok_big], 0
        jne .drop
        cvtsi2sd xmm0, [tok_val]
        andpd xmm0, dqword [without_sign]
        movsd [counter_end], xmm0
        jmp .ended
.name:  call .outer
        jne .drop
        call .written
        test ecx, ecx
        jnz .drop
.ended: call next_token
.last:  mov eax, [tok]                  ; and nothing else in the condition
        cmp eax, K_TAA
        je .whole
        sub eax, K_FIRST
        cmp eax, K_LAST - K_FIRST
        ja .drop
.whole: mov rax, [rsp]
        call .written
        pop rax
        cmp ecx, 1
        jne .no
        mov [counter_at], rax
.no:    ret
.drop:  pop rax
        ret
.outer:                                 ; zero flag set if the word is an integer variable from outside -> rax
        cmp [tok], K_NAME
        jne .no
        call find_var
        test rax, rax
        jz .none
        mov rcx, rax
        sub rcx, [vars]
        cmp ecx, [outer_limit]
        jae .none
        cmp dword [rax+V_TYPE], T_INT
        ret
.none:  or ecx, 1
        ret
.written:                               ; rax = variable -> ecx = times the loop writes it
        mov rdx, rax
        sub rdx, [vars]
        mov r8, [writes]
        mov r9d, r14d
        xor ecx, ecx
.each:  cmp r9d, [nwrites]
        jae .no
        cmp [r8+r9*4], edx
        jne .another
        inc ecx
.another:
        inc r9d
        jmp .each

; ---------------------------------------------------------------- the two copies

; At G, r12 = its place. The trusted copy asks its condition at the end of each turn, so a turn has one jump:
;       jmp gate / turn: sentences, condition, if so jump to turn / jmp end
;       gate: questions, condition, jmp turn / the usual loop / end:
gated_loop:
        push rbx
        push r13
        push r14
        push r15
        mov eax, [nloops]
        push rax
        mov eax, [records_seen]
        push rax
        mov r13d, [nrefs]
        mov r14d, [nwrites]
        xor ecx, ecx
        call emit_jump
        mov ebx, ecx                    ; chain to the gate
        inc [loops]
        mov [trusted], 1
        call walks_born
        mov [comma_end], 0
        mov [comma_slot], 0
        call comma_loop                 ; several turns at once, if it only looks for something
        push [comma_head]
        cmp [comma_head], 0
        je .align
        mov ecx, [comma_turn]
        call emit_jump
        mov [comma_turn], ecx
.align: mov rax, rdi                    ; the turn starts a block of 32 bytes; nothing passes through here
        sub rax, [code]
        add eax, BASE_SIZE
        test al, 31
        jz .aligned
        emit 0CCh
        jmp .align
.aligned:
        mov ecx, [comma_turn]
        call patch
        mov rdx, r12
        call load_place
        mov r15, rdi
        call loop_condition             ; only to go past it
        mov rdi, r15
        call drop_sites
        mov [cmp_end], 0
        mov [load_end], 0
        call forget
        call inner_block
        mov rdx, r12
        call load_place
        call loop_condition
        pop rax
        test rax, rax
        jz .plain
        push rax                        ; the next turn, unless d reached the door of the ones with commas
        mov ecx, [comma_end]
        call emit_jump_no
        mov [comma_end], ecx
        call comma_door
        mov rax, r15
        pop r15
        jmp .again
.plain: call emit_jump_yes
        mov rax, r15
.again:
        sub rax, rdi
        mov [rdi-4], eax
        mov ecx, [comma_end]
        cmp r15, [comma_head]
        jne .leave
        emit 0E9h                       ; d is at the door
        mov rax, r15
        sub rax, rdi
        sub eax, 4
        emit_d eax
        jmp .left
.leave: call emit_jump
.left:  push rcx                        ; chain to the end
        mov ecx, ebx
        call patch
        call emit_questions
        call walks_start
        mov ebx, ecx                    ; chain to the usual loop
        mov rdx, r12
        call load_place
        call loop_condition
        xor ecx, ecx
        call emit_jump_no
        push rcx
        xor eax, eax
        call comma_start
        emit 0E9h
        mov rax, r15
        sub rax, rdi
        sub eax, 4
        emit_d eax
        mov [trusted], 0
        mov [walk_counter], 0
        dec [loops]
        mov ecx, ebx
        call patch
        mov eax, [rsp+16]
        mov [records_seen], eax
        mov eax, [rsp+24]
        mov [nloops], eax
        mov rdx, r12
        call load_place
        call while_loop
        pop rcx
        call patch
        pop rcx
        call patch
        add rsp, 16
        pop r15
        pop r14
        pop r13
        pop rbx
        ret

; One question for each integer from outside that the loop uses, read from r13d and written from r14d on
; -> ecx = chain of the jumps taken when one is too large
emit_questions:
        push rbx
        push r15
        inc [gate_mark]
        mov eax, [nvars]
        shl eax, 6
        mov [outer_limit], eax
        xor r15d, r15d
        mov ebx, r13d
.read:  cmp ebx, [nrefs]
        jae .reads
        mov rax, [refs]
        mov eax, [rax+rbx*4]
        call .ask
        inc ebx
        jmp .read
.reads: mov ebx, r14d
.write: cmp ebx, [nwrites]
        jae .end
        mov rax, [writes]
        mov eax, [rax+rbx*4]
        call .ask
        inc ebx
        jmp .write
.end:   mov ecx, r15d
        pop r15
        pop rbx
        ret
.ask:   cmp eax, [outer_limit]
        jae .no
        add rax, [vars]
        cmp dword [rax+V_TYPE], T_INT
        jne .no
        mov rcx, [gate_mark]            ; once each
        cmp [rax+V_MAG], rcx
        je .no
        mov [rax+V_MAG], rcx
        push rbx
        mov r8d, [loop_id]
        mov rdx, r8
        shl rdx, 4
        add rdx, [gates]
        mov ecx, [rdx+G_POWER]
        mov r9, [rax+V_NAME]
        xor ebx, ebx
        cmp r9, [rdx+G_COUNT]
        sete bl                         ; 1 = the counter, which cannot start below zero
        mov r10d, [naccs]
        mov r11, [accs]
.acc:   dec r10d
        js .power
        cmp [r11+C_LOOP], r8d
        jne .next
        cmp [r11+C_NAME], r9
        jne .next
        mov ecx, START_POWER
.next:  add r11, 16
        jmp .acc
.power: add ecx, 2                      ; small numbers are kept times 4
        mov edx, 1
        shl rdx, cl
        push rdx
        call count_use
        mov edx, [rax+V_SLOT]
        mov eax, [rax+V_REG]
        call emit_load_from
        emit 0A8h, 01h, 0Fh, 85h        ; test al,1 / jnz
        mov ecx, r15d
        call emit_link
        mov r15d, ecx
        pop rdx
        emit 48h, 0B9h                  ; mov rcx,size
        mov [rdi], rdx
        add rdi, 8
        test ebx, ebx
        jnz .compare
        emit 48h, 01h, 0C8h             ; add rax,rcx : from -size to size is from 0 to twice the size
        emit 48h, 01h, 0C9h             ; add rcx,rcx
.compare:
        emit 48h, 39h, 0C8h, 0Fh, 87h   ; cmp rax,rcx / ja
        mov ecx, r15d
        call emit_link
        mov r15d, ecx
        pop rbx
.no:    ret

; ---------------------------------------------------------------- shorter code

; rcx = where the code of a value starts: if all of it is taking a variable from its register, eax = that register
bare_register:
        xor eax, eax
        lea rdx, [rcx+3]
        cmp rdx, rdi
        jne .end
        cmp byte [rcx+1], 89h
        jne .end
        movzx edx, byte [rcx+2]         ; mov rax,reg : 48 or 4C, 89, 11 reg 000
        mov r8d, edx
        and edx, 0C7h
        cmp edx, 0C0h
        jne .end
        shr r8d, 3
        and r8d, 7
        movzx edx, byte [rcx]
        cmp edx, 48h
        je .low
        cmp edx, 4Ch
        jne .end
        or r8d, 8
.low:   mov eax, r8d
.end:   ret

; Like emit_alu, with register eax in the place of rax
emit_alu_on:
        mov r9d, eax
        mov r10d, eax
        shr r10d, 3
        and r9d, 7
        mov rdx, [right_val]
        cmp [right_kind], 1
        je .number
        cmp [right_kind], 0
        je .memory
        cmp [right_kind], 4
        jne .register
        mov edx, 1
.register:
        mov eax, edx
        shr eax, 3
        shl eax, 2
        or eax, r10d
        or al, 48h
        and dl, 7
        shl dl, 3
        or dl, r9b
        or dl, 0C0h
        emit al, r8b, dl
        ret
.memory:
        mov eax, r10d
        shl eax, 2
        or al, 48h
        add r8b, 2
        shl r9b, 3
        or r9b, 83h
        emit al, r8b, r9b
        emit_d edx
        ret
.number:
        mov eax, r10d
        or al, 48h
        and r8b, 38h
        or r8b, r9b
        or r8b, 0C0h
        movsx ecx, dl
        cmp ecx, edx
        jne .long
        emit al, 83h, r8b, dl
        ret
.long:  emit al, 81h, r8b
        emit_d edx
        ret

; Z t t BJ x in a trusted loop, with t in register eax: done in the register itself. Carry flag set if it was not.
store_in_place:
        mov rcx, [let_code]
        lea rdx, [rcx+3]
        cmp [alu_start], rdx
        jne .no
        cmp [alu_end], rdi
        jne .no
        cmp [alu_op], 39h
        je .no
        push rax
        push rdi
        mov rdi, rdx
        call bare_register
        pop rdi
        pop rdx
        cmp eax, edx
        jne .no
        mov rdi, [let_code]
        mov r8d, [alu_op]
        mov rcx, [alu_val]
        mov [right_val], rcx
        mov ecx, [alu_kind]
        mov [right_kind], ecx
        push rax
        call emit_alu_on
        pop rax
        mov [flags_of], eax
        mov [flags_end], rdi
        mov [load_end], 0
        mov [alu_end], 0
        clc
        ret
.no:    stc
        ret
