; A real genome, an idea of Nicolas Astorga: the data of a seed can be genes of a living being, written as they are published.
;       FV V A
;       nd6 ATAGTAAAAGTGTTTTTTGTTTTAGCTGTT TTAAGTAGGATT TAA A
; Its letters are read three at a time, as a cell does, from the first one to the first end. Each three ask for one of 20 amino
; acids, and each amino acid asks for a gene of the mother. So that list is a cell that reads her own protein and not the luck, and
; its daughters read on from there. Her numbers are how many times she uses each amino acid.
;
; Which amino acid goes with which gene is ours, not of nature: both in their order, the 20 along the genes of the shape. With FV and
; V they are 20 too. When there are more genes, the codons that say the same amino acid share out the ones that fall to it. How many
; times a letter is in the shape does not weigh here: how often each gene is read is for the genome to say.
;
; Two genetic codes are known: the common one, and the one of the mitochondria of a worm or an insect. TGA is an end in the first
; one, so if it is in the middle of some gene, it is the second one. The first three letters always say methionine.
T_GENOME = 6                    ; only here: afterwards those lists are of T_INT
AMINOS   = 20
P_PTR    = 0                    ; for each list: the genes it reads, and how many. 0 if it is not a genome
P_LEN    = 8
P_SIZE   = 16

translate:                              ; r12d = how many elements there are
        push rbx rsi rdi r12 r13 r14 r15
        mov [genome], 0
        mov r15d, r12d
        mov rbx, [strand]
        mov ecx, [ndata]
.any:   cmp dword [rbx+D_KIND], T_GENOME
        je .there
        add rbx, D_SIZE
        dec ecx
        jnz .any
        jmp .end
.there: mov [genome], 1
        mov ecx, [ndata]
        shl rcx, 4
        call reserve
        mov [proteins], rax
        mov rcx, [src_len]
        add rcx, 16
        call reserve
        mov rdi, rax                    ; the letters of each list, together
        mov [ring], 0
        mov rbx, [strand]
        xor r12d, r12d
.join:  cmp dword [rbx+D_KIND], T_GENOME
        jne .joined
        mov r14, rdi
        mov r9d, [rbx+D_FIRST]
        shl r9, 4
        add r9, [items]
        mov r8d, [rbx+D_COUNT]
.piece: mov rsi, [r9+E_PTR]
        mov ecx, [r9+E_LEN]
        rep movsb
        add r9, E_SIZE
        dec r8d
        jnz .piece
        mov eax, r12d
        shl rax, 4
        add rax, [proteins]
        mov [rax+P_PTR], r14
        mov rcx, rdi
        sub rcx, r14
        mov [rax+P_LEN], rcx
        mov rsi, r14
.middle:
        sub rcx, 3
        cmp rcx, 3
        jl .joined                      ; that one was the last
        mov eax, [rsi]
        and eax, 0FFFFFFh
        cmp eax, 'TGA'
        jne .not_ring
        mov [ring], 1
.not_ring:
        add rsi, 3
        jmp .middle
.joined:
        add rbx, D_SIZE
        inc r12d
        cmp r12d, [ndata]
        jb .join
        call codons

        mov ecx, [ndata]                ; the elements there were, and 20 for each list
        inc ecx
        imul ecx, AMINOS
        add ecx, r15d
        shl rcx, 4
        call reserve
        mov rdi, rax
        mov rsi, [items]
        mov [items], rax
        mov ecx, r15d
        add ecx, ecx
        rep movsq
        mov ecx, [ndata]
        imul rcx, AMINOS*16
        call reserve
        mov [numbers], rax
        mov rcx, [src_len]
        shl rcx, 2
        call reserve
        mov [dna], rax
        mov r14, rax                    ; the genes of all of them, one after another
        mov rbx, [strand]
        xor r12d, r12d
.list:  cmp dword [rbx+D_KIND], T_GENOME
        jne .next
        call read_protein
.next:  add rbx, D_SIZE
        inc r12d
        cmp r12d, [ndata]
        jb .list
        sub r14, [dna]
        shr r14, 2
        mov [ndna], r14d

        lea rax, [t_amino]              ; and the names of the rows, in one more list
        mov [rbx+D_PTR], rax
        mov dword [rbx+D_LEN], T_AMINO_LEN
        mov eax, [shape_line]
        mov [rbx+D_LINE], eax
        mov dword [rbx+D_KIND], T_TX
        mov dword [rbx+D_COUNT], AMINOS
        mov [rbx+D_FIRST], r15d
        inc [ndata]
        shl r15, 4
        add r15, [items]
        lea rsi, [amino_names]
        mov ecx, AMINOS
.name:  mov [r15+E_PTR], rsi
        xor edx, edx
.letter:
        inc rsi
        inc edx
        cmp byte [rsi], 0
        jne .letter
        inc rsi
        mov [r15+E_LEN], edx
        mov dword [r15+E_BARE], 1
        add r15, E_SIZE
        dec ecx
        jnz .name
.end:   pop r15 r14 r13 r12 rdi rsi rbx
        ret

read_protein:                           ; the list rbx, number r12: its genes go to r14, and its counts to the element r15 on
        mov r13d, r12d
        shl r13, 4
        add r13, [proteins]
        mov rsi, [r13+P_PTR]
        mov r8, [r13+P_LEN]
        mov [r13+P_PTR], r14
        lea rdi, [amino_count]
        xor eax, eax
        mov ecx, AMINOS/2
        rep stosq
        mov edx, 1                      ; the first one
.codon: sub r8, 3
        js .over
        call codon_number
        add rsi, 3
        lea rcx, [says]
        cmp byte [rcx+rax], -1
        je .over
        test edx, edx
        jz .not_first
        mov eax, CODON_ATG
        xor edx, edx
.not_first:
        movzx r9d, byte [rcx+rax]
        lea rcx, [amino_count]
        inc dword [rcx+r9*4]
        lea rcx, [asks]
        mov eax, [rcx+rax*4]
        mov [r14], eax
        add r14, 4
        jmp .codon
.over:  mov rax, r14
        sub rax, [r13+P_PTR]
        shr rax, 2
        mov [r13+P_LEN], rax
        jnz .says
        mov rax, [rbx+D_PTR]
        mov [tok_ptr], rax
        mov eax, [rbx+D_LEN]
        mov [tok_len], eax
        mov eax, [rbx+D_LINE]
        mov [tok_line], eax
        lea rdx, [t_mute]
        jmp compile_error
.says:  mov dword [rbx+D_KIND], T_INT
        mov dword [rbx+D_COUNT], AMINOS
        mov [rbx+D_FIRST], r15d
        lea rsi, [amino_count]
        mov r9d, AMINOS
.count: mov rdi, [numbers]              ; written, as the others are
        add [numbers], 16
        add rdi, 16
        mov r10, rdi
        mov eax, [rsi]
        add rsi, 4
        mov ecx, 10
.digit: xor edx, edx
        div ecx
        add dl, '0'
        dec rdi
        mov [rdi], dl
        test eax, eax
        jnz .digit
        sub r10, rdi
        mov ecx, r15d
        shl rcx, 4
        add rcx, [items]
        mov [rcx+E_PTR], rdi
        mov [rcx+E_LEN], r10d
        inc r15d
        dec r9d
        jnz .count
        ret

codon_number:                           ; the three letters at rsi -> rax, with T C A G as 0 1 2 3
        push rcx rdx
        xor eax, eax
        xor ecx, ecx
.letter:
        movzx edx, byte [rsi+rcx]       ; T 54h, C 43h, A 41h, G 47h
        shl eax, 2
        cmp dl, 'T'
        je .next
        inc eax
        cmp dl, 'C'
        je .next
        inc eax
        cmp dl, 'A'
        je .next
        inc eax
.next:  inc ecx
        cmp ecx, 3
        jb .letter
        pop rdx rcx
        ret

codons:                                 ; -> [says] = the amino acid of each codon, -1 if it is an end; [asks] = its gene
        push rbx rsi rdi r12 r13
        lea rsi, [common_code]
        lea rdi, [says]
        mov ecx, 64
        rep movsb
        cmp [ring], 0
        je .code
        lea rdi, [says]
        mov byte [rdi+CODON_TGA], AMINO_W
        mov byte [rdi+CODON_ATA], AMINO_M
        mov word [rdi+CODON_AGA], AMINO_S*101h ; and AGG
.code:  mov ecx, [ngenes]               ; the genes of the shape, each one once
        shl rcx, 2
        call reserve
        mov r12, rax
        xor r13d, r13d
        xor ebx, ebx
.gene:  mov rdx, [pool]
        mov ecx, [npool]
.look:  cmp [rdx], ebx
        je .in
        add rdx, 4
        dec ecx
        jnz .look
        jmp .out
.in:    mov [r12+r13*4], ebx
        inc r13d
.out:   inc ebx
        cmp ebx, [ngenes]
        jb .gene
        mov [pool], r12
        mov [npool], r13d
        xor ebx, ebx
.codon: lea rsi, [says]
        movzx edi, byte [rsi+rbx]
        cmp edi, 0FFh
        je .next
        xor r8d, r8d                    ; how many before it say the same
        xor ecx, ecx
.before:
        cmp ecx, ebx
        je .known
        cmp dil, [rsi+rcx]
        jne .not_same
        inc r8d
.not_same:
        inc ecx
        jmp .before
.known: mov ecx, AMINOS
        lea eax, [rdi+1]
        imul eax, r13d
        xor edx, edx
        div ecx
        mov r9d, eax                    ; where the next one begins
        mov eax, edi
        imul eax, r13d
        xor edx, edx
        div ecx
        mov r10d, eax
        sub r9d, eax
        jz .only
        mov eax, r8d
        xor edx, edx
        div r9d
        add r10d, edx
.only:  mov eax, [r12+r10*4]
        lea rcx, [asks]
        mov [rcx+rbx*4], eax
.next:  inc ebx
        cmp ebx, 64
        jb .codon
        pop r13 r12 rdi rsi rbx
        ret
