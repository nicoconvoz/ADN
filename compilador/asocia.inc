; The mother associates: an idea of Nicolas Astorga. Nobody tells her what the lists are. She works out everything with everything,
; the simplest first, until a list turns out to come from the others:
;       precio 1200 1850 9400 A
;       cantidad 40 25 6 A
;       importe 48000 46250 56400 A             importe es precio por cantidad
; or until something is always the same: from 1982 to 1987 and from 1987 to 1992 it changes 5.
;
; What makes it a finding, and not a coincidence:
; - The list is not in the operation that makes it, not even through what she learned. So nothing is told twice, the other way around.
; - What is always the same is not so for her twin, who has numbers of luck, as big as hers. There are four of them. If it is, that is plain arithmetic.
; - It has to be harder than everything she tried until then. One number of a list says as much as how many numbers of its size
;   there are, counting only the multiples of what the whole list shares; if it is always the same, no more than what the twin gives.
; Measured with 4152 seeds that hide nothing: with SURE = 7 she made up something in 2. Of 631 that did hide something, she found all.
;
; That also says what can be added. Each list is a thing, and two are the same if their names begin with the same word, or if she
; learned it from the numbers. Only equal things are added, a product joins different ones, and a division takes them apart.

K_VAL   = 0                     ; what she knows of a list of numbers: its values, 0 if they do not fit
K_STEP  = 8                     ; what all of them share, a number
K_SAYS  = 24                    ; how many different ones there could be
K_BITS  = 32
K_KIND  = 40                    ; what it is made of: how many times each list, a byte for each one
K_FACT  = 48                    ; the cells where it was learned, 0 if it does not come from others
K_CELL  = 56
K_FIXED = 60                    ; 1 = there is already something that is always the same in it
K_TWIN  = 64                    ; the values of the twins
K_SIZE  = 128
L_CELLS = 0                     ; something learned
L_CELL  = 8
L_WHICH  = 12                    ; -1 if it is always the same
L_SIZE  = 16
TWINS   = 4                     ; up to 8; with 2 the weak evidence depended too much on the draw (criterion)
SURE    = 7                     ; bits: one coincidence in 128
MOST_TRIED = 4000000            ; half a second (criterion)
SEEN       = 131072            ; places for what she has seen, twice as many as she keeps
MOST_KEPT  = 65536              ; associations that go on to the second round (criterion)

; ---------------------------------------------------------------- memory that is given back all at once

hold:                                   ; rcx = bytes -> rax
        mov rax, [held]
        add rcx, rax
        cmp rcx, [held_end]
        ja .more
        mov [held], rcx
        ret
.more:  sub rcx, rax
        push rcx
        mov rax, [held_end]
        sub rax, [hold_base]
        lea rcx, [rcx+rax*2+100000h]    ; the next one is twice as big, and it is the one that stays
        push rcx
        call reserve
        pop rdx rcx
        mov [hold_base], rax
        add rdx, rax
        mov [held_end], rdx
        add rcx, rax
        mov [held], rcx
        ret

; ---------------------------------------------------------------- exact numbers: numerator and denominator, of 64 bits

work:                                   ; ax = letter, r8 and r9 -> numbers, r10 -> the result. Carry set if she cannot tell
        push rbx rsi
        mov rbx, [r8]
        mov rcx, [r8+8]
        mov rsi, [r9]
        mov r11, [r9+8]
        cmp ax, 'BO'
        je .times
        cmp ax, 'JO'
        je .over
        cmp ax, 'OJ'
        je .rest
        cmp ax, 'JB'
        jne .sum
        neg rsi
.sum:   cmp rcx, 1
        jne .cross
        cmp r11, 1
        jne .cross
        add rbx, rsi
        jo .no
        jmp .store
.cross: imul rbx, r11
        jo .no
        imul rsi, rcx
        jo .no
        add rbx, rsi
        jo .no
        imul rcx, r11
        jo .no
        jmp .reduce
.times: imul rbx, rsi
        jo .no
        imul rcx, r11
        jo .no
        jmp .reduce
.over:  test rsi, rsi
        jz .no
        imul rbx, r11
        jo .no
        imul rcx, rsi
        jo .no
        test rcx, rcx
        jns .reduce
        neg rbx
        jo .no
        neg rcx
        jo .no
        jmp .reduce
.rest:  test rsi, rsi
        jz .no
        mov rax, rbx
        imul rax, r11
        jo .no
        mov r8, rcx
        imul r8, rsi
        jo .no
        cmp r8, -1
        je .minus
        cqo
        idiv r8
        neg rax
.minus: imul rsi, rax                   ; less so many times the other one
        jo .no
        jmp .sum
.reduce:
        cmp rcx, 1
        je .store
        mov rax, rbx
        neg rax
        cmovs rax, rbx
        mov r8, rcx
.gcd:   xor edx, edx
        div r8
        mov rax, r8
        mov r8, rdx
        test r8, r8
        jnz .gcd
        mov r8, rax
        mov rax, rbx
        cqo
        idiv r8
        mov rbx, rax
        mov rax, rcx
        xor edx, edx
        div r8
        mov rcx, rax
.store: mov [r10], rbx
        mov [r10+8], rcx
        clc
        jmp .end
.no:    stc
.end:   pop rsi rbx
        ret

rows_left:                              ; ecx = rows, rbx = gene -> ecx = the ones it leaves
        mov al, [rbx+N_GENE+3]
        cmp al, '='
        je .end
        cmp al, '-'
        je .less
        shr ecx, 1
        cmp al, '/'
        je .end
        mov ecx, 1
.end:   ret
.less:  dec ecx
        ret

; What a gene does is in its first line: each letter has one gene for each way of leaving rows, and one more that takes two cells.
compute:                                ; rbx = gene, rsi = values, ecx = rows, rdi = values of the other cell -> rax, 0 if she cannot tell
        push rbp rbx rsi rdi r12 r13 r14 r15
        test rsi, rsi
        jz .unknown
        cmp dword [rbx+N_GTWO], 0
        je .known
        test rdi, rdi
        jz .unknown
.known: mov r15d, ecx
        call rows_left
        mov r13d, ecx
        shl ecx, 4
        call hold
        mov r14, rax
        mov r10, rax
        mov r12d, 16                    ; from one number to the next, in each one
        mov ebp, 16
        cmp dword [rbx+N_GTWO], 0
        jne .run
        mov al, [rbx+N_GENE+3]
        cmp al, '-'
        je .near
        cmp al, '/'
        je .ends
        cmp al, '1'
        je .whole
        mov ax, [rbx+N_GENE]
        cmp ax, 'BO'
        je .square
        cmp ax, 'JB'
        je .missing
        cmp ax, 'JO'
        je .share
        cmp ax, 'OJ'
        je .twos
        movups xmm0, xword [rsi]              ; each one with the sum of the ones before
        movups xword [r14], xmm0
        mov rdi, r14
        add rsi, 16
        add r10, 16
        dec r13d
        jmp .run
.near:  mov rdi, rsi
        add rsi, 16
        jmp .run
.ends:  mov rdi, rsi
        lea eax, [r15-1]
        shl rax, 4
        add rsi, rax
        mov r12, -16
        jmp .run
.square:
        mov rdi, rsi
        jmp .run
.twos:  lea rdi, [number_two]
        xor ebp, ebp
        jmp .run
.missing:
        mov rdi, rsi                    ; the greatest one less each one
        mov r8, rsi
.greatest:
        mov rax, [rsi]
        imul qword [r8+8]
        mov r9, rax
        mov r11, rdx
        mov rax, [r8]
        imul qword [rsi+8]
        cmp rax, r9
        sbb rdx, r11
        jge .not_greater
        mov r8, rsi
.not_greater:
        add rsi, 16
        dec r15d
        jnz .greatest
        mov rsi, r8
        xor r12d, r12d
        jmp .run
.share: call .total
        jc .no
        mov [share_start], r14
        mov r15, rsi
.part:  mov ax, 'BO'
        mov r8, r15
        lea r9, [number_hundred]
        mov r10, r14
        call work
        jc .no
        mov ax, 'JO'
        mov r8, r14
        lea r9, [whole]
        mov r10, r14
        call work
        jc .no
        add r15, 16
        add r14, 16
        dec r13d
        jnz .part
        mov rax, [share_start]
        jmp .end
.whole: call .total
        jc .no
        movups xmm0, xword [whole]
        movups xword [r14], xmm0
        cmp word [rbx+N_GENE], 'BJ'
        je .good
        mov [number_rows], r15
        mov ax, 'JO'
        mov r8, r14
        lea r9, [number_rows]
        mov r10, r14
        call work
        jc .no
        jmp .good
.run:   mov ax, [rbx+N_GENE]
        mov r8, rsi
        mov r9, rdi
        call work
        jc .no
        add rsi, r12
        add rdi, rbp
        add r10, 16
        dec r13d
        jnz .run
.good:  mov rax, r14
.end:   pop r15 r14 r13 r12 rdi rsi rbx rbp
        ret
.no:    mov [held], r14
.unknown:
        xor eax, eax
        jmp .end
.total:                                 ; -> [whole]
        push rsi
        movups xmm0, xword [rsi]
        movups xword [whole], xmm0
        mov r12d, r15d
.one:   dec r12d
        jz .added
        add rsi, 16
        mov ax, 'BJ'
        mov r8, rsi
        lea r9, [whole]
        mov r10, r9
        call work
        jnc .one
.added: pop rsi
        ret

; ---------------------------------------------------------------- the values of the seed

part_blank:
        lodsb
        cmp al, 0
        je .end
        cmp al, ' '
        jbe part_blank
.end:   dec rsi
        ret

part:                                   ; ecx = 0 a sum, 1 a product, 2 one value; rsi = text, rdi -> number. eax = 1 if it is DEC
        push rbx r12 r13 r14
        mov r12d, ecx
        mov r14, rdi
        xor r13d, r13d
        cmp ecx, 2
        je .single
        inc ecx
        call part
        jc .end
        mov r13d, eax
.more:  call part_blank
        mov bx, [rsi]
        test r12d, r12d
        jnz .products
        cmp bx, 'BJ'
        je .sign
        cmp bx, 'JB'
        je .sign
        jmp .good
.products:
        cmp bx, 'BO'
        je .sign
        cmp bx, 'JO'
        je .sign
        cmp bx, 'OJ'
        jne .good
.sign:  add rsi, 2
        mov ecx, 16
        call hold
        push rax
        mov rdi, rax
        lea ecx, [r12+1]
        call part
        pop r9
        jc .end
        or r13d, eax
        mov ax, bx
        mov r8, r14
        mov r10, r14
        call work
        jc .end
        cmp bx, 'JO'
        jne .more
        test r13d, r13d
        jnz .more
        mov rax, [r14]                  ; between whole numbers it cuts
        cqo
        idiv qword [r14+8]
        mov [r14], rax
        mov qword [r14+8], 1
        jmp .more
.single:
        call part_blank
        cmp byte [rsi], '('
        je .open
        cmp word [rsi], 'JB'
        je .negative
        xor eax, eax
        mov ecx, 1
        cmp byte [rsi], '-'
        jne .first
        inc rsi
        inc r12d                        ; 3 = below zero
.first: movzx edx, byte [rsi]
        sub edx, '0'
        cmp edx, 9
        ja .no                          ; RZ, DEC, a comment: she leaves that list alone
.digit: movzx edx, byte [rsi]
        cmp edx, '.'
        je .point
        sub edx, '0'
        cmp edx, 9
        ja .digits
        inc rsi
        imul rax, 10
        jo .no
        add rax, rdx
        jo .no
        test r13d, r13d
        jz .digit
        imul rcx, 10
        jo .no
        jmp .digit
.point: inc rsi
        mov r13d, 1
        jmp .digit
.digits:
        cmp r12d, 3
        jne .above
        neg rax
.above: mov [r14], rax
        mov [r14+8], rcx
        mov ax, 'BO'
        mov r8, r14
        lea r9, [number_one]
        mov r10, r14
        call work
        jc .end
        jmp .good
.negative:
        add rsi, 2
        mov ecx, 2
        mov rdi, r14
        call part
        jc .end
        neg qword [r14]
        jmp .done
.open:  inc rsi
        xor ecx, ecx
        mov rdi, r14
        call part
        jc .end
        mov r13d, eax
        call part_blank
        cmp byte [rsi], ')'
        jne .no
        inc rsi
.good:  mov eax, r13d
.done:  clc
.end:   pop r14 r13 r12 rbx
        ret
.no:    stc
        jmp .end

read_values:                            ; -> [knows]
        mov ecx, [nable]
        shl rcx, 7
        call reserve
        mov [knows], rax
        mov rbx, rax
        xor r12d, r12d
.list:  mov rax, [able]
        mov eax, [rax+r12*4]
        shl rax, 5
        add rax, [strand]
        mov r13, rax
        mov ecx, [r13+D_COUNT]
        shl rcx, 4
        call hold
        mov r14, rax
        xor r15d, r15d
.value: mov eax, [r13+D_FIRST]
        add eax, r15d
        shl rax, 4
        add rax, [items]
        mov rsi, [rax+E_PTR]
        mov rdi, r15
        shl rdi, 4
        add rdi, r14
        mov ecx, 2
        call part
        jc .next
        inc r15d
        cmp r15d, [r13+D_COUNT]
        jb .value
        mov [rbx+K_VAL], r14
        call says_how
.next:  mov ecx, [nable]                ; what it is made of: the first list that begins with the same word
        add ecx, 15
        and ecx, -16
        call hold
        mov [rbx+K_KIND], rax
        push rax
        mov rdi, rax
        mov ecx, [nable]
        xor eax, eax
        rep stosb
        xor r15d, r15d
.other: mov rax, [able]
        mov eax, [rax+r15*4]
        shl rax, 5
        add rax, [strand]
        mov rsi, [rax+D_PTR]
        mov r8d, [rax+D_LEN]
        mov rdi, [r13+D_PTR]
        mov r9d, [r13+D_LEN]
.letter:
        xor eax, eax                    ; its end and _ are the same
        xor edx, edx
        sub r8d, 1
        jc .one_ends
        lodsb
        cmp al, '_'
        jne .one_ends
        xor eax, eax
.one_ends:
        sub r9d, 1
        jc .two_ends
        mov dl, [rdi]
        inc rdi
        cmp dl, '_'
        jne .two_ends
        xor edx, edx
.two_ends:
        cmp eax, edx
        jne .not_same
        test eax, eax
        jnz .letter
        pop rax
        mov byte [rax+r15], 1
        add rbx, K_SIZE
        inc r12d
        cmp r12d, [nable]
        jb .list
        ret
.not_same:
        inc r15d
        jmp .other

says_how:                                ; the list rbx, with r15d numbers in r14 -> what they share, and how much each one says
        push r12 r13
        mov qword [rbx+K_STEP], 1
        mov qword [rbx+K_STEP+8], 1
        mov qword [rbx+K_SAYS], 1
        mov qword [rbx+K_BITS], 0
        mov r13d, 1                     ; the smallest denominator for all
        xor ecx, ecx
.denominator:
        mov rdx, rcx
        shl rdx, 4
        mov r8, [r14+rdx+8]
        mov rax, r13
        call gcd
        mov r9, rax
        mov rax, r13
        xor edx, edx
        div r9
        imul rax, r8
        jo .end
        mov r13, rax
        inc ecx
        cmp ecx, r15d
        jb .denominator
        xor r12d, r12d                  ; what divides all
        xor ecx, ecx
.share: mov r9, rcx
        shl r9, 4
        mov rax, r13
        xor edx, edx
        div qword [r14+r9+8]
        imul rax, [r14+r9]
        jo .end
        mov r8, rax
        neg r8
        cmovs r8, rax
        mov rax, r12
        call gcd
        mov r12, rax
        inc ecx
        cmp ecx, r15d
        jb .share
        test r12, r12
        jz .fixed
        mov [rbx+K_STEP], r12
        mov [rbx+K_STEP+8], r13
        xor ecx, ecx
.says:  mov r9, rcx
        shl r9, 4
        mov rax, r13
        xor edx, edx
        div qword [r14+r9+8]
        imul rax, [r14+r9]
        cqo
        idiv r12
        mov rdx, rax
        neg rdx
        cmovs rdx, rax
        cmp rdx, [rbx+K_SAYS]
        jbe .not_more
        mov [rbx+K_SAYS], rdx
.not_more:
        inc ecx
        cmp ecx, r15d
        jb .says
        mov rax, [rbx+K_SAYS]
        call log2
        movsd [rbx+K_BITS], xmm0
        mov rsi, r14
        mov ecx, r15d
        call all_same
        jne .end
.fixed: mov dword [rbx+K_FIXED], 1
.end:   pop r13 r12
        ret

gcd:                                    ; rax and r8 -> rax. Preserves r8
        push r8
        test rax, rax
        jz .second
.next:  test r8, r8
        jz .end
        xor edx, edx
        div r8
        mov rax, r8
        mov r8, rdx
        jmp .next
.second:
        mov rax, r8
.end:   pop r8
        ret

log2:                                   ; rax -> xmm0
        sub rsp, 8
        mov [rsp], rax
        fld1
        fild qword [rsp]
        fyl2x
        fstp qword [rsp]
        movsd xmm0, [rsp]
        add rsp, 8
        ret

all_same:                               ; rsi = values, ecx = rows -> zero flag
        mov rax, [rsi]
        mov rdx, [rsi+8]
.next:  dec ecx
        jz .end
        add rsi, 16
        cmp rax, [rsi]
        jne .end
        cmp rdx, [rsi+8]
        je .next
.end:   ret

equal_values:                           ; rsi and rdi = values, ecx = rows -> zero flag
        push rsi rdi
        add ecx, ecx
        repe cmpsq
        pop rdi rsi
        ret

; ---------------------------------------------------------------- the twin

make_twins:
        xor r15d, r15d
.twin:  xor r12d, r12d
        mov rbx, [knows]
.list:  mov qword [rbx+K_TWIN+r15], 0
        cmp qword [rbx+K_VAL], 0
        je .next
        mov rax, [able]
        mov eax, [rax+r12*4]
        shl rax, 5
        add rax, [strand]
        mov r13d, [rax+D_COUNT]
        mov ecx, r13d
        shl rcx, 4
        call hold
        mov r14, rax
        mov rsi, [rbx+K_VAL]
        mov rdi, rax
.value: mov rcx, [rbx+K_SAYS]
        mov eax, 2
        cmp rcx, rax
        cmovb rcx, rax
        mov eax, 80000000h
        cmp rcx, rax
        cmova rcx, rax
        call draw
        mov eax, eax
        inc rax
        cmp qword [rsi], 0
        jge .above
        neg rax
.above: mov [rdi], rax
        mov qword [rdi+8], 1
        mov ax, 'BO'
        mov r8, rdi
        lea r9, [rbx+K_STEP]
        mov r10, rdi
        call work
        jc .next
        add rsi, 16
        add rdi, 16
        dec r13d
        jnz .value
        mov [rbx+K_TWIN+r15], r14
.next:  add rbx, K_SIZE
        inc r12d
        cmp r12d, [nable]
        jb .list
        add r15d, 8
        cmp r15d, TWINS*8
        jb .twin
        ret

twin_value:                             ; the cell ecx of r14, with the numbers of the twin r15 -> rax, 0 if she cannot tell
        push rbx rsi rdi r12 r14
        mov ebx, ecx
        shl rbx, 7
        add rbx, r14
        mov r12, [rbx+C_GENE]
        test r12, r12
        jnz .gene
        mov eax, [rbx+C_NUM]
        shl rax, 7
        add rax, [knows]
        mov r14, [rax+K_FACT]
        test r14, r14
        jz .own
        mov ecx, [rax+K_CELL]           ; it comes from others, in the twin as well
        call twin_value
        jmp .end
.own:   mov rax, [rax+K_TWIN+r15]
        jmp .end
.gene:  mov ecx, [rbx+C_FROM]
        call twin_value
        test rax, rax
        jz .end
        mov rsi, rax
        xor edi, edi
        mov ecx, [rbx+C_MATE]
        cmp ecx, -1
        je .alone
        call twin_value
        test rax, rax
        jz .end
        mov rdi, rax
.alone: mov eax, [rbx+C_FROM]
        shl rax, 7
        mov ecx, [r14+rax+C_ROWS]
        mov rbx, r12
        call compute
.end:   pop r14 r12 rdi rsi rbx
        ret

walk:                                   ; the lists that the cell ecx of r14 comes from; edx = one of them, that is looked for
        push rbx r14
        mov ebx, ecx
        shl rbx, 7
        add rbx, r14
        cmp qword [rbx+C_GENE], 0
        je .list
        mov ecx, [rbx+C_FROM]
        call walk
        mov ecx, [rbx+C_MATE]
        cmp ecx, -1
        je .end
        call walk
        jmp .end
.list:  mov eax, [rbx+C_NUM]
        cmp eax, edx
        jne .not_that
        mov [walk_loop], 1
.not_that:
        mov ecx, eax
        shl rax, 7
        add rax, [knows]
        cmp [walk_deep], 0
        jne .deeper
        cmp ecx, [walk_last]
        jle .not_last
        mov [walk_last], ecx
.not_last:
        movsd xmm0, [rax+K_BITS]
        minsd xmm0, [walk_bits]
        movsd [walk_bits], xmm0
        cmp [walk_fix], 0
        je .not_fix
        mov dword [rax+K_FIXED], 1
.not_fix:
        cmp dword [rax+K_FIXED], 0
        jne .deeper
        cmp qword [rax+K_FACT], 0
        jne .deeper
        mov [walk_free], 1
.deeper:
        mov r14, [rax+K_FACT]
        test r14, r14
        jz .end
        inc [walk_deep]
        mov ecx, [rax+K_CELL]
        call walk
        dec [walk_deep]
.end:   pop r14 rbx
        ret

walk_all:                               ; ecx = cell, edx = list
        mov [walk_last], -1
        mov [walk_loop], 0
        mov [walk_free], 0
        mov rax, 7FF0000000000000h
        mov [walk_bits], rax
        jmp walk

; ---------------------------------------------------------------- the search

needed:                                 ; -> xmm0 = bits that a coincidence needs by now
        mov eax, [tried]
        mov ecx, [nable]
        imul rax, rcx
        call log2
        addsd xmm0, [sure]
        ret

coincide:                               ; the cell r12d of r14: carry set if there is something to learn from it
        push rbx rsi rdi r12 r13 r15
        inc [tried]
        mov ebx, r12d
        shl rbx, 7
        add rbx, r14
        cmp dword [rbx+C_ROWS], 2
        jb .no
        mov ecx, r12d
        mov edx, -1
        call walk_all
        xor r13d, r13d
        mov rdi, [knows]
.list:  cmp qword [rdi+K_FACT], 0
        jne .next
        cmp qword [rdi+K_VAL], 0
        je .next
        cmp [pass], 0                   ; first, if it comes from the ones written before it
        jne .any
        cmp [walk_last], r13d
        jge .next
.any:   mov eax, r13d
        shl rax, 7
        mov ecx, [rbx+C_ROWS]
        cmp ecx, [r14+rax+C_ROWS]
        jne .next
        push rdi
        mov rsi, [rbx+C_VAL]
        mov rdi, [rdi+K_VAL]
        call equal_values
        pop rdi
        jne .next
        mov ecx, r12d
        mov edx, r13d
        call walk_all
        cmp [walk_loop], 0
        jne .next
        cvtsi2sd xmm1, dword [rbx+C_ROWS]
        mulsd xmm1, [rdi+K_BITS]
        call needed
        comisd xmm1, xmm0
        jb .next
        mov [rdi+K_FACT], r14           ; it cannot be plain arithmetic: that list is not in the operation
        mov [rdi+K_CELL], r12d
        jmp .learned
.next:  add rdi, K_SIZE
        inc r13d
        cmp r13d, [nable]
        jb .list
        ; is it always the same?
        cmp [pass], 0
        je .no
        cmp qword [rbx+C_GENE], 0
        je .no
        mov rsi, [rbx+C_VAL]
        cmp qword [rsi], 0              ; everything by zero is zero, it says nothing: without this, 106 of 1600
        je .no
        mov ecx, [rbx+C_ROWS]
        call all_same
        jne .no
        mov ecx, r12d
        mov edx, -1
        call walk_all
        cmp [walk_free], 0
        je .no
        mov [vary], 0
        xor r15d, r15d
.vary:  mov ecx, r12d
        call twin_value
        test rax, rax
        jz .no
        mov rsi, rax
        mov rdi, rax
        mov ecx, [rbx+C_ROWS]
        call all_same
        je .no
        mov ecx, [rbx+C_ROWS]
.size:  mov rax, [rdi]                  ; how big: log2 (1 + n/d) + log2 d
        mov rdx, rax
        neg rdx
        cmovs rdx, rax
        mov rax, rdx
        add rax, [rdi+8]
        call log2
        addsd xmm0, [vary]
        movsd [vary], xmm0
        add rdi, 16
        dec ecx
        jnz .size
        add r15d, 8
        cmp r15d, TWINS*8
        jb .vary
        mov eax, [rbx+C_ROWS]
        shl eax, 2                      ; TWINS
        cvtsi2sd xmm3, eax
        shr eax, 2
        movsd xmm2, [vary]
        divsd xmm2, xmm3
        minsd xmm2, [walk_bits]
        dec eax
        cvtsi2sd xmm3, eax
        mulsd xmm2, xmm3
        call needed
        comisd xmm2, xmm0
        jb .no
        mov [walk_fix], 1
        mov ecx, r12d
        mov edx, -1
        call walk_all
        mov [walk_fix], 0
        mov r13d, -1
.learned:
        mov eax, [nfacts]
        shl rax, 4
        add rax, [facts]
        mov [rax+L_CELLS], r14
        mov [rax+L_CELL], r12d
        mov [rax+L_WHICH], r13d
        inc [nfacts]
        stc
        jmp .end
.no:    clc
.end:   pop r15 r13 r12 rdi rsi rbx
        ret

learn:                                  ; -> [facts], [nfacts], and what each list is made of
        push rbp rbx rsi rdi r12 r13 r14 r15
        call read_values
        mov ecx, [nable]
        shl rcx, 5
        call reserve
        mov [facts], rax
.again: call make_twins
        mov [tried], 0
        mov eax, [nable]                ; the lists, and what comes from them in one step
        lea rcx, [rax*4+rax+13]
        imul rcx, rax
        mov edx, MOST_KEPT
        cmp rcx, rdx
        cmova rcx, rdx
        cmp rcx, rax
        cmovb rcx, rax
        mov [kept_room], ecx
        inc rcx
        shl rcx, 7
        call reserve
        mov r14, rax
        mov [cells], rax
        call first_cells
        mov eax, [nable]
        mov [kept], eax
        mov [pass], 0
.lists: xor r12d, r12d
.one:   mov eax, r12d
        shl rax, 7
        cmp qword [r14+rax+C_VAL], 0
        je .not_known
        call coincide
        jc .again
.not_known:
        inc r12d
        cmp r12d, [nable]
        jb .one
        inc [pass]
        cmp [pass], 2
        jb .lists
        mov [new_from], 0
        mov [assoc_depth], 1
        call associate
        jc .again
        mov eax, [nable]
        mov [new_from], eax
        mov [assoc_depth], 2
        call associate
        jc .again
        call same_things
        mov rax, [held]                 ; all this stays
        mov [hold_base], rax
        pop r15 r14 r13 r12 rdi rsi rbx rbp
        ret

associate:                              ; every gene, with the first [kept] cells of r14. Carry set if she learned something
        mov eax, [kept]
        mov [old_kept], eax
        mov eax, [tried]
        mov [old_tried], eax
        mov [pass], 0
.pass:  mov eax, [old_tried]
        mov [tried], eax
        mov eax, [old_kept]
        mov [kept], eax
        mov ecx, SEEN*8
        call reserve
        mov [seen], rax
        xor r12d, r12d
.old:   mov eax, r12d
        shl rax, 7
        add rax, r14
        call is_new
        inc r12d
        cmp r12d, [old_kept]
        jb .old
        mov rbx, [genes]
        mov r15d, [ngenes]
.gene:  mov al, [rbx+N_GENE]
        cmp al, 'B'                     ; only the ones that count
        je .counts
        cmp al, 'J'
        je .counts
        cmp al, 'O'
        jne .next_gene
.counts:
        xor r12d, r12d
.cell:  mov eax, r12d
        shl rax, 7
        lea r13, [r14+rax]
        cmp qword [r13+C_VAL], 0
        je .next_cell
        cmp dword [r13+C_ROWS], 2
        jb .next_cell
        cmp [tried], MOST_TRIED
        ja .end
        cmp dword [rbx+N_GTWO], 0
        jne .two
        cmp r12d, [new_from]
        jb .next_cell
        mov ebp, -1
        call try
        jc .learned
        jmp .next_cell
.two:   xor ebp, ebp
        cmp word [rbx+N_GENE], 'BJ'     ; a and b are b and a
        je .after
        cmp word [rbx+N_GENE], 'BO'
        jne .mate
.after: lea ebp, [r12+1]
        cmp ebp, [old_kept]
        jae .next_cell
.mate:  cmp ebp, r12d
        je .next_mate
        cmp r12d, [new_from]
        jae .is_new
        cmp ebp, [new_from]
        jb .next_mate
.is_new:
        mov eax, ebp
        shl rax, 7
        add rax, r14
        cmp qword [rax+C_VAL], 0
        je .next_mate
        mov ecx, [rax+C_ROWS]
        cmp ecx, [r13+C_ROWS]
        jne .next_mate
        cmp [assoc_depth], 2
        jne .worth
        call promises
        jc .next_mate
.worth: call try
        jc .learned
.next_mate:
        inc ebp
        cmp ebp, [old_kept]
        jb .mate
.next_cell:
        inc r12d
        cmp r12d, [old_kept]
        jb .cell
.next_gene:
        add rbx, N_GSIZE
        dec r15d
        jnz .gene
        inc [pass]
        cmp [pass], 2
        jb .pass
.end:   clc
.learned:
        ret

is_new:                                 ; carry set if there is already a cell with the values of the cell rax: it is the same one, disguised
        push rdi
        mov rdx, [rax+C_VAL]
        mov ecx, [rax+C_ROWS]
        test rdx, rdx
        jz .end
        mov rax, GOLD
        shl rcx, 4
        call hash_text
        or rax, 1
        mov rdi, [seen]
        mov rdx, rax
        shr rdx, 20
.place: and edx, SEEN-1
        mov rcx, [rdi+rdx*8]
        cmp rcx, rax
        je .same
        inc edx
        test rcx, rcx
        jnz .place
        dec edx
        mov [rdi+rdx*8], rax
.end:   clc
        pop rdi
        ret
.same:  stc
        pop rdi
        ret

promises:                               ; the gene rbx with r13 and rax: carry clear if its first two rows look like something
        mov rsi, [r13+C_VAL]
        mov rdi, [rax+C_VAL]
        mov ax, [rbx+N_GENE]
        mov r8, rsi
        mov r9, rdi
        lea r10, [two_rows]
        call work
        jc .end
        mov ax, [rbx+N_GENE]
        lea r8, [rsi+16]
        lea r9, [rdi+16]
        lea r10, [two_rows+16]
        call work
        jc .end
        movdqu xmm0, xword [two_rows]
        movdqu xmm1, xword [two_rows+16]
        movdqa xmm2, xmm0
        pcmpeqd xmm2, xmm1
        pmovmskb eax, xmm2
        cmp eax, 0FFFFh
        je .yes
        mov rdx, [knows]
        mov ecx, [nable]
.list:  mov rsi, [rdx+K_VAL]
        test rsi, rsi
        jz .next
        cmp qword [rdx+K_FACT], 0
        jne .next
        mov rax, [rsi]
        cmp rax, [two_rows]
        jne .next
        mov rax, [rsi+16]
        cmp rax, [two_rows+16]
        je .yes
.next:  add rdx, K_SIZE
        dec ecx
        jnz .list
        inc [tried]
        stc
.end:   ret
.yes:   clc
        ret

try:                                    ; the gene rbx with the cell r12d, that is r13, and ebp -> carry set if she learned something
        push rsi rdi
        push [held]
        mov rsi, [r13+C_VAL]
        xor edi, edi
        cmp ebp, -1
        je .alone
        mov eax, ebp
        shl rax, 7
        mov rdi, [r14+rax+C_VAL]
.alone: mov ecx, [r13+C_ROWS]
        call compute
        test rax, rax
        jz .nothing
        mov edx, [kept]
        shl rdx, 7
        add rdx, r14
        mov [rdx+C_GENE], rbx
        mov [rdx+C_VAL], rax
        mov [rdx+C_FROM], r12d
        mov [rdx+C_MATE], ebp
        mov ecx, [r13+C_ROWS]
        call rows_left
        mov [rdx+C_ROWS], ecx
        push r12
        mov r12d, [kept]
        call coincide
        pop r12
        jc .learned
        cmp [assoc_depth], 1
        jne .nothing
        mov eax, [kept]
        cmp eax, [kept_room]
        jae .nothing
        shl rax, 7
        add rax, r14
        call is_new
        jc .nothing
        inc [kept]
        pop rax
        jmp .end
.nothing:
        pop rax
        cmp rax, [hold_base]            ; unless it had to move
        jb .end
        cmp rax, [held_end]
        ja .end
        mov [held], rax
.end:   pop rdi rsi
        clc
        ret
.learned:
        pop rax
        pop rdi rsi
        stc
        ret

; ---------------------------------------------------------------- what things are

same_kind:                              ; rsi and rdi -> zero flag
        push rcx rsi rdi
        mov ecx, [nable]
        repe cmpsb
        pop rdi rsi rcx
        ret

known_kind:                             ; rsi -> zero flag if some list is that
        push rcx rdx rdi
        mov rdx, [knows]
        mov ecx, [nable]
.next:  mov rdi, [rdx+K_KIND]
        call same_kind
        je .end
        add rdx, K_SIZE
        dec ecx
        jnz .next
        test rsp, rsp
.end:   pop rdi rdx rcx
        ret

joined:                                 ; rsi and rdi, eax = 1 joins them and -1 takes the second one from the first -> rax
        push rbx rcx rdx
        mov ebx, eax
        mov ecx, [nable]
        add ecx, 15
        and ecx, -16
        call hold
        xor ecx, ecx
.next:  movzx edx, byte [rdi+rcx]
        imul edx, ebx
        add dl, [rsi+rcx]
        mov [rax+rcx], dl
        inc ecx
        cmp ecx, [nable]
        jb .next
        pop rdx rcx rbx
        ret

kind_after:                             ; rbx = gene, rsi and rdi = what the cells are, rdi = 0 if there is only one -> rax
        mov ax, [rbx+N_GENE]
        cmp ax, 'BO'
        je .joins
        cmp ax, 'JO'
        jne .stays
        cmp byte [rbx+N_GENE+3], '1'
        je .stays
        mov eax, -1
        jmp .both
.joins: mov eax, 1
.both:  test rdi, rdi
        jnz joined
        push rdi
        mov rdi, rsi
        call joined
        pop rdi
        ret
.stays: mov rax, rsi
        ret

same_things:                            ; what was learned says it: what is added is the same thing
        xor r12d, r12d
.fact:  cmp r12d, [nfacts]
        jae .end
        mov eax, r12d
        shl rax, 4
        add rax, [facts]
        mov r13d, [rax+L_WHICH]
        cmp r13d, -1
        je .next
        mov r14, [rax+L_CELLS]
        mov ecx, [rax+L_CELL]
        call thing
        mov rsi, rax
        shl r13, 7
        add r13, [knows]
        mov rdi, [r13+K_KIND]
        call unite
.next:  inc r12d
        jmp .fact
.end:   ret

thing:                                  ; the cell ecx of r14 -> rax = what it is
        push rbx rsi rdi r12
        mov ebx, ecx
        shl rbx, 7
        add rbx, r14
        mov r12, [rbx+C_GENE]
        test r12, r12
        jnz .gene
        mov eax, [rbx+C_NUM]
        shl rax, 7
        add rax, [knows]
        mov rax, [rax+K_KIND]
        jmp .end
.gene:  mov ecx, [rbx+C_FROM]
        call thing
        mov rsi, rax
        xor edi, edi
        mov ecx, [rbx+C_MATE]
        cmp ecx, -1
        je .alone
        call thing
        mov rdi, rax
        cmp word [r12+N_GENE], 'BO'
        je .alone
        cmp word [r12+N_GENE], 'JO'
        je .alone
        call unite
        mov rsi, rax
.alone: mov rbx, r12
        call kind_after
.end:   pop r12 rdi rsi rbx
        ret

unite:                                  ; rsi and rdi are the same thing -> rax
        call same_kind
        mov rax, rsi
        je .end
        xchg rsi, rdi
        call known_kind
        xchg rsi, rdi
        je .second
        xchg rsi, rdi
.second:
        push rsi rbx rcx                ; every list that is rdi is now rsi
        mov rbx, [knows]
        mov ecx, [nable]
        mov rax, rsi
.list:  mov rsi, [rbx+K_KIND]
        call same_kind
        jne .next
        mov [rbx+K_KIND], rax
.next:  add rbx, K_SIZE
        dec ecx
        jnz .list
        pop rcx rbx rsi
.end:   ret
