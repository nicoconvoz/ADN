; Operations with integers (their form is in grandes.inc). The code written in place only knows small ones: it
; does the operation, looks at the result, and when something does not fit it jumps to the end of the function,
; where the runtime does it with big ones and comes back. The good path never jumps.

; A site is one of those places
S_POS   = 0                     ; where its code starts
S_JUMP1 = 8                     ; rel32 fields that go to its detour, or 0
S_JUMP2 = 16
S_BACK  = 24                    ; where the detour returns
S_RIGHT = 32                    ; right operand, as [right_val] and [right_kind]; for a store, the variable's slot
S_KIND  = 40
S_OP    = 44
S_LINE  = 48
S_HOLD  = 52                    ; slot of the buffer that keeps the result, or 0
S_SIZE  = 64

; What a detour does: the word of the operation, or
SITE_COMPARE = 1001
SITE_NEGATE  = 1002
SITE_STORE   = 1003
SITE_RETURN  = 1004

new_site:                               ; edx = what, ecx = line. Keeps edx.
        mov eax, [nsites]
        inc [nsites]
        shl rax, 6                      ; S_SIZE
        add rax, [sites]
        mov [site], rax
        mov [rax+S_POS], rdi
        mov qword [rax+S_JUMP1], 0
        mov qword [rax+S_JUMP2], 0
        mov [rax+S_OP], edx
        mov [rax+S_LINE], ecx
        mov dword [rax+S_HOLD], 0
        mov rcx, [right_val]
        mov [rax+S_RIGHT], rcx
        mov ecx, [right_kind]
        mov [rax+S_KIND], ecx
        ret

; The value in rax goes to the variable whose buffer is in slot ecx. If it comes straight from an operation, only
; its detour can bring a big one, so the detour keeps it and the good path does not look again.
emit_hold:
        mov eax, [nsites]
        test eax, eax
        jz .look
        dec eax
        shl rax, 6
        add rax, [sites]
        cmp [rax+S_BACK], rdi
        jne .look
        cmp dword [rax+S_OP], SITE_COMPARE
        je .look
        cmp dword [rax+S_OP], SITE_NEGATE
        ja .look
        mov [rax+S_HOLD], ecx
        ret
.look:  mov [right_val], rcx
        mov edx, SITE_STORE
        call emit_small
        jmp emit_site_end

drop_sites:                             ; the code from rdi on is discarded, and its sites with it
        mov ecx, [nsites]
.next:  test ecx, ecx
        jz .end
        mov eax, ecx
        dec eax
        shl rax, 6
        add rax, [sites]
        cmp [rax+S_POS], rdi
        jb .end
        dec ecx
        jmp .next
.end:   mov [nsites], ecx
        ret

emit_if_overflow:
        emit 0Fh, 80h                   ; jo
        mov rax, [site]
        mov [rax+S_JUMP1], rdi
        add rdi, 4
        ret

emit_if_big:                            ; after a test of the low bits
        emit 0Fh, 85h                   ; jnz
        mov rax, [site]
        mov [rax+S_JUMP2], rdi
        add rdi, 4
        ret

emit_site_end:
        mov rax, [site]
        mov [rax+S_BACK], rdi
        ret

emit_mix:                               ; edx = low bits of either operand
        cmp [right_kind], 1
        je .end                         ; a number written there is small or it is in rcx
        emit 89h, 0C2h                  ; mov edx,eax
        mov rdx, [right_val]
        cmp [right_kind], 3
        je .register
        cmp [right_kind], 4
        je .rcx
        emit 0Bh, 93h                   ; or edx,[rbx+d32]
        emit_d edx
.end:   ret
.rcx:   mov edx, 1
.register:
        cmp dl, 8
        jb .low
        emit 44h
.low:   and dl, 7
        shl dl, 3
        or dl, 0C2h
        emit 09h, dl                    ; or edx,reg
        ret

emit_look:                              ; after emit_mix: jump if one of the operands is big
        cmp [right_kind], 1
        jne .both
        emit 0A8h, 01h                  ; test al,1
        jmp emit_if_big
.both:  emit 0F6h, 0C2h, 01h            ; test dl,1
        jmp emit_if_big

emit_sum:                               ; edx = K_BJ or K_JB, ecx = line
        call new_site
        push rdx
        mov r8b, 01h                    ; add
        cmp edx, K_BJ
        je .op
        call emit_mix                   ; big minus big would look small
        mov r8b, 29h                    ; sub
.op:    call emit_alu
        call emit_if_overflow
        pop rdx
        cmp edx, K_BJ
        je .result
        cmp [right_kind], 1
        je .result
        emit 0F6h, 0C2h, 01h            ; test dl,1
        jmp .look
.result:
        emit 0A8h, 03h                  ; test al,3 : big and small give 1, big and big give 2
.look:  call emit_if_big
        jmp emit_site_end

emit_product:                           ; ecx = line
        push rcx
        cmp [right_kind], 1
        je .ready
        call right_to_rcx
.ready: pop rcx
        mov edx, K_BO
        call new_site
        cmp [right_kind], 1
        je .number
        emit 49h, 89h, 0C8h             ; mov r8,rcx
        emit 49h, 0C1h, 0F8h, 02h       ; sar r8,2
        emit 4Ch, 0Fh, 0AFh, 0C0h       ; imul r8,rax
        call emit_if_overflow
        call emit_mix
        call emit_look
        emit 4Ch, 89h, 0C0h             ; mov rax,r8
        jmp emit_site_end
.number:
        mov rdx, [right_val]
        sar rdx, 2
        emit 48h, 69h, 0D0h             ; imul rdx,rax,number
        emit_d edx
        call emit_if_overflow
        call emit_look
        emit 48h, 89h, 0D0h             ; mov rax,rdx
        jmp emit_site_end

emit_division:                          ; edx = K_JO or K_OJ, ecx = line
        cmp [right_kind], 1
        jne .checked
        cmp [right_val], 0
        jle .checked
        call new_site                   ; by a known positive number nothing can fail
        push rdx
        call emit_look
        mov rdx, [right_val]
        emit 0B9h                       ; mov ecx, number (times 4, like the dividend)
        emit_d edx
        emit 48h, 89h, 0C2h             ; mov rdx,rax
        emit 48h, 0C1h, 0EAh, 32        ; shr rdx,32
        emit 75h, 04h                   ; a small dividend takes the short division
        emit 0F7h, 0F1h                 ; div ecx
        emit 0EBh, 05h
        emit 48h, 99h, 48h, 0F7h, 0F9h  ; cqo / idiv rcx
        pop rdx
        cmp edx, K_OJ
        jne .quotient
        emit 48h, 89h, 0D0h             ; mov rax,rdx
        jmp emit_site_end
.quotient:
        emit 48h, 0C1h, 0E0h, 02h       ; shl rax,2
        jmp emit_site_end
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

emit_negate:                            ; ecx = line
        mov edx, SITE_NEGATE
        call new_site
        emit 48h, 0F7h, 0D8h            ; neg rax
        call emit_if_overflow
        emit 0A8h, 03h
        call emit_if_big
        jmp emit_site_end

; r8b = condition code of the comparison, or CC_E if only equality matters. Leaves the flags. Keeps r8.
emit_compare:                           ; ecx = line
        push r8
        mov edx, SITE_COMPARE
        call new_site
        mov r8, [rsp]
        and r8b, 0FEh
        cmp r8b, CC_E
        jne .look
        cmp [right_kind], 1             ; equal to a small number: no big one is
        je .compare
.look:  call emit_mix
        call emit_look
.compare:
        mov r8b, 39h                    ; cmp rax, right
        call emit_alu
        call emit_site_end
        pop r8
        ret

emit_small:                             ; edx = SITE_STORE or SITE_RETURN: jumps if rax is big
        mov ecx, [prev_line]
        call new_site
        emit 0A8h, 01h                  ; test al,1
        jmp emit_if_big

emit_detours:                           ; the end of each site of the function
        push rbx
        push r13
        xor r13d, r13d
.next:  cmp r13d, [nsites]
        jae .end
        mov eax, r13d
        inc r13d
        shl rax, 6
        mov rbx, [sites]
        add rbx, rax
        mov rcx, [rbx+S_JUMP1]
        or rcx, [rbx+S_JUMP2]
        jz .next                        ; it never leaves
        mov rcx, [rbx+S_JUMP1]
        call .arrive
        mov rcx, [rbx+S_JUMP2]
        call .arrive
        mov ecx, [rbx+S_LINE]
        call emit_line
        mov rdx, [rbx+S_RIGHT]
        mov eax, [rbx+S_OP]
        cmp eax, SITE_NEGATE
        je .negate
        cmp eax, SITE_STORE
        je .store
        cmp eax, SITE_RETURN
        je .return
        mov [right_val], rdx
        mov ecx, [rbx+S_KIND]
        mov [right_kind], ecx
        call right_to_rcx
        mov eax, [rbx+S_OP]
        mov ecx, B_COMPARE
        cmp eax, SITE_COMPARE
        je .call
        mov ecx, B_BIG_MUL
        cmp eax, K_BO
        je .call
        mov ecx, B_DIV
        cmp eax, K_JO
        je .call
        mov ecx, B_REM
        cmp eax, K_OJ
        je .call
        cmp eax, K_BJ
        jne .less
        emit 48h, 29h, 0C8h             ; sub rax,rcx : the left operand comes back
        mov ecx, B_BIG_ADD
        jmp .call
.less:  emit 48h, 01h, 0C8h             ; add rax,rcx
        mov ecx, B_BIG_SUB
        jmp .call
.negate:
        emit 48h, 0F7h, 0D8h            ; neg rax
        emit 48h, 89h, 0C1h             ; mov rcx,rax
        emit 31h, 0C0h                  ; xor eax,eax
        mov ecx, B_BIG_SUB
        jmp .call
.store: emit 48h, 8Dh, 93h              ; lea rdx,[rbx+slot]
        emit_d edx
        mov ecx, B_HOLD
        jmp .call
.return:
        mov edx, [mark_slot]
        emit 48h, 8Bh, 8Bh              ; mov rcx,[rbx+slot]
        emit_d edx
        mov ecx, B_LOWER
.call:  call emit_runtime
        mov edx, [rbx+S_HOLD]
        test edx, edx
        jz .back
        push rdx
        emit 0A8h, 01h, 0Fh, 84h        ; test al,1 / jz : small after all
        call .to_back
        mov ecx, [rbx+S_LINE]
        call emit_line
        pop rdx
        emit 48h, 8Dh, 93h              ; lea rdx,[rbx+slot]
        emit_d edx
        runtime B_HOLD
.back:  emit 0E9h
        call .to_back
        jmp .next
.to_back:
        mov rax, [rbx+S_BACK]
        sub rax, rdi
        sub eax, 4
        emit_d eax
        ret
.end:   pop r13
        pop rbx
        ret
.arrive:
        test rcx, rcx
        jz .none
        mov rax, rdi
        sub rax, rcx
        sub eax, 4
        mov [rcx], eax
.none:  ret

; The arena of big numbers. A function notes where it starts...
emit_mark:
        mov ecx, [next_slot]
        add [next_slot], 8
        mov [mark_slot], ecx
        emit 48h, 8Bh, 43h, ATOP        ; mov rax,[rbx+ATOP]
        emit 48h, 89h, 83h              ; mov [rbx+slot],rax
        emit_d ecx
        ret
; ... and goes back there. Uses rcx.
emit_release:
        mov ecx, [mark_slot]
        emit 48h, 8Bh, 8Bh              ; mov rcx,[rbx+slot]
        emit_d ecx
        emit 48h, 89h, 4Bh, ATOP        ; mov [rbx+ATOP],rcx
        ret

; A number too long for the processor, written in the source: its digits go with the texts. The current token
; -> edx = its position there, plus 1
add_big_number:
        push rsi
        push rbx
        mov rsi, [tok_ptr]
        mov ecx, [tok_len]
        add rcx, rsi
        mov r11, rcx                    ; end
        mov ebx, [texts_len]
        add rbx, [texts]
        xor r10d, r10d                  ; sign
        cmp byte [rsi], '-'
        jne .start
        inc r10d
        inc rsi
.start: xor r8d, r8d                    ; digits of 64 bits in use
.next:  cmp rsi, r11
        jae .end
        movzx r9d, byte [rsi]
        inc rsi
        sub r9d, '0'
        xor ecx, ecx
.times: cmp ecx, r8d
        jae .top
        mov eax, 10
        mul qword [rbx+rcx*8+8]
        add rax, r9
        adc rdx, 0
        mov [rbx+rcx*8+8], rax
        mov r9, rdx
        inc ecx
        jmp .times
.top:   test r9, r9
        jz .next
        mov [rbx+rcx*8+8], r9
        inc r8d
        jmp .next
.end:   shl r10, 63
        or r10, r8
        mov [rbx], r10
        mov edx, [texts_len]
        lea eax, [rdx+r8*8+8]
        mov [texts_len], eax
        inc edx
        pop rbx
        pop rsi
        ret
