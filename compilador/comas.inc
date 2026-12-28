; One while, several counters with commas between them: an idea of Nicolas Astorga. What takes the time are the instructions, so
; one of them serves several counters. In a loop that only looks for a divisor,
;       G d BO d H<= n C goes on   S n OJ d H== 0 T ... TAA   Z d d BJ step A   TAA
; a turn that does not find it only moves d. So before a turn, d, d + step, d + 2 step and d + 3 step go together: one division
; for the four. While none of them divides and none is past the end, the four move at once. When there is news, d stays in the
; first one that has it, and that turn is done by the loop as it was written. So nothing changes but the turns that did nothing.
;
; It is exact. Each counter is a number in single precision, and everything here is less than 2^24, so it fits whole. If d does
; not divide n, n / d is at least 1 / d away from an integer, and rounding moves it less than n / d / 2^24, which is less than
; 1 / d. From there to 2^52 they go two at a time, in double precision. Beyond, or if d is not positive, the loop does it all.
;
; What it asks for is that a turn where d does not divide only moves d, wherever that is written:
;       G ... S n OJ d H== 0 T ... TAA  Z d d BJ step A TAA         G ... S n OJ d H== 0 T ... Y Z d d BJ step A TAA TAA
;       G ... S n OJ d P 0 T Z d d BJ step A Y ... TAA TAA          G ... C n OJ d P 0  Z d d BJ step A TAA
; In the last one, finding it ends the loop. The condition is made of parts with C: one may compare d or d BO d with something
; that is not d, and the others do not name it. If none does, the four stop at n, and from there on the loop goes by itself.
; Instead of  P 0  it may say  H> 0 , that is the same here, or  P n OJ d H== 0 . (The other ways of writing it: found by Yui.)
;
; Getting ready costs, and with news in almost every turn it would never pay. So it has a door, like the works of the rowers: d has
; to reach it to go together again. If they moved COMMA_GAIN turns or more, the door is right there; if not, it goes away, twice as
; far each time. And a loop that is not going to do COMMA_SHORT turns does not even try.
COMMA_GAIN  = 6                 ; measured: getting ready takes 16.5 ns and a turn 3.1, so before 5.3 turns it does not pay
COMMA_SHORT = 16                ; measured, see documentacion/bitacora.md

COMMA_STEP = 100000h            ; with a larger step four counters would not fit under 2^24

CM_NEXT4  = 0                   ; numbers next to the code: 4 step, four times
CM_FIRST4 = 16                  ; from -4 step to -step
CM_NEXT2  = 32
CM_FIRST2 = 48
CM_ROUND  = 64                  ; 2^52, twice: added and taken away, leaves an integer
CM_SIZE   = 80

macro emit_near offset {        ; the end of an instruction that reads one of those
        mov rax, [comma_data]
        add rax, offset - 4
        sub rax, rdi
        emit_d eax }

; Before a turn, once the condition is known to hold. r12 = place of the G. [comma_end] = chain of the jumps out of the loop.
; -> [comma_head] = where it starts, or 0 if this loop is not one of those; [comma_turn] = chain of the jumps to the turn, that
; also has to follow it. Keeps the word being read.
comma_loop:
        mov [comma_head], 0
        mov [comma_turn], 0
        cmp [finding], 0
        jne .out
        cmp [walk_counter], 0           ; something else moves with the counter (restos.inc)
        jne .out
        push rbx
        push r13
        push r14
        push r15
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call comma_find
        jc .end
        cmp [comma_slot], 0
        jne .placed
        call comma_place
.placed:
        mov eax, [r13+V_REG]
        mov [comma_reg], eax
        mov eax, [r13+V_SLOT]
        mov [comma_d_slot], eax
        call comma_emit
.end:   mov rdx, rsp
        call load_place
        add rsp, 64
        pop r15
        pop r14
        pop r13
        pop rbx
.out:   ret

; Before the loop: where the door is at first. eax = 1 if its places are still to be given
comma_start:
        cmp [finding], 0
        jne .out
        test eax, eax
        jz .known
        mov [comma_slot], 0
        cmp [walk_counter], 0
        jne .out
        jmp .find
.known: cmp [comma_slot], 0
        je .out
.find:  push rbx
        push r13
        push r14
        push r15
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call comma_find
        jc comma_loop.end
        cmp [comma_slot], 0
        jne .placed
        call comma_place
.placed:
        mov rdx, r13
        call comma_emit.load
        emit 48h, 89h, 0C1h             ; mov rcx,rax : d
        cmp [comma_parts], 1
        jne .here                       ; what they find may end the loop: they do not get in the way of the next turns
        mov rdx, r15
        mov rax, [comma_top]
        call comma_emit.load            ; rax : the end
        emit 4Ch, 8Dh, 81h              ; lea r8,[rcx+turns]
        mov ebx, [comma_step]
        shl ebx, 2
        imul eax, ebx, COMMA_SHORT
        emit_d eax
        cmp [comma_square], 2
        jne .plain
        emit 4Dh, 89h, 0C1h             ; mov r9,r8
        emit 49h, 0C1h, 0F9h, 2         ; sar r9,2
        emit 4Dh, 0Fh, 0AFh, 0C1h       ; imul r8,r9
.plain: emit 49h, 0B9h                  ; mov r9,never
        mov rax, 7FFFFFFFFFFFFFFFh
        mov [rdi], rax
        add rdi, 8
        emit 49h, 39h, 0C0h             ; cmp r8,rax
        emit 49h, 0Fh, 4Fh, 0C9h        ; cmovg rcx,r9
.here:  mov ebx, [comma_step]
        shl ebx, 2
        emit 48h, 89h, 8Bh              ; mov [rbx+door],rcx
        mov eax, [comma_slot]
        emit_d eax
        emit 48h, 0C7h, 83h             ; mov qword [rbx+how far],one turn
        mov eax, [comma_slot]
        add eax, 8
        emit_d eax
        emit_d ebx
        mov [cmp_end], 0
        mov [load_end], 0
        mov [flags_end], 0
        call forget
        jmp comma_loop.end
.out:   ret

comma_door:                             ; jl, still without a place to go: d has not reached the door
        mov eax, [comma_reg]
        test eax, eax
        jnz .register
        emit 48h, 8Bh, 83h              ; mov rax,[rbx+slot]
        mov eax, [comma_d_slot]
        emit_d eax
        xor eax, eax
.register:
        mov ecx, eax
        shr ecx, 3
        shl ecx, 2
        or cl, 48h
        and al, 7
        shl al, 3
        or al, 83h
        emit cl, 3Bh, al                ; cmp d,[rbx+door]
        mov eax, [comma_slot]
        emit_d eax
        emit 0Fh, 8Ch
        emit_d 0
        mov [cmp_end], 0
        mov [load_end], 0
        mov [flags_end], 0
        ret

comma_place:                            ; two hidden places: the door, and how far it goes the next time
        mov eax, [next_slot]
        add [next_slot], 16
        mov [comma_slot], eax
        ret

; -> r13 = d, r14 = what is divided, r15 = the end: variables, or 0 if it is a number, that is in [comma_num] or [comma_top].
; Carry set if the loop is not like that.
comma_find:
        mov [comma_asks], 0
        mov [comma_open], 0
        mov [comma_parts], 0
        mov rdx, r12
        call load_place
.look:  call next_token                 ; first the turn, that says who d is
        mov eax, [tok]
        mov [comma_first], eax
        cmp eax, K_S
        je .turn
        cmp eax, K_Z
        je .only
        cmp eax, K_TAA
        je .no
        cmp eax, K_EOF
        je .no
        sub eax, K_FIRST
        cmp eax, K_LAST - K_FIRST
        ja .look
.no:    stc
        ret
.only:  call next_token                 ; it only moves: the question has to be in the condition
        call .value
        jc .no
        mov r13, rax
        test rax, rax
        jz .no
        call .moving
        jc .no
        jmp .moved
.turn:  call next_token
        xor r13d, r13d
        call .question
        jc .no
        test eax, eax
        jnz .quiet
        xor ebx, ebx                    ; parentheses open
.rest:  mov eax, [tok]                  ; the other parts are not even looked at if the first one says no
        cmp eax, K_T
        je .body
        cmp eax, K_EOF
        je .no
        cmp eax, K_OPEN
        jne .close
        inc ebx
.close: cmp eax, K_CLOSE
        jne .or
        dec ebx
.or:    cmp eax, K_NQ                   ; unless there is another way in
        jne .past_it
        test ebx, ebx
        jle .no
.past_it:
        call next_token
        jmp .rest
.body:  call .skip
        cmp eax, K_TAA
        je .after
        cmp eax, K_Y
        jne .no
        call .move
        jc .no
        cmp [tok], K_TAA
        jne .no
        call next_token
        jmp .moved
.after: call .move
        jc .no
        jmp .moved
.quiet: cmp [tok], K_T                  ; the turn that does not find it comes first
        jne .no
        call .move
        jc .no
        cmp [tok], K_Y
        jne .no
        call .skip
        cmp eax, K_TAA
        jne .no
        call next_token
.moved: cmp [tok], K_TAA                ; nothing else in the turn
        jne .no
        mov rdx, r12                    ; and now the condition
        call load_place
        mov [comma_way], 0
.part:  call next_token
        inc [comma_parts]
        cmp [tok], K_P
        je .denied
        call .side
        jc .no
        mov ebx, edx
        cmp [tok], K_CMP
        je .compared
        test ebx, ebx
        jnz .no
        cmp [tok], K_OJ
        jne .next
        call .may_ask
        jc .no
        test rax, rax
        jz .divided
        cmp dword [rax+V_TYPE], T_INT
        jne .no
.divided:
        call .by
        jmp .asked
.denied:
        call .may_ask
        jc .no
        call .question
.asked: jc .no
        test eax, eax                   ; going on because it divides is another thing
        jz .no
        jmp .next
.compared:
        push qword [tok_val]
        push rax
        push rcx
        call next_token
        call .side
        pop r8
        pop r9
        pop r10
        jc .no
        test ebx, ebx
        jnz .first
        test edx, edx
        jz .next                        ; d is not there: it is worth the same in all these turns
        mov ebx, edx
        mov rax, r9
        mov rcx, r8
        cmp r10d, 0Fh                   ; n H> d is d H< n
        mov r8d, 0Ch
        je .way
        cmp r10d, 0Dh
        mov r8d, 0Eh
        je .way
        jmp .no
.first: test edx, edx
        jnz .no
        mov r8d, r10d
        cmp r8d, 0Ch
        je .way
        cmp r8d, 0Eh
        jne .no
.way:   cmp [comma_way], 0              ; only one end
        jne .no
        mov [comma_way], r8d
        mov [comma_square], ebx
        mov [comma_limit], rax
        mov [comma_limit_val], rcx
        test rax, rax
        jz .next
        cmp dword [rax+V_TYPE], T_INT
        jne .no
.next:  mov eax, [tok]
        cmp eax, K_C
        je .part
        cmp eax, [comma_first]
        jne .no
        cmp eax, K_Z
        jne .found
        cmp [comma_asks], 0
        je .no
.found: mov r15, [comma_limit]
        mov rax, [comma_limit_val]
        cmp [comma_way], 0
        jne .ended
        mov [comma_open], 1
        mov [comma_way], 0Eh
        mov [comma_square], 1
        mov r15, r14
        mov rax, [comma_num]
        inc [comma_parts]               ; then another part has to end it
.ended: mov [comma_top], rax
        clc
        ret

.may_ask:                               ; carry set if the question was already made
        cmp [comma_first], K_Z
        jne .no
        cmp [comma_asks], 0
        jne .no
        mov [comma_asks], 1
        clc
        ret

.question:                              ; n OJ d H== 0 -> eax = 0 , or that it does not divide -> eax = 1; r14 = n, r13 = d
        mov [comma_denied], 0
        cmp [tok], K_P
        jne .plain
        mov [comma_denied], 1
        call next_token
.plain: call .value
        jc .no
        cmp [tok], K_OJ
        jne .no
        jmp .over
.by:    mov [comma_denied], 0
.over:  mov r14, rax
        mov [comma_num], rcx
        call next_token
        call .value
        jc .no
        test rax, rax
        jz .no
        test r13, r13
        cmovz r13, rax
        cmp rax, r13
        jne .no
        mov ecx, 1
        cmp [tok], K_P
        je .zero
        cmp [tok], K_CMP
        jne .no
        cmp [tok_val], 0Fh              ; H> : nothing here is below zero
        je .zero
        cmp [tok_val], 4                ; H==
        jne .no
        mov ecx, [comma_denied]
        mov [comma_denied], 0
.zero:  cmp [comma_denied], 0
        jne .no
        push rcx
        call next_token
        call .value
        pop r8
        jc .no
        or rax, rcx
        jnz .no
        mov eax, r8d
        clc
        ret

.skip:                                  ; goes past what it does when it finds it -> eax = the TAA, Y or KR where it stops
        xor ebx, ebx
.word:  call next_token
        mov eax, [tok]
        cmp eax, K_EOF
        je .stop
        cmp eax, K_TAG
        je .leaves
        cmp eax, K_TGA
        je .leaves
        cmp eax, K_S
        je .opens
        cmp eax, K_G
        je .opens
        cmp eax, K_U
        je .opens
        cmp eax, K_TAA
        je .closes
        test ebx, ebx
        jnz .word
        cmp eax, K_KR
        je .stop
        cmp eax, K_Y
        jne .word
.stop:  ret
.opens: inc ebx
        jmp .word
.closes:
        dec ebx
        jns .word
        ret
.leaves:
        inc [comma_parts]               ; it ends the loop too
        jmp .word

.value:                                 ; an integer variable -> rax, or a small number -> rax = 0, rcx; and goes past it
        xor eax, eax
        mov rcx, [tok_val]
        cmp [tok], K_NUM
        jne .named
        cmp [tok_big], 0
        jne .no
        jmp .past
.named: cmp [tok], K_NAME
        jne .no
        call find_var
        test rax, rax
        jz .no
        cmp dword [rax+V_TYPE], T_INT
        jne .no
        xor ecx, ecx
.past:  push rax
        push rcx
        call next_token
        pop rcx
        pop rax
        clc
        ret

.side:                                  ; the same with any variable; edx = 1 if it is d, 2 if it is d BO d, 0 if it is not there
        cmp [tok], K_NAME
        jne .number
        call find_var
        test rax, rax
        jz .no
        xor ecx, ecx
        call .past
        xor edx, edx
        cmp rax, r13
        jne .good
        inc edx
        cmp [tok], K_BO
        jne .good
        call next_token
        call .value
        jc .no
        cmp rax, r13
        jne .no
        mov edx, 2
.good:  clc
        ret
.number:
        call .value
        mov edx, 0
        ret

.move:                                  ; Z d d BJ number A -> [comma_step]
        call next_token
        cmp [tok], K_Z
        jne .no
        call next_token
        call .value
        jc .no
        cmp rax, r13
        jne .no
.moving:                                ; from its second name
        call .value
        jc .no
        cmp rax, r13
        jne .no
        cmp [tok], K_BJ
        jne .no
        call next_token
        call .value
        jc .no
        test rax, rax
        jnz .no
        dec rcx
        cmp rcx, COMMA_STEP - 1
        jae .no
        inc ecx
        mov [comma_step], ecx
        cmp [tok], K_A
        jne .no
        call next_token
        clc
        ret

comma_emit:
        mov [comma_never], 0
        xor ebx, ebx
        cmp [trusted], 0
        jne .align                      ; there nothing passes through here
        xor ecx, ecx
        call emit_jump
        mov ebx, ecx
.align: mov rax, rdi
        sub rax, [code]
        add eax, BASE_SIZE
        test al, 15
        jz .numbers
        emit 0CCh
        jmp .align
.numbers:
        mov [comma_data], rdi
        mov eax, [comma_step]
        cvtsi2ss xmm0, eax
        cvtsi2sd xmm1, eax
        movaps xmm2, xmm0
        shufps xmm2, xmm2, 0
        mulps xmm2, dqword [comma_four]
        movups [rdi+CM_NEXT4], xmm2
        movaps xmm2, xmm0
        shufps xmm2, xmm2, 0
        mulps xmm2, dqword [comma_back4]
        movups [rdi+CM_FIRST4], xmm2
        unpcklpd xmm1, xmm1
        movapd xmm2, xmm1
        addpd xmm2, xmm1
        movups [rdi+CM_NEXT2], xmm2
        mulpd xmm1, dqword [comma_back2]
        movups [rdi+CM_FIRST2], xmm1
        movaps xmm1, dqword [comma_round]
        movups [rdi+CM_ROUND], xmm1
        add rdi, CM_SIZE
        mov ecx, ebx
        call patch
        mov [comma_head], rdi

        mov rdx, r13
        call .load
        emit 48h, 89h, 0C1h             ; mov rcx,rax : d
        emit 48h, 3Bh, 83h              ; cmp rax,[rbx+door]
        mov eax, [comma_slot]
        emit_d eax
        mov cl, 8Ch                     ; jl
        call .to_turn
        mov rdx, r14
        mov rax, [comma_num]
        call .load
        emit 48h, 89h, 0C2h             ; mov rdx,rax : what is divided
        mov rdx, r15
        mov rax, [comma_top]
        call .load                      ; rax : the end
        emit 49h, 89h, 0C8h             ; mov r8,rcx
        emit 49h, 09h, 0D0h             ; or r8,rdx
        emit 49h, 09h, 0C0h             ; or r8,rax
        emit 41h, 0F6h, 0C0h, 3         ; test r8b,3 : some big number
        mov cl, 85h
        call .to_never
        mov ebx, [comma_step]
        shl ebx, 2
        neg ebx
        add ebx, 1 shl 24               ; the four, after the last turn, still fit
        shl ebx, 2                      ; small numbers are kept times 4
        xor r14d, r14d                  ; chain to the wide ones
        emit 4Ch, 8Dh, 41h, 0FCh        ; lea r8,[rcx-4] : 0 and below are left out too
        emit 49h, 81h, 0F8h             ; cmp r8,limit
        emit_d ebx
        call .to_wide
        emit 48h, 81h, 0FAh             ; cmp rdx,limit
        emit_d ebx
        call .to_wide
        emit 48h, 3Dh                   ; cmp rax,limit
        emit_d ebx
        call .to_wide
        call .from_here
        call .numbers_of
        emit 66h, 0Fh, 6Eh, 0C2h        ; movd xmm0,edx
        emit 66h, 0Fh, 70h, 0C0h, 0     ; pshufd xmm0,xmm0,0
        emit 0Fh, 5Bh, 0C0h             ; cvtdq2ps xmm0,xmm0
        emit 66h, 0Fh, 6Eh, 0C9h        ; movd xmm1,ecx
        emit 66h, 0Fh, 70h, 0C9h, 0     ; pshufd xmm1,xmm1,0
        emit 0Fh, 5Bh, 0C9h             ; cvtdq2ps xmm1,xmm1
        emit 0Fh, 58h, 0Dh              ; addps xmm1,first
        emit_near CM_FIRST4
        emit 66h, 0Fh, 6Eh, 0E8h        ; movd xmm5,eax
        emit 66h, 0Fh, 70h, 0EDh, 0     ; pshufd xmm5,xmm5,0
        emit 0Fh, 5Bh, 0EDh             ; cvtdq2ps xmm5,xmm5
        mov r15, rdi
        emit 0Fh, 58h, 0Dh              ; addps xmm1,next
        emit_near CM_NEXT4
        emit 0Fh, 28h, 0D0h             ; movaps xmm2,xmm0
        emit 0Fh, 5Eh, 0D1h             ; divps xmm2,xmm1
        emit 0F3h, 0Fh, 5Bh, 0DAh       ; cvttps2dq xmm3,xmm2
        emit 0Fh, 5Bh, 0DBh             ; cvtdq2ps xmm3,xmm3
        emit 0Fh, 0C2h, 0DAh, 4         ; cmpneqps xmm3,xmm2 : it does not divide
        emit 0Fh, 28h, 0E1h             ; movaps xmm4,xmm1
        cmp [comma_square], 2
        jne .plain4
        emit 0Fh, 59h, 0E4h             ; mulps xmm4,xmm4
.plain4:
        call .way
        emit 0Fh, 0C2h, 0E5h, al        ; cmpltps or cmpleps xmm4,xmm5 : it is not past the end
        emit 0Fh, 54h, 0DCh             ; andps xmm3,xmm4
        emit 0Fh, 50h, 0C3h             ; movmskps eax,xmm3
        mov ecx, 15
        call .repeat
        emit 0Fh, 50h, 0CCh             ; movmskps ecx,xmm4
        emit 0F3h, 48h, 0Fh, 2Ch, 0D1h  ; cvttss2si rdx,xmm1
        xor ecx, ecx
        call emit_jump
        push rcx
        mov ecx, r14d
        call patch                      ; ------- the wide ones
        mov eax, [comma_step]
        shl rax, 2
        neg rax
        mov rcx, 1 shl 52
        add rax, rcx
        shl rax, 2
        emit 49h, 0B9h                  ; mov r9,limit
        mov [rdi], rax
        add rdi, 8
        emit 4Dh, 39h, 0C8h             ; cmp r8,r9
        mov cl, 83h
        call .to_never
        emit 4Ch, 39h, 0CAh             ; cmp rdx,r9
        mov cl, 83h
        call .to_never
        emit 4Ch, 39h, 0C8h             ; cmp rax,r9
        mov cl, 83h
        call .to_never
        call .from_here
        call .numbers_of
        emit 0Fh, 57h, 0C0h             ; xorps xmm0,xmm0
        emit 0F2h, 48h, 0Fh, 2Ah, 0C2h  ; cvtsi2sd xmm0,rdx
        emit 66h, 0Fh, 14h, 0C0h        ; unpcklpd xmm0,xmm0
        emit 0Fh, 57h, 0C9h             ; xorps xmm1,xmm1
        emit 0F2h, 48h, 0Fh, 2Ah, 0C9h  ; cvtsi2sd xmm1,rcx
        emit 66h, 0Fh, 14h, 0C9h        ; unpcklpd xmm1,xmm1
        emit 66h, 0Fh, 58h, 0Dh         ; addpd xmm1,first
        emit_near CM_FIRST2
        emit 0Fh, 57h, 0EDh             ; xorps xmm5,xmm5
        emit 0F2h, 48h, 0Fh, 2Ah, 0E8h  ; cvtsi2sd xmm5,rax
        emit 66h, 0Fh, 14h, 0EDh        ; unpcklpd xmm5,xmm5
        mov r15, rdi
        emit 66h, 0Fh, 58h, 0Dh         ; addpd xmm1,next
        emit_near CM_NEXT2
        emit 0Fh, 28h, 0D0h             ; movaps xmm2,xmm0
        emit 66h, 0Fh, 5Eh, 0D1h        ; divpd xmm2,xmm1
        emit 0Fh, 28h, 1Dh              ; movaps xmm3,2^52
        emit_near CM_ROUND
        emit 66h, 0Fh, 58h, 0DAh        ; addpd xmm3,xmm2
        emit 66h, 0Fh, 5Ch, 1Dh         ; subpd xmm3,2^52
        emit_near CM_ROUND
        emit 66h, 0Fh, 0C2h, 0DAh, 4    ; cmpneqpd xmm3,xmm2
        emit 0Fh, 28h, 0E1h             ; movaps xmm4,xmm1
        cmp [comma_square], 2
        jne .plain2
        emit 66h, 0Fh, 59h, 0E4h        ; mulpd xmm4,xmm4
.plain2:
        call .way
        emit 66h, 0Fh, 0C2h, 0E5h, al   ; cmpltpd or cmplepd xmm4,xmm5
        emit 0Fh, 54h, 0DCh             ; andps xmm3,xmm4
        emit 66h, 0Fh, 50h, 0C3h        ; movmskpd eax,xmm3
        mov ecx, 3
        call .repeat
        emit 66h, 0Fh, 50h, 0CCh        ; movmskpd ecx,xmm4
        emit 0F2h, 48h, 0Fh, 2Ch, 0D1h  ; cvttsd2si rdx,xmm1
        pop rcx
        call patch                      ; ------- eax = the first one with news, rdx = the first d of them
        emit 4Ch, 69h, 0C0h             ; imul r8,rax,step
        mov eax, [comma_step]
        emit_d eax
        emit 41h, 89h, 0C1h             ; mov r9d,eax
        emit 4Ch, 01h, 0C2h             ; add rdx,r8
        emit 48h, 8Dh, 04h, 95h         ; lea rax,[rdx*4]
        emit_d 0
        mov ecx, [r13+V_SLOT]
        mov eax, [r13+V_REG]
        call emit_store_at
        emit 49h, 89h, 0C0h             ; mov r8,rax
        emit 4Ch, 2Bh, 83h              ; sub r8,[rbx+door] : what they moved
        mov eax, [comma_slot]
        emit_d eax
        emit 4Ch, 8Bh, 93h              ; mov r10,[rbx+how far]
        mov eax, [comma_slot]
        add eax, 8
        emit_d eax
        emit 4Dh, 01h, 0D2h             ; add r10,r10
        emit 41h, 0BBh                  ; mov r11d,one turn
        mov ebx, [comma_step]
        shl ebx, 2
        emit_d ebx
        imul ebx, ebx, COMMA_GAIN
        emit 49h, 81h, 0F8h             ; cmp r8,gain
        emit_d ebx
        emit 4Dh, 0Fh, 4Dh, 0D3h        ; cmovge r10,r11
        emit 4Ch, 89h, 93h              ; mov [rbx+how far],r10
        mov eax, [comma_slot]
        add eax, 8
        emit_d eax
        emit 49h, 01h, 0C2h             ; add r10,rax
        emit 4Ch, 89h, 93h              ; mov [rbx+door],r10
        mov eax, [comma_slot]
        emit_d eax
        cmp [comma_open], 0             ; now, where to
        jne .open
        cmp [comma_asks], 0
        jne .out                        ; found or past the end, it is over
        mov dl, 83h                     ; jnc : past the end, it is over
        call .past
        jmp .turn
.open:  cmp [comma_asks], 0
        je .turn
        mov dl, 82h                     ; jc : if it is not past the end, it was found
        call .past
.turn:  emit 0E9h
        mov ecx, [comma_turn]
        call emit_link
        mov [comma_turn], ecx
        jmp .never
.out:   emit 0E9h
        mov ecx, [comma_end]
        call emit_link
        mov [comma_end], ecx
.never:
        mov ecx, [comma_never]          ; some number is not for them: the door goes away for good
        call patch
        emit 48h, 0B8h                  ; mov rax,never
        mov rax, 7FFFFFFFFFFFFFFFh
        mov [rdi], rax
        add rdi, 8
        emit 48h, 89h, 83h              ; mov [rbx+door],rax
        mov eax, [comma_slot]
        emit_d eax
        mov [cmp_end], 0
        mov [load_end], 0
        mov [flags_end], 0
        jmp forget

.past:  emit 44h, 0Fh, 0A3h, 0C9h       ; bt ecx,r9d : is it before the end?
        emit 0Fh, dl
        mov ecx, [comma_end]
        call emit_link
        mov [comma_end], ecx
        ret

.load:                                  ; rdx = variable, or 0 and rax = number -> code that takes it to rax
        test rdx, rdx
        jnz .variable
        shl rax, 2
        emit 48h, 0B8h                  ; mov rax,number
        mov [rdi], rax
        add rdi, 8
        ret
.variable:
        mov eax, [rdx+V_REG]
        test eax, eax
        jnz .register
        emit 48h, 8Bh, 83h              ; mov rax,[rbx+slot]
        mov eax, [rdx+V_SLOT]
        emit_d eax
        ret
.register:
        mov ecx, eax
        shr ecx, 3
        shl ecx, 2
        or cl, 48h
        and al, 7
        shl al, 3
        or al, 0C0h
        emit cl, 89h, al                ; mov rax,reg
        ret
.to_turn:                               ; cl = second byte of the jump
        emit 0Fh, cl
        mov ecx, [comma_turn]
        call emit_link
        mov [comma_turn], ecx
        ret
.to_never:
        emit 0Fh, cl
        mov ecx, [comma_never]
        call emit_link
        mov [comma_never], ecx
        ret
.to_wide:
        emit 0Fh, 83h                   ; jae
        mov ecx, r14d
        call emit_link
        mov r14d, ecx
        ret
.from_here:                             ; the door is no longer needed: from where they start
        emit 48h, 89h, 8Bh              ; mov [rbx+door],rcx
        mov eax, [comma_slot]
        emit_d eax
        ret
.numbers_of:
        emit 48h, 0C1h, 0E9h, 2         ; shr rcx,2
        emit 48h, 0C1h, 0EAh, 2         ; shr rdx,2
        emit 48h, 0C1h, 0E8h, 2         ; shr rax,2
        ret
.way:   mov al, 1                       ; H<
        cmp [comma_way], 0Ch
        je .chosen
        mov al, 2                       ; H<=
.chosen:
        ret
.repeat:                                ; cl = all of them without news; r15 = where they move
        emit 83h, 0F8h, cl              ; cmp eax,all
        mov rax, r15
        sub rax, rdi
        sub eax, 2
        emit 74h, al                    ; je
        emit 83h, 0F0h, cl              ; xor eax,all
        emit 0Fh, 0BCh, 0C0h            ; bsf eax,eax
        ret
