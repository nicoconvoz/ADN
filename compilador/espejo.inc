; Mirror and registers, from Janax's Edicion Espejo: an operation already done is not done again, neither straight
; (a BO b) nor mirrored (b BO a), and the variables used the most live in the processor, where a use weighs double
; for each loop around it.
;
; Each function is compiled twice. The first pass only learns: how much each variable is used and which operations
; come up again. The second one writes the code. Both read the same source in the same way, so the numbers given
; to variables and operations in order of appearance match.
;
; Each value has a number: two expressions with the same number are worth the same. 0 = not known. Where paths
; join (patch) or a loop starts, everything known is forgotten.

; Operation entry
E_OP    = 0                     ; word of the language; K_NUM for a number
E_LEFT  = 8                     ; numbers of the operands (for K_NUM, the number itself)
E_RIGHT = 16
E_VALUE = 24
E_SLOT  = 32                    ; where its result was kept; 0 = it was not
E_REG   = 36
E_ORDER = 40
E_WEIGHT = 48
E_SIZE  = 64
LOOKBACK = 64                   ; operations looked back; criterion: missing one only costs doing it again

; Cycles of each operation, to know when remembering is worth it (Intel, Skylake family tables)
COST_SUM = 1
COST_PRODUCT = 3
COST_DIVISION = 26
COST_REMEMBER = 2               ; keep it and bring it back

; Registers the variables can take: those Windows and the runtime keep
REG_COUNT = 6

; ecx = bytes for each byte of source -> rax = memory: no table can need more entries than the source has bytes
reserve_table:
        imul rcx, [src_len]
        add rcx, 256
        jmp reserve

forget:
        inc [epoch]
        push rax
        mov eax, [nentries]
        mov [known_from], eax
        pop rax
        ret

fresh_value:                            ; -> rax
        inc [last_value]
        mov rax, [last_value]
        ret

weight: ; -> rcx = 2 ^ loops around
        mov ecx, [loops]
        cmp ecx, 40
        jbe .fits
        mov ecx, 40
.fits:  push rax
        mov eax, 1
        shl rax, cl
        mov rcx, rax
        pop rax
        ret

count_use:                              ; rax = variable: one more use. Keeps rax.
        cmp dword [rax+V_TYPE], 0FFh
        ja .end
        push rdx
        call weight
        mov edx, [rax+V_ORDER]
        shl rdx, 4                      ; variables take the even places
        add rdx, [uses]
        add [rdx], rcx
        pop rdx
.end:   ret

variable_value:                         ; rax = variable -> [value_now]. Keeps rax.
        push rdx
        mov rdx, [epoch]
        cmp [rax+V_EPOCH], rdx
        je .known
        mov [rax+V_EPOCH], rdx
        push rax
        call fresh_value
        mov rdx, rax
        pop rax
        mov [rax+V_VALUE], rdx
.known: mov rdx, [rax+V_VALUE]
        mov [value_now], rdx
        mov [cost_now], 0
        pop rdx
        ret

number_value:                           ; [tok_val] -> [value_now]
        mov rdx, [tok_val]
        mov ecx, K_NUM
        xor r8d, r8d
        call find_entry
        jnz .found
        call new_entry
.found: mov rdx, [rax+E_VALUE]
        mov [value_now], rdx
        mov [cost_now], 0
        ret

; ecx = operation, rdx, r8 = operands -> rax = its entry; zero flag set if there is none
find_entry:
        mov r9d, [nentries]
        mov r10d, r9d
        sub r10d, LOOKBACK
        jns .from
        xor r10d, r10d
.from:  cmp r10d, [known_from]
        jae .next
        mov r10d, [known_from]
.next:  cmp r9d, r10d
        jbe .none
        dec r9d
        mov rax, r9
        shl rax, 6                      ; E_SIZE
        add rax, [entries]
        cmp [rax+E_OP], ecx
        jne .next
        cmp [rax+E_LEFT], rdx
        jne .next
        cmp [rax+E_RIGHT], r8
        jne .next
        test rax, rax
        ret
.none:  xor eax, eax
        ret

new_entry:                              ; ecx, rdx, r8 as above -> rax
        mov eax, [nentries]
        mov r9d, eax
        inc [nentries]
        shl rax, 6
        add rax, [entries]
        mov [rax+E_OP], ecx
        mov [rax+E_LEFT], rdx
        mov [rax+E_RIGHT], r8
        mov [rax+E_ORDER], r9d
        mov dword [rax+E_SLOT], 0
        push rax
        call fresh_value
        mov rdx, rax
        call weight
        pop rax
        mov [rax+E_VALUE], rdx
        mov [rax+E_WEIGHT], rcx
        ret

; r9 = entry order -> r9 = address of its use count, r10 = of its want count
entry_counts:
        mov r10, [wants]
        lea r10, [r10+r9*4]
        shl r9, 4
        add r9, [uses]
        add r9, 8                       ; operations take the odd places
        ret

; An operation was just emitted: edx = which, r11 = number of the left value, r10d = its cost, the right one in
; [value_now] and [cost_now]; r8 = where the code of the whole expression starts, r9d = length of the journal then.
mirror:
        push rbx
        push r12
        push r13
        push r14
        mov r12, r8
        mov r13d, r9d
        mov ecx, COST_SUM
        cmp edx, K_BJ
        je .cost
        cmp edx, K_JB
        je .cost
        mov ecx, COST_PRODUCT
        cmp edx, K_BO
        je .cost
        mov ecx, COST_DIVISION
.cost:  add ecx, r10d
        add ecx, [cost_now]
        mov [cost_now], ecx
        mov r14d, ecx
        mov ecx, edx
        mov rdx, r11
        mov r8, [value_now]
        mov [value_now], 0
        test rdx, rdx
        jz .end
        test r8, r8
        jz .end
        cmp ecx, K_BJ                   ; the ones that are their own mirror are written in one order
        je .order
        cmp ecx, K_BO
        jne .find
.order: cmp rdx, r8
        jbe .find
        xchg rdx, r8
.find:  call find_entry
        jnz .again
        call new_entry
        mov rbx, rax
        mov rdx, [rax+E_VALUE]
        mov [value_now], rdx
        cmp [learning], 0
        jne .end
        mov r9d, [rbx+E_ORDER]
        call entry_counts
        cmp dword [r10], 0
        je .end
        mov eax, [next_slot]            ; it will come up again: kept
        add [next_slot], 8
        mov [rbx+E_SLOT], eax
        mov ecx, [rbx+E_ORDER]
        mov rax, [regs]
        movzx eax, byte [rax+rcx*2+1]
        mov [rbx+E_REG], eax
        mov ecx, [rbx+E_SLOT]
        call emit_store_at
        jmp .end
.again: mov rbx, rax
        mov rdx, [rax+E_VALUE]
        mov [value_now], rdx
        cmp r14d, COST_REMEMBER
        jbe .end
        cmp [learning], 0
        je .bring
.undo:  mov eax, [njournal]             ; the parts brought back inside this one are no longer needed
        cmp eax, r13d
        jbe .want
        dec eax
        mov [njournal], eax
        shl rax, 4
        add rax, [journal]
        mov r9, [rax]
        mov rcx, [rax+8]
        mov r11, r9
        call entry_counts
        sub [r9], rcx
        dec dword [r10]
        jnz .undo
        shl r11, 6
        add r11, [entries]
        mov rcx, [r11+E_WEIGHT]
        sub [r9], rcx
        jmp .undo
.want:  mov eax, [njournal]
        inc [njournal]
        shl rax, 4
        add rax, [journal]
        call weight
        mov r9d, [rbx+E_ORDER]
        mov [rax], r9
        mov [rax+8], rcx
        call entry_counts
        add [r9], rcx
        inc dword [r10]
        cmp dword [r10], 1
        jne .end
        mov rcx, [rbx+E_WEIGHT]
        add [r9], rcx
        jmp .end
.bring: mov edx, [rbx+E_SLOT]
        test edx, edx                   ; not kept: a larger operation around this one is about to be brought back
        jz .end
        mov rdi, r12
        call drop_checks
        mov edx, [rbx+E_SLOT]
        mov [cmp_end], 0
        mov eax, [rbx+E_REG]
        call emit_load_from
.end:   pop r14
        pop r13
        pop r12
        pop rbx
        ret

; edx = slot, eax = register or 0
emit_load_from:
        xor ecx, ecx
        test eax, eax
        jz emit_load
        mov ecx, 3
        mov edx, eax
        jmp emit_load

; ecx = slot, eax = register or 0: rax goes there
emit_store_at:
        test eax, eax
        jnz .register
        emit 48h, 89h, 83h              ; mov [rbx+slot],rax
        emit_d ecx
        ret
.register:
        mov ecx, eax                    ; mov reg,rax
        shr ecx, 3
        or cl, 48h
        and al, 7
        or al, 0C0h
        emit cl, 89h, al
        ret

store_variable:                         ; rax = variable; its value is the one just computed. Keeps rax.
        push rax
        call count_use
        mov rcx, [epoch]
        mov [rax+V_EPOCH], rcx
        mov rcx, [value_now]
        test rcx, rcx
        jnz .value
        push rax
        call fresh_value
        mov rcx, rax
        pop rax
.value: mov [rax+V_VALUE], rcx
        mov ecx, [rax+V_SLOT]
        mov eax, [rax+V_REG]
        call emit_store_at
        pop rax
        ret

; Right operand waiting in [right_kind], [right_val]: 0 = variable in memory, 1 = number of 32 bits, 3 = register,
; 4 = already in rcx.
right_to_rcx:                           ; keeps rax
        cmp [right_kind], 4
        je .end
        push rax
        mov ecx, [right_kind]
        mov rdx, [right_val]
        mov r8d, 1
        call load_bytes
        mov [right_kind], 4
        pop rax
.end:   ret

emit_alu:                               ; r8b = 01h add, 29h sub, 39h cmp: rax with the right operand. Keeps rax.
        push rax
        mov rdx, [right_val]
        cmp [right_kind], 1
        je .number
        cmp [right_kind], 3
        je .register
        cmp [right_kind], 4
        je .rcx
        add r8b, 2
        emit 48h, r8b, 83h
        emit_d edx
        jmp .end
.number:
        add r8b, 4
        emit 48h, r8b
        emit_d edx
        jmp .end
.rcx:   mov edx, 1
.register:
        mov eax, edx
        shr eax, 3
        shl eax, 2
        or al, 48h
        and dl, 7
        shl dl, 3
        or dl, 0C0h
        emit al, r8b, dl
.end:   pop rax
        ret

emit_product:
        mov rdx, [right_val]
        cmp [right_kind], 1
        je .number
        cmp [right_kind], 3
        je .register
        cmp [right_kind], 4
        je .rcx
        emit 48h, 0Fh, 0AFh, 83h
        emit_d edx
        ret
.number:
        emit 48h, 69h, 0C0h
        emit_d edx
        ret
.rcx:   mov edx, 1
.register:
        mov eax, edx
        shr eax, 3
        or al, 48h
        and dl, 7
        or dl, 0C0h
        emit al, 0Fh, 0AFh, dl
        ret

emit_division:                          ; edx = K_JO or K_OJ, ecx = line
        cmp [right_kind], 1
        jne .checked
        cmp [right_val], 0
        jle .checked
        push rdx                        ; by a known positive number nothing can fail
        mov rdx, [right_val]
        emit 0B9h                       ; mov ecx, number
        emit_d edx
        emit 48h, 89h, 0C2h             ; mov rdx,rax
        emit 48h, 0C1h, 0EAh, 32        ; shr rdx,32
        emit 75h, 04h                   ; a small dividend takes the short division
        emit 0F7h, 0F1h                 ; div ecx
        emit 0EBh, 05h
        emit 48h, 99h, 48h, 0F7h, 0F9h  ; cqo / idiv rcx
        pop rdx
        cmp edx, K_OJ
        jne .end
        emit 48h, 89h, 0D0h             ; mov rax,rdx
.end:   ret
.checked:
        push rdx
        push rcx
        call right_to_rcx
        pop rcx
        call emit_line
        pop rdx
        mov ecx, B_DIV
        cmp edx, K_JO
        je emit_runtime
        mov ecx, B_REM
        jmp emit_runtime

; Between the passes: the REG_COUNT places with most use get a register, if they are used more than the two
; accesses it costs to keep it for the caller.
choose_registers:
        push rbx
        push rsi
        mov eax, [nborn]
        cmp eax, [nentries]
        cmovb eax, [nentries]
        add eax, eax
        mov [nplaces], eax
        xor ebx, ebx
.choose:
        mov ecx, [nplaces]
        mov rsi, [uses]
        mov r8d, 2                      ; best so far
        mov r9, -1
.next:  dec ecx
        js .best
        cmp [rsi+rcx*8], r8
        jbe .next
        mov r8, [rsi+rcx*8]
        mov r9d, ecx
        jmp .next
.best:  test r9, r9
        js .end
        mov qword [rsi+r9*8], 0
        lea rax, [registers]
        mov al, [rax+rbx]
        mov rcx, [regs]
        mov [rcx+r9], al
        inc ebx
        cmp ebx, REG_COUNT
        jb .choose
.end:   mov [regs_taken], ebx
        pop rsi
        pop rbx
        ret

clear_learned:                          ; for the next function
        push rdi
        mov ecx, [nplaces]
        xor eax, eax
        mov rdi, [regs]
        rep stosb
        mov ecx, [nplaces]
        mov rdi, [uses]
        rep stosq
        mov ecx, [nplaces]
        mov rdi, [wants]
        rep stosd
        pop rdi
        ret

emit_keep_registers:                    ; the caller may be using them
        push rbx
        xor ebx, ebx
.next:  cmp ebx, [regs_taken]
        jae .end
        lea rax, [registers]
        mov al, [rax+rbx]
        cmp al, 8
        jb .low
        emit 41h
.low:   and al, 7
        or al, 50h                      ; push reg
        emit al
        inc [pushes]
        inc ebx
        jmp .next
.end:   pop rbx
        ret

emit_return_registers:                  ; keeps rax
        push rax
        push rbx
        mov ebx, [regs_taken]
.next:  dec ebx
        js .end
        lea rax, [registers]
        mov al, [rax+rbx]
        cmp al, 8
        jb .low
        emit 41h
.low:   and al, 7
        or al, 58h                      ; pop reg
        emit al
        jmp .next
.end:   pop rbx
        pop rax
        ret
