; The mother cell, an idea of Nicolas Astorga: a big program grows from two small sequences, and every birth is another program.
;       BJ JB BO A                              the shape: which operations it can be made of, not what it will be
;       producto pan leche queso A              the parameters: only lists
;       precio 1200 1850 9400 A
;       cantidad 40 25 6 A
; Each letter asks for genes (madre.adn). A sequence is a row of genes, as long as all of them together. The first cells are
; the lists of numbers. Every cell carries the whole sequence and reads two genes of it, the one in its place and one from the
; other half, or the first ones after them that are for a cell like her, so it divides in two, and each daughter reads on from there. The body depends on nothing but the sequence.
;
; Before growing she associates: what she learns from the numbers says what can be added, and gives names (asocia.inc). A gene that
; would leave one of the lists again keeps quiet, and so does one that could divide by zero.
;
; FV and V in the shape ask for genes that draw and that write. A drawing is a cell too, made of strokes, so other genes turn it,
; mirror it or put it inside itself, and it grows like the numbers do. A sentence is the end of its branch.
;
; It always ends: a gene ends, each division takes one from the life of the daughters, and there are as many as letters in the
; shape. A gene that does not find the other cell it needs, or that repeats another one, keeps quiet.
;
; Where the sequence comes from: two parents, crossed at one point. They are children of the same .exe whose files are still there,
; chosen by luck (suerte.inc), and then luck changes one gene for each parent. Who deletes a child leaves it without descendants.
; That was measured, looking for a total that luck alone finds in 4 of 100 births: keeping the best ones, after 50 births it
; was in 57 of 100. It is not found any earlier the first time.
;
; The child is written next to the .exe, with the hash of its body as its name. So nobody is born twice while that file is there.
; Nothing is overwritten.

E_PTR   = 0                     ; element: its bytes, and whether it needs quotes
E_LEN   = 8
E_BARE  = 12
E_SIZE  = 16
D_PTR   = 0                     ; list of data
D_LEN   = 8
D_LINE  = 12
D_KIND  = 16
D_COUNT = 20
D_FIRST = 24                    ; its first element
D_SIZE  = 32
N_GENE  = 0                     ; gene: letter and what it leaves, name, body
N_GLEN  = 4
N_GNAME = 8
N_GBODY = 16
N_GEND  = 24
N_GTELL = 32                    ; how it is told, up to the end of its line
N_GTLEN = 40
N_GTWO  = 44                    ; 1 = it takes another cell
N_GUSED = 48
N_GSIZE = 64
C_GENE  = 0                     ; cell: its gene, 0 if it is a list
C_FROM  = 8                     ; the cells it comes from
C_MATE  = 12                    ; -1 if there is no other
C_ROWS  = 16
C_NAMES = 20                    ; the cell that gave names to its rows
C_LIFE  = 24
C_POS   = 28                    ; the gene it reads
C_KID   = 32                    ; its daughters are together
C_KIDS  = 36
C_USED  = 40
C_TLEN  = 44                    ; how long is what it says it does
C_LIST  = 48
C_VAL   = 56                    ; its values, 0 if she cannot tell
C_KIND  = 64                    ; what it is made of
C_NUM   = 72                    ; which list it is
C_WHAT  = 80                    ; W_NUMBERS, W_DRAWING or W_TEXT
C_NDNA  = 84                    ; the sequence she carries: all of them the same one, but with a genome
C_DNA   = 88
W_NUMBERS = 0
W_DRAWING = 1
W_TEXT    = 2
C_SIZE  = 128
MOST_CELLS = 200000             ; 8 MB, with 40 bytes for each one
TRIES   = 1000                  ; without anyone new, one comes back (criterion)

conceive:
        call rewind
        call shape_letter
        jne .none
        cmp [tok], K_OJ
        jbe .seed                       ; no program starts like that. With FV or V, only if it goes on as a shape
.shape: call next_token
        call shape_letter
        je .shape
        cmp [tok], K_A
        jne .none
        call rewind
.seed:
        push rsi
        call read_genes
        pop rsi
        call read_shape
        call read_lists
        call translate
        call check_lists
        mov rax, GOLD
        cmp [genome], 0
        jne .no_luck                    ; the genome says it all
        call toss
        mov rax, [luck]
.no_luck:
        mov rdx, [src]
        mov rcx, [src_len]
        call hash_text
        mov [luck], rax
        call learn
        mov ecx, MOST_CELLS*C_SIZE
        call reserve
        mov [cells], rax
        call unborn
        mov rax, [child]
        mov [src], rax
        mov rax, [child_len]
        mov [src_len], rax
        mov [nested], 1
.none:  ret

shape_letter:                           ; zero flag if the current token can be in a shape -> ax = its two letters
        mov rax, [tok_ptr]
        movzx eax, word [rax]
        cmp [tok], K_V
        jne .not_v
        mov eax, 'V '
        ret
.not_v: cmp [tok], K_F
        jne .count
        cmp [tok_len], 2
        jne .end
        cmp eax, 'FV'
.end:   ret
.count: cmp [tok], K_BJ
        jb .end
        cmp [tok], K_OJ
        ja .end
        cmp eax, eax
        ret

; ---------------------------------------------------------------- the genes, and the two sequences

read_genes:                             ; mother_text -> [genes], [ngenes], [last_gene] = how it ends
        mov ecx, MOTHER_SIZE
        shl rcx, 3                      ; far more than there are
        call reserve
        mov [genes], rax
        mov rdi, rax
        xor r8d, r8d
        lea rsi, [mother_text]
        lea r9, [mother_text+MOTHER_SIZE]
.line:  cmp rsi, r9
        jae .end
        cmp byte [rsi], '@'
        jne .skip
        test r8d, r8d
        jz .first
        mov [rdi-N_GSIZE+N_GEND], rsi
.first: mov eax, [rsi+1]                ; "BJ -"
        mov [rdi], eax
        add rsi, 6
        mov [rdi+N_GNAME], rsi
.name:  inc rsi
        cmp byte [rsi], ' '
        jae .name
        mov rax, rsi
        sub rax, [rdi+N_GNAME]
        mov [rdi+N_GLEN], eax
        call .end_line
        mov [rdi+N_GTELL], rsi
.told:  cmp word [rsi], '@y'
        jne .not_two
        mov dword [rdi+N_GTWO], 1
.not_two:
        inc rsi
        cmp byte [rsi], ' '
        jae .told
        mov rax, rsi
        sub rax, [rdi+N_GTELL]
        mov [rdi+N_GTLEN], eax
        call .end_line
        mov [rdi+N_GBODY], rsi
        dec rsi
        add rdi, N_GSIZE
        inc r8d
.skip:  cmp byte [rsi], 10
        lea rsi, [rsi+1]
        jne .skip
        jmp .line
.end:   sub rdi, N_GSIZE
        mov [rdi+N_GEND], r9
        mov [ngenes], r8d
        ret
.end_line:
        cmp byte [rsi], 10
        lea rsi, [rsi+1]
        jne .end_line
        ret

read_shape:                             ; -> [pool] = the genes of each letter, [npool], [letters]
        mov eax, [tok_line]
        mov [shape_line], eax
        mov rax, [tok_ptr]
        mov [shape_ptr], rax
        mov rcx, [src_len]
        mov eax, [ngenes]
        imul rcx, rax
        shl rcx, 2
        call reserve
        mov [pool], rax
        xor ebx, ebx                    ; letters
        xor r12d, r12d
.letter:
        mov eax, [tok]
        cmp eax, K_A
        je .end
        call shape_letter
        require e, t_shape
        mov rdx, [genes]
        mov ecx, [ngenes]
        mov r8, [pool]
        xor r9d, r9d
.gene:  cmp [rdx], ax
        jne .other
        mov [r8+r12*4], r9d
        inc r12d
.other: add rdx, N_GSIZE
        inc r9d
        cmp r9d, ecx
        jb .gene
        inc ebx
        call next_token
        jmp .letter
.end:   mov [npool], r12d
        mov [letters], ebx
        ret

seed_blank:                             ; goes on to the next thing written, as next_token does -> al, [tok_ptr], [tok_line]
        mov al, [rsi]
        cmp al, '#'
        je .comment
        cmp al, 10
        je .line
        cmp al, ' '
        je .next
        cmp al, 9
        je .next
        cmp al, 13
        je .next
        mov [tok_ptr], rsi
        mov ecx, [line]
        mov [tok_line], ecx
        ret
.line:  inc [line]
.next:  inc rsi
        jmp seed_blank
.comment:
        inc rsi
        cmp byte [rsi], 10
        je seed_blank
        cmp byte [rsi], 0
        jne .comment
        jmp seed_blank

seed_over:                              ; carry clear if rsi is at the end of the seed
        mov rcx, rsi
        sub rcx, [src]
        cmp rcx, [src_len]
        ret

read_lists:                             ; -> [strand], [ndata], [items]. rbx = list, r12 = elements so far
        mov rcx, [src_len]
        shl rcx, 4
        add rcx, D_SIZE
        call reserve
        mov [strand], rax
        mov rbx, rax
        mov rcx, [src_len]
        shl rcx, 4
        add rcx, E_SIZE
        call reserve
        mov [items], rax
        xor r12d, r12d
.list:  call seed_blank
        call seed_over
        jae .end
        call next_token
        cmp [tok], K_NAME
        require e, t_need_name
        mov rdx, [strand]
.same:  cmp rdx, rbx
        je .new
        mov ecx, [tok_len]
        cmp ecx, [rdx+D_LEN]
        jne .not_same
        push rsi
        mov rsi, [tok_ptr]
        mov rdi, [rdx+D_PTR]
        repe cmpsb
        pop rsi
        lea rcx, [t_repeated]
        jne .not_same
        mov rdx, rcx
        jmp compile_error
.not_same:
        add rdx, D_SIZE
        jmp .same
.new:   mov rax, [tok_ptr]
        mov [rbx+D_PTR], rax
        mov eax, [tok_len]
        mov [rbx+D_LEN], eax
        mov eax, [tok_line]
        mov [rbx+D_LINE], eax
        mov [rbx+D_FIRST], r12d
.item:  call seed_blank
        call seed_item                  ; -> eax = its kind, 0 if it was the A
        test eax, eax
        jz .closed
        mov ecx, [rbx+D_KIND]
        test ecx, ecx
        jz .kind
        cmp ecx, eax
        je .kind
        cmp ecx, T_INT                  ; whole numbers go with the decimals
        je .number
        cmp ecx, T_DEC
        jne .mixed
.number:
        cmp eax, T_INT
        je .decimal
        cmp eax, T_DEC
        je .decimal
.mixed: lea rdx, [t_mixed]
        jmp compile_error
.decimal:
        mov eax, T_DEC
.kind:  mov [rbx+D_KIND], eax
        inc dword [rbx+D_COUNT]
        inc r12d
        jmp .item
.closed:
        cmp dword [rbx+D_COUNT], 0
        require ne, t_empty_list
        add rbx, D_SIZE
        inc [ndata]
        jmp .list
.end:   ret

seed_item:                              ; al = its first byte; the element r12
        mov rdx, r12
        shl rdx, 4
        add rdx, [items]
        mov rcx, [tok_ptr]
        mov [rdx+E_PTR], rcx
        cmp al, '_'
        je .word
        cmp al, 128
        jae .word
        cmp al, 'A'
        jb .token
        cmp al, 'Z'
        jbe .word
        cmp al, 'a'
        jb .token
        cmp al, 'z'
        jbe .word
.token: push rdx
        call next_token
        pop rdx
        mov eax, [tok]
        mov ecx, T_TX
        cmp eax, K_STR
        je .read
        mov ecx, T_INT
        cmp eax, K_NUM
        je .read
        mov ecx, T_DEC
        cmp eax, K_DECIMAL
        je .read
        cmp eax, K_OPEN
        je .sum
        lea rdx, [t_need_a]
        cmp eax, K_EOF
        je compile_error
        lea rdx, [t_item]
        jmp compile_error
.read:  mov eax, [tok_len]
        mov [rdx+E_LEN], eax
        mov eax, ecx
        ret

.sum:   push rdx                        ; an operation between numbers, up to its last parenthesis
        push T_INT
        mov r13d, 1
.part:  call next_token
        mov eax, [tok]
        cmp eax, K_CLOSE
        je .close
        cmp eax, K_OPEN
        je .open
        cmp eax, K_NUM
        je .part
        cmp eax, K_COMMA
        je .part
        cmp eax, K_BJ
        jb .not_sum
        cmp eax, K_OJ
        jbe .part
.not_sum:
        cmp eax, K_DECIMAL
        je .exact
        cmp eax, K_DEC
        je .exact
        cmp eax, K_RZ
        je .exact
        lea rdx, [t_need_close]
        cmp eax, K_EOF
        je compile_error
        lea rdx, [t_sum]
        jmp compile_error
.exact: mov dword [rsp], T_DEC
        jmp .part
.open:  inc r13d
        jmp .part
.close: dec r13d
        jnz .part
        pop rax
        pop rdx
        mov rcx, rsi
        sub rcx, [rdx+E_PTR]
        mov [rdx+E_LEN], ecx
        ret

.word:  xor r8d, r8d                    ; 1 = it is not all capital letters
        mov rcx, rsi
.letter:
        mov al, [rcx]
        cmp al, 128
        jae .own
        cmp al, '_'
        je .own
        cmp al, '0'
        jb .word_end
        cmp al, '9'
        jbe .own
        cmp al, 'A'
        jb .word_end
        cmp al, 'Z'
        jbe .next
        cmp al, 'a'
        jb .word_end
        cmp al, 'z'
        ja .word_end
.own:   mov r8d, 1
.next:  inc rcx
        jmp .letter
.word_end:
        mov rax, rcx
        sub rax, rsi
        mov [tok_len], eax
        mov [rdx+E_LEN], eax
        test r8d, r8d
        jnz .text
        cmp eax, 1
        jne .capitals
        cmp byte [rsi], 'A'
        je .end
.capitals:
        mov r9d, eax                    ; unless it is a piece of a genome
.base:  mov al, [rsi+r9-1]
        cmp al, 'A'
        je .is_base
        cmp al, 'C'
        je .is_base
        cmp al, 'G'
        je .is_base
        cmp al, 'T'
        lea rdx, [t_capitals]
        jne compile_error
.is_base:
        dec r9d
        jnz .base
        mov rsi, rcx
        mov eax, T_GENOME
        ret
.end:   mov rsi, rcx
        xor eax, eax
        ret
.text:  movzx r8d, word [rsi]
        mov rsi, rcx
        cmp eax, 2
        jne .bare
        mov eax, T_LOG
        cmp r8d, 'si'
        je .done
        cmp r8d, 'no'
        je .done
.bare:  mov dword [rdx+E_BARE], 1
        mov eax, T_TX
.done:  ret

check_lists:                            ; the rows, and who can be asked: [able] = the lists with two numbers or more
        mov ecx, [ndata]
        shl rcx, 2
        add rcx, 4
        call reserve
        mov [able], rax
        xor r8d, r8d                    ; rows of the texts
        xor r9d, r9d
        mov rbx, [strand]
.text:  cmp r9d, [ndata]
        je .texts
        cmp dword [rbx+D_KIND], T_TX
        jne .no_text
        test r8d, r8d
        cmovz r8d, [rbx+D_COUNT]
.no_text:
        add rbx, D_SIZE
        inc r9d
        jmp .text
.texts: xor r9d, r9d
        xor r10d, r10d
        mov rbx, [strand]
.list:  cmp r9d, [ndata]
        je .lists
        mov ecx, [rbx+D_COUNT]
        test r8d, r8d
        jz .fits
        cmp ecx, r8d
        je .fits
        mov rax, [rbx+D_PTR]
        mov [tok_ptr], rax
        mov eax, [rbx+D_LEN]
        mov [tok_len], eax
        mov eax, [rbx+D_LINE]
        mov [tok_line], eax
        lea rdx, [t_other_rows]
        jmp compile_error
.fits:  cmp ecx, 2
        jb .not_able
        cmp dword [rbx+D_KIND], T_INT
        je .is_able
        cmp dword [rbx+D_KIND], T_DEC
        jne .not_able
.is_able:
        mov [rax+r10*4], r9d
        inc r10d
.not_able:
        add rbx, D_SIZE
        inc r9d
        jmp .list
.lists: mov [nable], r10d
        test r10d, r10d
        jnz .end
        mov rax, [shape_ptr]
        mov [tok_ptr], rax
        mov [tok_len], 2
        mov eax, [shape_line]
        mov [tok_line], eax
        lea rdx, [t_alone]
        jmp compile_error
.end:   ret

; ---------------------------------------------------------------- the sequence

unborn:                                 ; children until one has not been born; [again] = 1 if none was found
        mov [again], 0
        call name_length
        cmp [genome], 0
        jne .genome
        call count_family
        xor r15d, r15d
.try:   call mix
        call grow
        mov eax, [ncells]               ; nothing grew: that is not a child
        cmp eax, [nable]
        je .next
        call write_child
        call name_child
        call is_born
        jc .end
        cmp r15d, TRIES
        jb .next
        mov [again], 1
        jmp .end
.next:  inc r15d
        lea rdx, [t_alone]
        cmp r15d, TRIES*100
        jb .try
        jmp plain_error
.genome:                                ; there is only one, and it comes back
        call grow
        call write_child
        call name_child
        call is_born
        jc .end
        mov [again], 1
.end:   ret

mix:                                    ; -> [dna], [ndna], [parent_1], [parent_2]
        mov [parent_1], 0
        mov [parent_2], 0
        mov ecx, [family]
        test ecx, ecx
        jz .luck
        call draw
        mov r12d, eax
        lea rbx, [parent_1]
        call read_parent
        mov rsi, rax
        mov r13d, ecx
        mov ecx, [family]
        dec ecx
        jz .only
        call draw                       ; any of the others
        cmp eax, r12d
        cmc
        adc eax, 0
        lea rbx, [parent_2]
        push rsi
        call read_parent
        pop rsi
        mov r14, rax
        mov r12d, ecx
        call cross
        call .change
        jmp .change
.only:  mov r14, rsi
        mov r12d, r13d
        call cross
        call .change
        jmp .change
.luck:  call fresh
        mov rsi, rax
        mov r13d, ecx
        call fresh
        mov r14, rax
        mov r12d, ecx
        jmp cross
.change:                                ; one gene of luck
        mov ecx, [ndna]
        call draw
        mov ebx, eax
        mov ecx, [npool]
        call draw
        mov rcx, [pool]
        mov eax, [rcx+rax*4]
        mov rcx, [dna]
        mov [rcx+rbx*4], eax
        ret

fresh:                                  ; -> rax = a sequence that is all luck, ecx = its length
        push rbx rsi
        mov ecx, [npool]
        shl rcx, 2
        call reserve
        mov rsi, rax
        xor ebx, ebx
.gene:  mov ecx, [npool]
        call draw
        mov rcx, [pool]
        mov eax, [rcx+rax*4]
        mov [rsi+rbx*4], eax
        inc ebx
        cmp ebx, [npool]
        jb .gene
        mov rax, rsi
        mov ecx, ebx
        pop rsi rbx
        ret

cross:                                  ; the beginning of rsi, r13d long, and the end of r14, r12d long -> [dna], [ndna]
        mov [ndna], r12d
        mov ecx, r12d
        shl rcx, 2
        call reserve
        mov [dna], rax
        cmp r13d, r12d
        cmovb r12d, r13d
        xor eax, eax
        cmp r12d, 2
        jb .cut
        lea ecx, [r12-1]
        call draw
        inc eax
.cut:   mov rdi, [dna]
        mov ecx, eax
        rep movsd
        lea rsi, [r14+rax*4]
        mov ecx, [ndna]
        sub ecx, eax
        rep movsd
        ret

; ---------------------------------------------------------------- the family: [family] = children of this .exe that are still there

find_family:                            ; rcx = name with ? -> rax = handle, -1 if there are none
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 32
        lea rdx, [found_file]
        call [FindFirstFileW]
        leave
        ret

next_of_family:                         ; rbx = handle -> eax = 0 if there are no more
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 32
        mov rcx, rbx
        lea rdx, [found_file]
        call [FindNextFileW]
        leave
        ret

end_of_family:
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 32
        mov rcx, rbx
        call [FindClose]
        leave
        ret

count_family:
        mov [family], 0
        mov rcx, [family_name]
        call find_family
        cmp rax, -1
        je .end
        mov rbx, rax
.next:  inc [family]
        call next_of_family
        test eax, eax
        jnz .next
        call end_of_family
.end:   ret

read_parent:                            ; eax = which one; its hash goes to rbx -> rax = its sequence, ecx = its length
        push rsi rdi r12 r13 r14 r15 rbx
        mov r12d, eax
        mov rcx, [family_name]
        call find_family
        cmp rax, -1
        je .none
        mov rbx, rax
.skip:  test r12d, r12d
        jz .there
        dec r12d
        call next_of_family
        jmp .skip
.there: call end_of_family
        lea rsi, [found_file+44]        ; its name: the last 20 letters are the hash and .adn
        xor ecx, ecx
.len:   inc ecx
        cmp word [rsi+rcx*2], 0
        jne .len
        lea rsi, [rsi+rcx*2-40]
        mov rdi, [parent_name]          ; the same folder
        mov ecx, [name_len]
        lea rdi, [rdi+rcx*2+2]
        mov ecx, 20
        rep movsw
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 64
        mov rcx, [parent_name]
        mov edx, 80000000h
        mov r8d, 1
        xor r9d, r9d
        mov qword [rsp+32], 3
        mov qword [rsp+40], 0
        mov qword [rsp+48], 0
        call [CreateFileW]
        xor r14d, r14d
        cmp rax, -1
        je .read
        mov rbx, rax
        mov rcx, rax
        lea rdx, [parent_size]
        call [GetFileSizeEx]
        mov rcx, [parent_size]
        cmp rcx, 800000h
        ja .shut
        add rcx, 16
        call reserve
        mov r14, rax
        mov rcx, rbx
        mov rdx, rax
        mov r8d, dword [parent_size]
        lea r9, [moved]
        mov qword [rsp+32], 0
        call [ReadFile]
.shut:  mov rcx, rbx
        call [CloseHandle]
.read:  leave
        test r14, r14
        jz .none
        ; its sequence, with the genes that the shape has now
        mov rcx, [parent_size]
        lea rcx, [rcx*4+4]
        call reserve
        mov r15, rax
        xor r13d, r13d
        mov rsi, r14
.line:  cmp byte [rsi], '#'
        jne .none
        mov rax, 'Secuenci'
        cmp [rsi+2], rax
        je .genes
.byte:  mov al, [rsi]
        inc rsi
        test al, al
        jz .none
        cmp al, 10
        jne .byte
        jmp .line
.genes: add rsi, 13
.gene:  mov al, [rsi]
        cmp al, ' '
        jb .over
        jne .word
        inc rsi
        jmp .gene
.word:  mov rdx, rsi
.letter:
        inc rsi
        cmp byte [rsi], ' '
        ja .letter
        mov rcx, rsi
        sub rcx, rdx
        call find_gene
        jc .gene
        mov [r15+r13*4], eax
        inc r13d
        jmp .gene
.over:  test r13d, r13d
        jz .none
        pop rbx                         ; it is a parent
        mov rdi, [parent_name]
        mov ecx, [name_len]
        lea rdi, [rdi+rcx*2+2]
        xor ecx, ecx
.hash:  mov ax, [rdi+rcx*2]
        mov [rbx+rcx], al
        inc ecx
        cmp ecx, 16
        jb .hash
        mov rax, r15
        mov ecx, r13d
        pop r15 r14 r13 r12 rdi rsi
        ret
.none:  pop rbx                         ; it does not say: luck takes its place
        pop r15 r14 r13 r12 rdi rsi
        jmp fresh

find_gene:                              ; rdx = name, rcx = its length -> eax = its number, or carry set if it is not in the pool
        push rsi rdi
        xor r8d, r8d
.next:  mov r9, [pool]
        mov eax, [r9+r8*4]
        mov r10d, eax
        shl r10, 6
        add r10, [genes]
        cmp ecx, [r10+N_GLEN]
        jne .other
        mov rsi, rdx
        mov rdi, [r10+N_GNAME]
        push rcx
        repe cmpsb
        pop rcx
        je .found
.other: inc r8d
        cmp r8d, [npool]
        jb .next
        stc
        jmp .end
.found: clc
.end:   pop rdi rsi
        ret

; ---------------------------------------------------------------- the cells

grow:                                   ; [dna] -> [cells], [ncells]
        push rbx r12 r13 r14 r15
        mov rcx, [genes]
        mov edx, [ngenes]
.unused:
        mov dword [rcx+N_GUSED], 0
        add rcx, N_GSIZE
        dec edx
        jnz .unused
        mov [told], 0
        mov rax, [hold_base]
        mov [held], rax
        mov r14, [cells]
        call first_cells
        mov r12d, [nable]
        mov [ncells], r12d
        push [dna] qword [ndna]
        mov rbx, [cells]
        xor r12d, r12d
.cell:  mov rax, [rbx+C_DNA]
        mov [dna], rax
        mov eax, [rbx+C_NDNA]
        mov [ndna], eax
        cmp dword [rbx+C_LIFE], 0
        je .next
        cmp dword [rbx+C_ROWS], 2
        jb .next
        mov eax, [rbx+C_POS]
        push rax
        call divide
        pop rax
        mov ecx, [ndna]
        shr ecx, 1
        add eax, ecx
        add eax, r12d
        xor edx, edx
        div [ndna]
        mov eax, edx
        call divide
.next:  add rbx, C_SIZE
        inc r12d
        cmp r12d, [ncells]
        jb .cell
        pop rax [dna]
        mov [ndna], eax
        pop r15 r14 r13 r12 rbx
        ret

first_cells:                            ; the lists of numbers, in r14
        push rbx r12 r13
        mov rbx, r14
        mov r13, [knows]
        xor r12d, r12d
.list:  mov rax, [able]
        mov eax, [rax+r12*4]
        shl rax, 5
        add rax, [strand]
        mov qword [rbx+C_GENE], 0
        mov dword [rbx+C_MATE], -1
        mov [rbx+C_NUM], r12d
        mov [rbx+C_LIST], rax
        mov ecx, [rax+D_LEN]
        mov [rbx+C_TLEN], ecx
        mov ecx, [rax+D_COUNT]
        mov [rbx+C_ROWS], ecx
        mov rax, [r13+K_VAL]
        mov [rbx+C_VAL], rax
        mov rax, [r13+K_KIND]
        mov [rbx+C_KIND], rax
        mov eax, [letters]
        mov [rbx+C_LIFE], eax
        mov qword [rbx+C_KID], 0
        mov dword [rbx+C_USED], 0
        mov dword [rbx+C_WHAT], W_NUMBERS
        mov eax, r12d
        imul eax, [ndna]
        xor edx, edx
        div [nable]
        mov [rbx+C_POS], eax
        mov rax, [dna]
        mov [rbx+C_DNA], rax
        mov eax, [ndna]
        mov [rbx+C_NDNA], eax
        cmp [genome], 0
        je .carries
        mov rax, [able]
        mov eax, [rax+r12*4]
        shl rax, 4
        add rax, [proteins]
        cmp qword [rax+P_PTR], 0
        je .carries                     ; a list of numbers among the genes: the genes of all of them
        mov rdx, [rax+P_PTR]
        mov [rbx+C_DNA], rdx
        mov eax, dword [rax+P_LEN]
        mov [rbx+C_NDNA], eax
        mov dword [rbx+C_POS], 0
.carries:
        mov rax, r14                    ; the first one with as many rows gives the names
        xor edx, edx
.names: cmp [rax+C_ROWS], ecx
        je .named
        add rax, C_SIZE
        inc edx
        jmp .names
.named: mov [rbx+C_NAMES], edx
        add rbx, C_SIZE
        add r13, K_SIZE
        inc r12d
        cmp r12d, [nable]
        jb .list
        pop r13 r12 rbx
        ret

goes_with:                              ; the cell rax can be the mate of rbx in the gene r14 -> zero flag
        push rsi rdi rcx rax
        mov cl, [r14+N_GENE+3]          ; any can be drawn with another one, or compared
        cmp cl, 'd'
        je .end
        cmp cl, 'D'
        je .end
        cmp cl, 't'
        je .end
        mov rsi, [rbx+C_KIND]
        mov rdi, [rax+C_KIND]
        cmp word [r14+N_GENE], 'BO'
        je .joins
        call same_kind
        je .end
        cmp word [r14+N_GENE], 'JO'
        jne .end
        mov eax, -1                     ; or it leaves something that is there
        call joined
        mov rsi, rax
        call known_kind
        jmp .end
.joins: xor ecx, ecx                    ; nothing of one is in the other
.each:  cmp byte [rsi+rcx], 0
        je .next
        cmp byte [rdi+rcx], 0
        je .next
        test rsp, rsp
        jmp .end
.next:  inc ecx
        cmp ecx, [nable]
        jb .each
.end:   pop rax rcx rdi rsi
        ret

divide:                                 ; eax = what the cell rbx, number r12, reads
        mov r13d, eax
        mov r8d, [ndna]
.read:  mov rcx, [dna]
        mov r14d, [rcx+r13*4]
        shl r14, 6
        add r14, [genes]
        xor ecx, ecx                    ; W_NUMBERS: what has to read this gene
        cmp byte [r14+N_GENE+3], 'D'
        sete cl
        cmp [rbx+C_WHAT], ecx
        je .hers
        inc r13d                        ; it is not for a cell like this one: she reads the next one
        cmp r13d, [ndna]
        jb .there
        xor r13d, r13d
.there: dec r8d
        jnz .read
        ret
.hers:
        mov r15d, -1
        cmp dword [r14+N_GTWO], 0
        je .alone
        mov r15d, r12d                  ; the next one with the same rows
        mov r8d, [rbx+C_NAMES]
        mov r9d, [rbx+C_ROWS]
.look:  inc r15d
        cmp r15d, [ncells]
        jb .in
        xor r15d, r15d
.in:    cmp r15d, r12d
        je .quiet
        mov eax, r15d
        shl rax, 7
        add rax, [cells]
        cmp r8d, [rax+C_NAMES]
        jne .look
        cmp r9d, [rax+C_ROWS]
        jne .look
        push r8 r9
        call goes_with
        pop r9 r8
        jne .look
.alone: call has_done
        je .quiet
        mov [new_val], 0
        mov rax, [rbx+C_KIND]
        mov [new_kind], rax
        mov al, [r14+N_GENE+3]
        cmp al, 'd'
        je .born
        cmp al, 'D'
        je .born
        cmp al, 't'
        je .born
        mov rsi, [rbx+C_VAL]            ; what it would leave
        mov r8, [rbx+C_KIND]
        xor edi, edi
        xor r9d, r9d
        cmp r15d, -1
        je .only
        mov eax, r15d
        shl rax, 7
        add rax, [cells]
        mov rdi, [rax+C_VAL]
        mov r9, [rax+C_KIND]
.only:  push r8 r9
        mov ecx, [rbx+C_ROWS]
        xchg rbx, r14
        call compute
        xchg rbx, r14
        pop rdi rsi
        mov [new_val], rax
        test rax, rax
        jnz .can
        mov al, [r14+N_GENE+3]          ; could it be dividing by zero?
        cmp word [r14+N_GENE], 'JO'
        jne .not_division
        cmp al, '1'
        jne .quiet
.not_division:
        cmp word [r14+N_GENE], 'OJ'
        jne .can
        cmp al, '='
        jne .quiet
        cmp dword [r14+N_GTWO], 0
        jne .quiet
.can:   xchg rbx, r14
        call kind_after
        xchg rbx, r14
        mov [new_kind], rax
        call is_a_list
        je .quiet
.born:  mov eax, [ncells]
        cmp eax, MOST_CELLS
        jae .tumor
        mov edx, eax
        shl rax, 7
        add rax, [cells]
        mov [rax+C_GENE], r14
        mov rcx, [new_val]
        mov [rax+C_VAL], rcx
        mov rcx, [new_kind]
        mov [rax+C_KIND], rcx
        mov [rax+C_FROM], r12d
        mov [rax+C_MATE], r15d
        mov qword [rax+C_KID], 0
        mov dword [rax+C_USED], 0
        mov ecx, [rbx+C_LIFE]
        dec ecx
        mov [rax+C_LIFE], ecx
        lea ecx, [r13+1]
        cmp ecx, [ndna]
        jb .pos
        xor ecx, ecx
.pos:   mov [rax+C_POS], ecx
        mov rcx, [dna]
        mov [rax+C_DNA], rcx
        mov ecx, [ndna]
        mov [rax+C_NDNA], ecx
        mov dword [rax+C_WHAT], W_NUMBERS
        mov ecx, [rbx+C_ROWS]
        mov r8d, [rbx+C_NAMES]
        mov r9b, [r14+N_GENE+3]
        cmp r9b, '='
        je .rows
        cmp r9b, 't'
        je .text
        cmp r9b, 'd'
        je .drawing
        cmp r9b, 'D'
        je .drawing
        cmp r9b, '1'
        je .one
        mov r8d, edx                    ; it has new names
        cmp r9b, '-'
        je .less
        shr ecx, 1
        jmp .rows
.less:  dec ecx
        jmp .rows
.text:  mov dword [rax+C_WHAT], W_TEXT
        mov r8d, -2                     ; nobody can be its mate, and with one row it does not divide
.one:   mov ecx, 1
        jmp .rows
.drawing:
        mov dword [rax+C_WHAT], W_DRAWING
        mov r8d, -1                     ; any other drawing can be its mate
        mov ecx, 2
.rows:  mov [rax+C_ROWS], ecx
        mov [rax+C_NAMES], r8d
        cmp dword [rbx+C_KIDS], 0
        jne .sister
        mov [rbx+C_KID], edx
.sister:
        inc dword [rbx+C_KIDS]
        mov ecx, [r14+N_GTLEN]
        add ecx, [rbx+C_TLEN]
        cmp r15d, -1
        je .told
        mov r8d, r15d
        shl r8, 7
        add r8, [cells]
        mov dword [r8+C_USED], 1
        add ecx, [r8+C_TLEN]
.told:
        add ecx, 4                      ; its parentheses
        mov [rax+C_TLEN], ecx
        add [told], ecx
        cmp [told], 800000h
        ja .tumor
        mov dword [r14+N_GUSED], 1
        inc [ncells]
.quiet: ret
.tumor: lea rdx, [t_tumor]
        jmp plain_error

is_a_list:                              ; the gene r14 of the cell rbx would leave [new_val] and [new_kind] -> zero flag if a list is that
        mov rsi, [new_val]
        test rsi, rsi
        jz .no
        cmp byte [r14+N_GENE+3], '='
        jne .no
        mov rdx, [knows]
        mov r8, [cells]
        mov r9d, [nable]
.list:  mov eax, [r8+C_NAMES]
        cmp eax, [rbx+C_NAMES]
        jne .next
        mov ecx, [rbx+C_ROWS]
        cmp ecx, [r8+C_ROWS]
        jne .next
        mov rdi, [rdx+K_VAL]
        test rdi, rdi
        jz .next
        call equal_values
        jne .next
        push rsi
        mov rsi, [new_kind]
        mov rdi, [rdx+K_KIND]
        call same_kind
        pop rsi
        je .end
.next:  add rdx, K_SIZE
        add r8, C_SIZE
        dec r9d
        jnz .list
.no:    test rsp, rsp
.end:   ret

has_done:                               ; zero flag if the cell rbx has a daughter by the gene r14 with the cell r15d.
        ; b with a after a with b cannot be: their daughter was born after b, so b finds her first
        mov ecx, [rbx+C_KIDS]
        mov edx, [rbx+C_KID]
        shl rdx, 7
        add rdx, [cells]
.next:  dec ecx
        js .no
        cmp [rdx+C_GENE], r14
        jne .other
        cmp [rdx+C_MATE], r15d
        je .end
.other: add rdx, C_SIZE
        jmp .next
.no:    test rsp, rsp
.end:   ret

; ---------------------------------------------------------------- the child

write_child:                            ; -> [child], [child_len], with the lines of the seed; [plain], [plain_len], without them
        mov [nest_out], 0
        call put_child
        lea rcx, [rdi+16]
        cmp rcx, [child_room]
        jbe .room
        add rcx, rcx                    ; the next one may be longer
        mov [child_room], rcx
        call reserve
        mov [child], rax
        mov rcx, [child_room]
        call reserve
        mov [plain], rax
.room:  mov rax, [child]
        mov [nest_out], rax
        call put_child
        mov [child_len], rdi
        lea rdx, [t_too_big]
        cmp rdi, 800000h
        ja plain_error
        mov rsi, [child]
        lea rcx, [rsi+rdi]
        mov qword [rcx], 0
        mov qword [rcx+8], 0
        mov rdi, [plain]
.byte:  cmp rsi, rcx
        jae .end
        lodsb
        cmp al, 2
        je .mark
        stosb
        jmp .byte
.mark:  lodsb
        cmp al, ' '
        jne .mark
        jmp .byte
.end:   sub rdi, [plain]
        mov [plain_len], rdi
        ret

put_parents:
        cmp [genome], 0
        je .parents
        put 'un genoma'
        ret
.parents:
        cmp byte [parent_1], 0
        jne .first
        cmp byte [parent_2], 0
        jne .second
        put 'la suerte'
        ret
.first: lea rdx, [parent_1]
        mov ecx, 16
        call put_text
        cmp byte [parent_2], 0
        je .end
        put ' y '
.second:
        lea rdx, [parent_2]
        mov ecx, 16
        call put_text
.end:   ret

put_child:                              ; -> rdi
        push rbx r12 r13
        xor edi, edi
        put '# Un programa que nació de la madre de ADN', 10, '# Secuencia:'
        xor r12d, r12d
.gene:  put ' '
        mov rax, [dna]
        mov ebx, [rax+r12*4]
        shl rbx, 6
        add rbx, [genes]
        mov rdx, [rbx+N_GNAME]
        mov ecx, [rbx+N_GLEN]
        call put_text
        inc r12d
        cmp r12d, [ndna]
        jb .gene
        put 10, '# Padres: '
        call put_parents
        put 10, 10
        mov [body_at], rdi              ; its name comes from here on
        mov [child_type], T_INT         ; with one list of decimals, or a division, all of them are
        mov rbx, [cells]
        mov r12d, [nable]
.type:  mov rax, [rbx+C_LIST]
        cmp dword [rax+D_KIND], T_DEC
        jne .int
        mov [child_type], T_DEC
.int:   add rbx, C_SIZE
        dec r12d
        jnz .type
        mov rbx, [genes]
        mov r12d, [ngenes]
.exact: cmp word [rbx+N_GENE], 'JO'
        jne .whole
        cmp dword [rbx+N_GUSED], 0
        je .whole
        mov [child_type], T_DEC
.whole: add rbx, N_GSIZE
        dec r12d
        jnz .exact
        mov [drawings], 0
        mov rbx, [cells]
        mov r12d, [ncells]
.drawing:
        cmp dword [rbx+C_WHAT], W_DRAWING
        jne .not_drawing
        mov eax, [rbx+C_KIDS]
        or eax, [rbx+C_USED]
        jnz .not_drawing
        inc [drawings]                  ; the ones that are shown
.not_drawing:
        add rbx, C_SIZE
        dec r12d
        jnz .drawing
        mov rbx, [genes]                ; the genes it uses, each one once
        mov r12d, [ngenes]
.used:  mov al, [rbx+N_GENE]
        cmp al, 'M'
        je .put
        cmp al, 'D'
        je .drawn
        cmp al, 'N'
        je .names
        cmp dword [rbx+N_GUSED], 0
        jne .put
        jmp .unused
.drawn: cmp [drawings], 0
        jne .put
        jmp .unused
.names: mov rcx, [genes]                ; if some gene leaves its rows like that
        mov edx, [ngenes]
        mov al, [rbx+N_GENE+3]
.which: cmp dword [rcx+N_GUSED], 0
        je .not_that
        cmp al, [rcx+N_GENE+3]
        je .put
.not_that:
        add rcx, N_GSIZE
        dec edx
        jnz .which
        jmp .unused
.put:   mov eax, [shape_line]
        call put_line
        put 'M '
        mov rdx, [rbx+N_GNAME]
        mov ecx, [rbx+N_GLEN]
        call put_text
        put 10
        call put_gene
        put 10
.unused:
        add rbx, N_GSIZE
        dec r12d
        jnz .used
        mov eax, [shape_line]
        call put_line
        put 'M principal', 10
        call put_facts
        mov rbx, [cells]
        xor r12d, r12d
.cell:  put '# '
        mov eax, r12d
        call put_told
        put 10
        cmp qword [rbx+C_GENE], 0
        jne .daughter
        call put_list
        jmp .next
.daughter:
        call put_daughter
.next:  add rbx, C_SIZE
        inc r12d
        cmp r12d, [ncells]
        jb .cell
        mov rbx, [cells]                ; what it shows: the cells that no other one took
        xor r12d, r12d
.tip:   mov eax, [rbx+C_KIDS]
        or eax, [rbx+C_USED]
        or eax, [rbx+C_WHAT]
        jnz .inside
        mov eax, [shape_line]
        call put_line
        put 'MI mostrar ("'
        mov eax, r12d
        call put_told
        put '", filas'
        mov eax, [rbx+C_NAMES]
        call put_index
        put ', celula'
        mov eax, r12d
        call put_index
        put ') A', 10
.inside:
        add rbx, C_SIZE
        inc r12d
        cmp r12d, [ncells]
        jb .tip
        call put_blackboard
        mov eax, [shape_line]
        call put_line
        put 'TGA', 10
        pop r13 r12 rbx
        ret

put_blackboard:                         ; the sentences, and then the drawings, each one with one of them
        push rbx r12 r13
        cmp [drawings], 0
        je .say
        mov eax, [shape_line]
        call put_line
        put 'FI frases TX A', 10
.say:   mov rbx, [cells]
        xor r12d, r12d
.text:  cmp dword [rbx+C_WHAT], W_TEXT
        jne .no_text
        mov eax, [shape_line]
        call put_line
        put 'V celula'
        mov eax, r12d
        call put_number
        put 'A', 10
        cmp [drawings], 0
        je .no_text
        mov eax, [shape_line]
        call put_line
        put 'FB frases celula'
        mov eax, r12d
        call put_number
        put 'A', 10
.no_text:
        add rbx, C_SIZE
        inc r12d
        cmp r12d, [ncells]
        jb .text
        mov rbx, [cells]
        xor r12d, r12d
        xor r13d, r13d                  ; how many drawings so far
.drawing:
        cmp dword [rbx+C_WHAT], W_DRAWING
        jne .next
        mov eax, [rbx+C_KIDS]
        or eax, [rbx+C_USED]
        jnz .next
        inc r13d
        mov eax, [shape_line]
        call put_line
        put 'MI dibujar ("'
        mov eax, r12d
        call put_told
        put '", celula'
        mov eax, r12d
        call put_index
        put ', frases, '
        mov eax, r13d
        call put_index
        put ', '
        mov eax, [drawings]
        call put_index
        put ') A', 10
.next:  add rbx, C_SIZE
        inc r12d
        cmp r12d, [ncells]
        jb .drawing
        pop r13 r12 rbx
        ret

put_index:                              ; eax, without the space
        call put_number
        dec rdi
        ret

put_facts:                              ; what she learned: once as it is done, and once to be shown
        push rbx r12 qword [cells]
        xor r12d, r12d
.fact:  cmp r12d, [nfacts]
        jae .end
        mov ebx, r12d
        shl rbx, 4
        add rbx, [facts]
        mov rax, [rbx+L_CELLS]
        mov [cells], rax
        put '# Aprendió: '
        cmp dword [rbx+L_WHICH], -1
        je .always
        mov eax, [rbx+L_WHICH]
        call put_told
        jmp .is
.always:
        call .number
        mov rax, [rax]
        call put_int
        call .number
        mov rax, [rax+8]
        cmp rax, 1
        je .is
        push rax
        put '/'
        pop rax
        call put_int
.is:    put ' = '
        mov eax, [rbx+L_CELL]
        call put_done
        put 10
        mov eax, [shape_line]
        call put_line
        put 'V "'
        call put_fact
        put '"'
        cmp dword [rbx+L_WHICH], -1
        jne .shown
        put ', DEC ('
        call .number
        mov rax, [rax]
        call put_int
        put ') JO '
        call .number
        mov rax, [rax+8]
        call put_int
.shown: put ' A', 10
        inc r12d
        jmp .fact
.end:   pop qword [cells] r12 rbx
        ret
.number:                                ; -> rax = its first value
        mov eax, [rbx+L_CELL]
        shl rax, 7
        add rax, [rbx+L_CELLS]
        mov rax, [rax+C_VAL]
        ret

put_fact:                               ; the fact rbx in words, with [cells] = its cells
        cmp dword [rbx+L_WHICH], -1
        je .always
        mov eax, [rbx+L_WHICH]
        call put_told
        put ' es '
        mov eax, [rbx+L_CELL]
        jmp put_told
.always:
        mov eax, [rbx+L_CELL]
        call put_told
        put ': siempre'
        ret

put_int:                                ; rax, with its sign
        test rax, rax
        jns .digits
        push rax
        put '-'
        pop rax
        neg rax
.digits:
        xor edx, edx
        mov ecx, 10
        div rcx
        push rdx
        test rax, rax
        jz .last
        call .digits
.last:  pop rdx
        add dl, '0'
        mov [digit], dl
        lea rdx, [digit]
        mov ecx, 1
        jmp put_text

put_done:                               ; eax = cell: the operation, as it would be written
        push rbx r12
        mov ebx, eax
        shl rbx, 7
        add rbx, [cells]
        mov r12, [rbx+C_GENE]
        test r12, r12
        jnz .gene
        call put_told
        jmp .end
.gene:  mov rdx, [r12+N_GNAME]
        mov ecx, [r12+N_GLEN]
        call put_text
        put ' ('
        mov eax, [rbx+C_FROM]
        call put_done
        cmp dword [rbx+C_MATE], -1
        je .alone
        put ', '
        mov eax, [rbx+C_MATE]
        call put_done
.alone: put ')'
.end:   pop r12 rbx
        ret

put_told:                               ; eax = cell: what it does
        push rbx r12 r13
        mov ebx, eax
        shl rbx, 7
        add rbx, [cells]
        mov r12, [rbx+C_GENE]
        test r12, r12
        jz .list
        mov r13d, [r12+N_GTLEN]
        mov r12, [r12+N_GTELL]
.byte:  cmp byte [r12], '@'
        je .hole
        mov rdx, r12
        mov ecx, 1
        call put_text
        inc r12
        dec r13d
        jnz .byte
        jmp .end
.hole:  mov eax, [rbx+C_FROM]
        cmp byte [r12+1], 'x'
        je .which
        mov eax, [rbx+C_MATE]
.which: mov rcx, [rbx+C_GENE]           ; what is already an operation goes in parentheses, but not a drawing in another
        cmp byte [rcx+N_GENE+3], 'D'
        je .plain
        push rax
        shl rax, 7
        add rax, [cells]
        cmp qword [rax+C_GENE], 0
        pop rax
        je .plain
        push rax
        put '('
        pop rax
        call put_told
        put ')'
        jmp .held
.plain: call put_told
.held:  add r12, 2
        sub r13d, 2
        jnz .byte
.end:   pop r13 r12 rbx
        ret
.list:  mov rax, [rbx+C_LIST]
        mov rdx, [rax+D_PTR]
        mov ecx, [rax+D_LEN]
        call put_text
        jmp .end

put_list:                               ; the cell rbx, number r12, is one of the lists
        push rbx r12 r13 r14
        mov r14, rbx
        mov r13d, r12d
        mov rbx, [rbx+C_LIST]
        mov eax, [rbx+D_LINE]
        call put_line
        put 'FI celula'
        mov eax, r13d
        call put_number
        xor r12d, r12d
        cmp [child_type], T_DEC
        jne .value
        put '(DEC '                     ; the first one says that all of them are
        call put_item
        put ') '
        inc r12d
.value: call put_item
        put ' '
        inc r12d
        cmp r12d, [rbx+D_COUNT]
        jb .value
        put 'A', 10
        cmp [r14+C_NAMES], r13d
        jne .end
        mov eax, [rbx+D_LINE]
        call put_line
        put 'FI filas'
        mov eax, r13d
        call put_number
        xor r12d, r12d
.name:  call put_row_name
        put ' '
        inc r12d
        cmp r12d, [rbx+D_COUNT]
        jb .name
        put 'A', 10
.end:   pop r14 r13 r12 rbx
        ret

put_daughter:                           ; the cell rbx, number r12
        push r13
        mov eax, [shape_line]
        call put_line
        put 'Z celula'
        mov eax, r12d
        call put_number
        put 'MI '
        mov r13, [rbx+C_GENE]
        mov rdx, [r13+N_GNAME]
        mov ecx, [r13+N_GLEN]
        call put_text
        put ' ('
        cmp dword [rbx+C_WHAT], W_TEXT
        jne .numbers
        put '"'                         ; a sentence says what it is about
        mov eax, [rbx+C_FROM]
        call put_told
        cmp dword [rbx+C_MATE], -1
        je .rows
        put '", "'
        mov eax, [rbx+C_MATE]
        call put_told
.rows:  put '", filas'
        mov eax, [rbx+C_FROM]
        shl rax, 7
        add rax, [cells]
        mov eax, [rax+C_NAMES]
        call put_index
        put ', '
.numbers:
        put 'celula'
        mov eax, [rbx+C_FROM]
        call put_index
        cmp dword [rbx+C_MATE], -1
        je .alone
        put ', celula'
        mov eax, [rbx+C_MATE]
        call put_index
.alone: put ') A', 10
        cmp [rbx+C_NAMES], r12d
        jne .end
        mov eax, [shape_line]
        call put_line
        put 'Z filas'
        mov eax, r12d
        call put_number
        mov al, [r13+N_GENE+3]          ; who gives names to rows like that
        mov r13, [genes]
.names: cmp byte [r13+N_GENE], 'N'
        jne .other
        cmp al, [r13+N_GENE+3]
        je .found
.other: add r13, N_GSIZE
        jmp .names
.found: put 'MI '
        mov rdx, [r13+N_GNAME]
        mov ecx, [r13+N_GLEN]
        call put_text
        put ' (filas'
        mov eax, [rbx+C_FROM]
        shl rax, 7
        add rax, [cells]
        mov eax, [rax+C_NAMES]
        call put_index
        put ') A', 10
.end:   pop r13
        ret

put_item:                               ; the element r12 of the list rbx
        push rbx
        mov eax, [rbx+D_FIRST]
        add eax, r12d
        shl rax, 4
        add rax, [items]
        mov rbx, rax
        cmp dword [rbx+E_BARE], 0
        je .open
        put '"'
.open:  mov rdx, [rbx+E_PTR]
        mov ecx, [rbx+E_LEN]
        call put_text
        cmp dword [rbx+E_BARE], 0
        je .close
        put '"'
.close: pop rbx
        ret

put_row_name:                           ; the texts of the row r12, or its number
        push rbx r14
        xor r14d, r14d                  ; how many texts
        mov rbx, [strand]
        mov ecx, [ndata]
.count: cmp dword [rbx+D_KIND], T_TX
        jne .no_text
        inc r14d
.no_text:
        add rbx, D_SIZE
        dec ecx
        jnz .count
        test r14d, r14d
        jz .number
        cmp r14d, 1
        je .texts
        put '('
.texts: push r14
        mov rbx, [strand]
.text:  cmp dword [rbx+D_KIND], T_TX
        jne .next
        call put_item
        dec r14d
        jz .done
        put ' OB " " OB '
.next:  add rbx, D_SIZE
        jmp .text
.done:  pop r14
        cmp r14d, 1
        je .end
        put ')'
.end:   pop r14 rbx
        ret
.number:
        put '"'
        lea eax, [r12+1]
        call put_index
        put '"'
        jmp .end

put_gene:                               ; the body of the gene rbx
        push rbx r13
        mov r13, [rbx+N_GBODY]
        mov rbx, [rbx+N_GEND]
.line:  cmp r13, rbx
        jae .end
        mov eax, [shape_line]
        call put_line
.byte:  mov al, [r13]
        cmp al, 13
        je .skip
        cmp al, '@'
        je .type
        mov rdx, r13
        mov ecx, 1
        call put_text
        cmp byte [r13], 10
        je .newline
.skip:  inc r13
        jmp .byte
.newline:
        inc r13
        jmp .line
.type:  add r13, 2
        lea rdx, [t_cut_int]
        cmp [child_type], T_DEC
        jne .typed
        lea rdx, [t_cut_dec]
.typed: call put_z
        jmp .byte
.end:   pop r13 rbx
        ret

; ---------------------------------------------------------------- its name, and its file

name_length:                            ; what the names of the family share: the .exe without its end, and _
        xor ecx, ecx
        mov rsi, [out_name]
.len:   cmp word [rsi+rcx*2], 0
        je .has_len
        inc ecx
        jmp .len
.has_len:
        cmp ecx, 4
        jb .whole
        mov rax, 6500780065002Eh        ; ".exe"
        cmp [rsi+rcx*2-8], rax
        jne .whole
        sub ecx, 4
.whole: mov [name_len], ecx
        call .room
        mov [child_name], rax
        call .room
        mov [parent_name], rax
        call .room
        mov [family_name], rax
        mov rdi, rcx
        mov ecx, 16
        mov ax, '?'
        rep stosw
        mov rax, 6E00640061002Eh        ; ".adn"
        stosq
        ret
.room:  mov ecx, [name_len]             ; -> rax = one of them, rcx = what follows
        lea rcx, [rcx*2+64]
        call reserve
        mov rdi, rax
        mov rsi, [out_name]
        mov ecx, [name_len]
        rep movsw
        mov word [rdi], '_'
        lea rcx, [rdi+2]
        ret

name_child:                             ; [plain] -> [child_name]
        mov rdi, [child_name]
        mov ecx, [name_len]
        lea rdi, [rdi+rcx*2+2]
        mov rax, GOLD
        mov rdx, [plain]
        add rdx, [body_at]
        mov rcx, [plain_len]
        sub rcx, [body_at]
        call hash_text
        mov rdx, rax
        mov ecx, 16
.digit: rol rdx, 4
        mov eax, edx
        and eax, 15
        add eax, '0'
        cmp eax, '9'
        jbe .put
        add eax, 'a'-'0'-10
.put:   stosw
        dec ecx
        jnz .digit
        mov rax, 6E00640061002Eh        ; ".adn"
        stosq
        xor eax, eax
        stosw
        ret

is_born:                                ; carry set if there is no such file yet
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 32
        mov rcx, [child_name]
        call [GetFileAttributesW]
        leave
        cmp eax, -1
        je .no
        clc
        ret
.no:    stc
        ret

tell_birth:                             ; once its .exe is written
        cmp [child_len], 0
        je .none
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 64
        cmp [again], 0
        jne .tell
        mov rcx, [child_name]
        mov edx, 40000000h
        xor r8d, r8d
        xor r9d, r9d
        mov qword [rsp+32], 1           ; only if it is new
        mov qword [rsp+40], 80h
        mov qword [rsp+48], 0
        call [CreateFileW]
        lea rdx, [t_no_child]
        cmp rax, -1
        je plain_error
        mov rbx, rax
        mov rcx, rax
        mov rdx, [plain]
        mov r8d, dword [plain_len]
        lea r9, [moved]
        mov qword [rsp+32], 0
        call [WriteFile]
        lea rdx, [t_no_child]
        mov eax, [moved]
        cmp rax, [plain_len]
        jne plain_error
        mov rcx, rbx
        call [CloseHandle]
.tell:  cmp [genome], 0
        jne .no_luck
        lea rdx, [t_luck]
        call print_z
        mov rax, [turns]
        call print_num
        lea rdx, [t_turns]
        call print_z
        mov eax, [racers]
        call print_num
        lea rdx, [t_racers]
        call print_z
.no_luck:
        lea rdx, [t_born]
        cmp [again], 0
        je .how
        lea rdx, [t_again]
        cmp [genome], 0
        je .how
        lea rdx, [t_comes_back]
.how:   call print_z
        ; its name, without the folder, in UTF-8
        mov rsi, [child_name]
        mov rdx, rsi
.folder:
        movzx eax, word [rsi]
        add rsi, 2
        cmp eax, '\'
        je .inside
        cmp eax, '/'
        je .inside
        cmp eax, ':'
        jne .not_inside
.inside:
        mov rdx, rsi
.not_inside:
        test eax, eax
        jnz .folder
        mov rbx, rdx
        sub rsi, rdx
        lea rcx, [rsi*2+16]
        call reserve
        mov r12, rax
        mov ecx, 65001
        xor edx, edx
        mov r8, rbx
        mov r9d, -1
        mov [rsp+32], r12
        lea rax, [rsi*2+16]
        mov [rsp+40], rax
        mov qword [rsp+48], 0
        mov qword [rsp+56], 0
        call [WideCharToMultiByte]
        mov rdx, r12
        call print_z
        lea rdx, [t_colon]
        call print_z
        mov eax, [ncells]
        call print_num
        lea rdx, [t_cells]
        call print_z
        cmp [again], 0
        jne .told
        lea rdx, [t_from]
        call print_z
        mov [nest_out], 0
        xor edi, edi
        call put_parents
        lea rcx, [rdi+16]
        call reserve
        mov [nest_out], rax
        xor edi, edi
        call put_parents
        mov rdx, [nest_out]
        call print_z
.told:  lea rdx, [t_newline]
        call print_z
        xor r12d, r12d                  ; and what she learned
.fact:  cmp r12d, [nfacts]
        jae .facts
        mov ebx, r12d
        shl rbx, 4
        add rbx, [facts]
        mov rax, [rbx+L_CELLS]
        mov [cells], rax
        lea rdx, [t_learned]
        call print_z
        mov [nest_out], 0
        xor edi, edi
        call .say
        lea rcx, [rdi+16]
        call reserve
        mov [nest_out], rax
        xor edi, edi
        call .say
        mov rdx, [nest_out]
        call print_z
        lea rdx, [t_newline]
        call print_z
        inc r12d
        jmp .fact
.facts: leave
.none:  ret
.say:   call put_fact
        cmp dword [rbx+L_WHICH], -1
        jne .said
        put ' '
        call put_facts.number
        mov rax, [rax]
        call put_int
        call put_facts.number
        mov rax, [rax+8]
        cmp rax, 1
        je .said
        push rax
        put '/'
        pop rax
        jmp put_int
.said:  ret
