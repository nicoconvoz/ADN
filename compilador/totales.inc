; Two totals, hooked to the loop. Idea of Nicolas Astorga: integers go on one side and hundredths on the other, each with
; its own total, and they meet only at the end. In
;
;     G i H<= n   Z t t BJ <value> A   ...   TAA
;
; a loop that only adds to a decimal t does not need what it is worth until it ends. So it carries two totals in the
; processor: the integers, and the numerators over one denominator, the measure, that grows when another one shows up.
; The fraction is made and reduced once, after the loop, and not in each turn. What does not fit there, roots or very long
; numbers, is added to t in its turn, as always, so the result is exact and the same.
;
; In the program each total has four hidden places, one after the other: see rt_split_add, in calibre.inc.
SPLIT_SIZE = 32
MAX_SPLITS = 64                 ; criterion: with more totals at once, the others are added as written

; At a G: which totals can be split. Leaves them in [splits] from what it returns in eax, and stays at the G.
split_start:
        push rbx
        push r13
        push r14
        sub rsp, 64
        mov rdx, rsp
        call save_place
        mov r13d, [nsplits]
        xor ebx, ebx                    ; blocks open inside
.look:  call next_token                 ; first time: what is written as Z t t BJ, and t is a decimal
.this:  call .blocks
        jc .found
        cmp [tok], K_Z
        jne .look
        call .total
        jc .this
        call split_find
        jnc .look
        mov ecx, [nsplits]
        cmp ecx, MAX_SPLITS
        jae .look
        lea rdx, [splits]
        mov [rdx+rcx*8], r14d
        inc [nsplits]
        jmp .look
.found: mov rdx, rsp
        call load_place
        cmp r13d, [nsplits]
        je .end
        xor ebx, ebx
.check: call next_token                 ; second time: it is nowhere else, not even in the condition
.again: call .blocks
        jc .checked
        cmp [tok], K_Z
        je .sentence
        cmp [tok], K_NAME
        jne .check
        call .named
        jmp .check
.sentence:
        call .total
        jnc .check
        test r14d, r14d                 ; Z t and something else
        js .again
        call split_find
        jc .again
        mov dword [rdx], -1
        jmp .again
.named: call find_var
        test rax, rax
        jz .other
        sub rax, [vars]
        mov r14d, eax
        call split_find
        jc .other
        mov dword [rdx], -1
.other: ret
.checked:
        mov rdx, rsp
        call load_place
        mov ebx, r13d
.open:  cmp ebx, [nsplits]
        jae .end
        lea rdx, [splits]
        lea rdx, [rdx+rbx*8]
        inc ebx
        cmp dword [rdx], 0
        jl .open
        mov ecx, [next_slot]
        add [next_slot], SPLIT_SIZE
        mov [rdx+4], ecx
        emit 31h, 0C0h                  ; xor eax,eax
        emit 48h, 89h, 83h              ; mov [rbx+slot],rax
        emit_d ecx
        add ecx, 8
        emit 48h, 89h, 83h
        emit_d ecx
        add ecx, 16
        emit 48h, 89h, 83h
        emit_d ecx
        sub ecx, 8
        emit 0FFh, 0C0h                 ; inc eax
        emit 48h, 89h, 83h
        emit_d ecx
        jmp .open
.end:   add rsp, 64
        mov eax, r13d
        pop r14
        pop r13
        pop rbx
        ret

.blocks:                                ; carry set at the TAA of the loop
        mov eax, [tok]
        cmp eax, K_TAA
        je .close
        cmp eax, K_EOF
        je .close_all
        cmp eax, K_S
        je .opens
        cmp eax, K_G
        je .opens
        cmp eax, K_U
        jne .inside
.opens: inc ebx
.inside:
        clc
        ret
.close: dec ebx
        jns .inside
.close_all:
        stc
        ret

; At a Z: carry clear if it is Z t t BJ or JB, with t a decimal, and stays at the last word.
; Otherwise it stops at the first word that is not that. r14d = where t is, or -1.
.total: mov r14d, -1
        call next_token
        cmp [tok], K_NAME
        jne .no
        call find_var
        test rax, rax
        jz .no
        cmp dword [rax+V_TYPE], T_DEC
        jne .no
        sub rax, [vars]
        mov r14d, eax
        call next_token
        cmp [tok], K_NAME
        jne .no
        call find_var
        test rax, rax
        jz .no
        sub rax, [vars]
        cmp eax, r14d
        jne .no
        call next_token
        cmp [tok], K_BJ
        je .yes
        cmp [tok], K_JB
        jne .no
.yes:   clc
        ret
.no:    stc
        ret

; r14d = where a variable is -> rdx = its entry, ecx = its place; carry set if it is not split
split_find:
        mov ecx, [nsplits]
        lea rdx, [splits]
        lea rdx, [rdx+rcx*8]
.next:  sub rdx, 8
        dec ecx
        js .none
        cmp [rdx], r14d
        jne .next
        clc
        ret
.none:  stc
        ret

; At the first word after Z name, rbx = the variable: if it is split, the sentence is compiled up to its A; otherwise
; carry set and nothing is done
split_let:
        push r14
        push r13
        mov r14, rbx
        sub r14, [vars]
        call split_find
        jc .end
        mov r13d, [rdx+4]
        call next_token
        cmp [tok], K_BJ                 ; with JB, it is the sign of the first one
        jne .value
        call next_token
.value: call expression
        cmp eax, T_INT                  ; an integer already is a decimal
        je .number
        cmp eax, T_DEC
        require e, t_need_int
.number:
        mov eax, r13d
        mov ecx, B_SPLIT_ADD
        call split_rest
        clc
.end:   pop r13
        pop r14
        ret

; ecx = routine, eax = places of the total, rbx = its variable: what the routine gives back is added to the variable
split_rest:
        push rcx
        emit 48h, 8Dh, 93h              ; lea rdx,[rbx+slot]
        emit_d eax
        mov ecx, [prev_line]
        call emit_line
        pop rcx
        call emit_runtime
        emit 48h, 85h, 0C0h             ; test rax,rax
        emit 0Fh, 84h                   ; jz : nothing
        emit_d 0
        push rdi
        emit 48h, 89h, 0C1h             ; mov rcx,rax
        call s_held.load
        mov ecx, [prev_line]
        call emit_line
        runtime B_BIG_ADD
        mov [never], 1
        mov [value_now], 0
        mov rax, rbx
        call note_write
        call store_variable
        pop rcx
        mov rax, rdi
        sub rax, rcx
        mov [rcx-4], eax
        mov [cmp_end], 0                ; as in patch
        ret

; After a loop, ecx = the splits there were before it: each total meets its variable
split_end:
        push rbx
        push r13
        push rcx
        mov r13d, ecx
.next:  cmp r13d, [nsplits]
        jae .done
        lea rdx, [splits]
        lea rdx, [rdx+r13*8]
        inc r13d
        mov ebx, [rdx]
        test ebx, ebx
        js .next
        add rbx, [vars]
        mov eax, [rdx+4]
        mov ecx, B_SPLIT_END
        call split_rest
        jmp .next
.done:  pop rcx
        mov [nsplits], ecx
        pop r13
        pop rbx
        ret
