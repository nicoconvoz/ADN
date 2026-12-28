; The mother, an idea of Nicolas Astorga: a program is born from two sequences, and every birth is another program.
;       BJ JB A                         the shape: which operations it can be made of, not what it will be
;       nombre Ana Luis Eva A           the parameters: only lists
;       edad 52 20 35 A
; Each letter asks for genes (madre.adn). Luck (suerte.inc) chooses a list, which genes and in what order, and what one leaves is
; what the next one takes. A gene always ends and there are only so many, so every child ends. Children are as long as the
; shape, or three genes if it has less (that three is a criterion).
;
; The child is written next to the .exe with the hash of its own text as its name. So nobody is born twice: if that file is there,
; the one that follows is tried, and only when all have been born does one come back. Nothing is overwritten.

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
N_GSIZE = 32

conceive:
        call rewind
        cmp [tok], K_BJ
        jb .none
        cmp [tok], K_OJ
        ja .none
        push rsi
        call read_genes
        pop rsi
        call read_shape
        call read_lists
        call check_lists
        call toss
        mov rax, [luck]
        mov rdx, [src]
        mov rcx, [src_len]
        call hash_text
        mov [luck], rax
        call first_way
        call unborn
        mov rax, [child]
        mov [src], rax
        mov rax, [child_len]
        mov [src_len], rax
        mov [nested], 1
.none:  ret

; ---------------------------------------------------------------- the genes, and the two sequences

read_genes:                             ; mother_text -> [genes], [ngenes], [last_gene] = how it ends
        mov ecx, MOTHER_SIZE
        shl rcx, 3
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
        lea rax, [rsi+1]
        mov [rdi+N_GBODY], rax
        add rdi, N_GSIZE
        inc r8d
.skip:  cmp byte [rsi], 10
        lea rsi, [rsi+1]
        jne .skip
        jmp .line
.end:   sub rdi, N_GSIZE
        mov [rdi+N_GEND], r9
        mov [last_gene], rdi
        dec r8d
        mov [ngenes], r8d
        ret

read_shape:                             ; -> [pool] = the genes of each letter, [npool], [most]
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
        lea rdx, [t_shape]
        cmp eax, K_BJ
        jb compile_error
        cmp eax, K_OJ
        ja compile_error
        mov rax, [tok_ptr]
        movzx eax, word [rax]
        mov rdx, [genes]
        mov ecx, [ngenes]
        mov r13d, r12d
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
        lea rdx, [t_no_gene]
        cmp r12d, r13d
        je compile_error
        inc ebx
        call next_token
        jmp .letter
.end:   mov [npool], r12d
        mov eax, 3
        cmp ebx, eax
        cmovb ebx, eax
        mov [most], ebx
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
        lea rdx, [t_capitals]
        jmp compile_error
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

; ---------------------------------------------------------------- the way of a child: [way_list], and [way] = its genes, from 1, up to a 0

first_way:                              ; by luck
        mov ecx, [most]
        lea rcx, [rcx*4+8]
        push rcx
        call reserve
        mov [way], rax
        pop rcx
        call reserve
        mov [first], rax
        mov ecx, [nable]
        call draw
        mov [way_list], eax
        mov rbx, [way]
        mov r12d, [most]
        mov ecx, [npool]                ; at least one
        call draw
        inc eax
.gene:  mov [rbx], eax
        add rbx, 4
        dec r12d
        jz .end
        mov ecx, [npool]                ; and then one more, or none: all the same to luck
        inc ecx
        call draw
        test eax, eax
        jnz .gene
.end:   call way_rows
        jnc .whole
        mov dword [rdx], 0              ; a gene without two rows is where it ends
.whole: mov eax, [way_list]
        mov [first_list], eax
        mov rsi, [way]
        mov rdi, [first]
        mov ecx, [most]
        inc ecx
        rep movsd
        ret

way_gene:                               ; eax = number in the way -> rax = its gene
        dec eax
        mov rcx, [pool]
        mov eax, [rcx+rax*4]
        shl rax, 5
        add rax, [genes]
        ret

chosen:                                 ; -> rbx = the list it starts from
        mov rax, [able]
        mov ecx, [way_list]
        mov ebx, [rax+rcx*4]
        shl rbx, 5
        add rbx, [strand]
        ret

way_rows:                               ; carry set if some gene has less than two rows; rdx = it
        push rbx
        call chosen
        mov r8d, [rbx+D_COUNT]
        mov rdx, [way]
.gene:  mov eax, [rdx]
        test eax, eax
        jz .fits
        cmp r8d, 2
        jb .no
        call way_gene
        mov al, [rax+3]
        cmp al, '='
        je .next
        cmp al, '-'
        je .less
        cmp al, '/'
        je .half
        mov r8d, 1
        jmp .next
.less:  dec r8d
        jmp .next
.half:  shr r8d, 1
.next:  add rdx, 4
        jmp .gene
.fits:  clc
        pop rbx
        ret
.no:    stc
        pop rbx
        ret

next_way:                               ; the one that follows; all of them come before the first one does again
        mov rbx, [way]
        xor ecx, ecx
.len:   cmp dword [rbx+rcx*4], 0
        je .longer
        inc ecx
        jmp .len
.longer:
        cmp ecx, [most]
        je .last
        mov dword [rbx+rcx*4], 1
        mov dword [rbx+rcx*4+4], 0
        call way_rows
        jnc .end
        mov dword [rdx], 0              ; nothing fits after that one
        mov rcx, rdx
        sub rcx, rbx
        shr ecx, 2
.last:  mov eax, [rbx+rcx*4-4]
        inc eax
        cmp eax, [npool]
        ja .shorter
        mov [rbx+rcx*4-4], eax
        ret
.shorter:
        dec ecx
        mov dword [rbx+rcx*4], 0
        jnz .last
        mov dword [rbx], 1
        mov eax, [way_list]
        inc eax
        cmp eax, [nable]
        jb .list
        xor eax, eax
.list:  mov [way_list], eax
.end:   ret

unborn:                                 ; writes children until one has not been born; [again] = 1 if all have
        mov [again], 0
.child: call write_child
        call name_child
        call is_born
        jc .end
        cmp [again], 0
        jne .end
        call next_way
        mov eax, [way_list]
        cmp eax, [first_list]
        jne .child
        mov rsi, [way]
        mov rdi, [first]
.same:  mov eax, [rsi]
        cmp eax, [rdi]
        jne .child
        add rsi, 4
        add rdi, 4
        test eax, eax
        jnz .same
        mov [again], 1
        jmp .child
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

put_story:                                ; edad, BJ vecinos, JB espejo
        push rbx r12
        call chosen
        mov rdx, [rbx+D_PTR]
        mov ecx, [rbx+D_LEN]
        call put_text
        mov r12, [way]
.gene:  mov eax, [r12]
        test eax, eax
        jz .end
        call way_gene
        mov rbx, rax
        put ', '
        mov rdx, rbx
        mov ecx, 3
        call put_text
        mov rdx, [rbx+N_GNAME]
        mov ecx, [rbx+N_GLEN]
        call put_text
        add r12, 4
        jmp .gene
.end:   pop r12 rbx
        ret

put_child:                              ; -> rdi
        push rbx r12 r13
        xor edi, edi
        put '# La madre de ADN hizo nacer este programa: '
        call put_story
        put 10
        mov eax, [shape_line]
        call put_line
        put 'M principal', 10
        call chosen
        mov eax, [rbx+D_LINE]
        call put_line
        put 'FI valor0 '
        xor r12d, r12d
.value: call put_item
        put ' '
        inc r12d
        cmp r12d, [rbx+D_COUNT]
        jb .value
        put 'A', 10
        mov eax, [rbx+D_LINE]
        call put_line
        put 'FI nombre0 '
        xor r12d, r12d
.name:  call put_row_name
        put ' '
        inc r12d
        cmp r12d, [rbx+D_COUNT]
        jb .name
        put 'A', 10
        mov eax, T_INT
        cmp dword [rbx+D_KIND], T_DEC
        mov ecx, T_DEC
        cmove eax, ecx
        mov [child_type], eax
        xor r12d, r12d
.gene:  mov rax, [way]
        mov eax, [rax+r12*4]
        test eax, eax
        jz .last
        call way_gene
        mov rbx, rax
        push rbx                        ; where it leaves its rows
        lea rbx, [new_rows]
        lea rax, [new_rows_end]
        call put_lines
        pop rbx
        call put_gene
        inc r12d
        jmp .gene
.last:  mov rbx, [last_gene]
        call put_gene
        pop r13 r12 rbx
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

put_row_name:                           ; the texts of the row r12, or the name of the list rbx and its number
        push rbx r13 r14
        mov r13, rbx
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
.end:   pop r14 r13 rbx
        ret
.number:
        put '"'
        mov rdx, [r13+D_PTR]
        mov ecx, [r13+D_LEN]
        call put_text
        put ' '
        lea eax, [r12+1]
        call put_number
        dec rdi                         ; the space
        put '"'
        jmp .end

put_gene:                               ; the body of the gene rbx, that takes the rows r12
        push rbx r13
        mov r13, [rbx+N_GBODY]
        mov rbx, [rbx+N_GEND]
        jmp put_lines.line
put_lines:                              ; the same with what goes from rbx to rax
        push rbx r13
        mov r13, rbx
        mov rbx, rax
.line:  cmp r13, rbx
        jae .end
        mov eax, [shape_line]
        call put_line
.byte:  mov al, [r13]
        cmp al, 13
        je .skip
        cmp al, '@'
        je .hole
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
.hole:  mov al, [r13+1]
        add r13, 2
        cmp al, 't'
        je .type
        cmp al, 'b'                     ; @a or @b
        sete al
        movzx eax, al
        add eax, r12d
        call put_number
        dec rdi                         ; the space
        jmp .byte
.type:  lea rdx, [t_cut_int]
        cmp [child_type], T_DEC
        jne .typed
        lea rdx, [t_cut_dec]
.typed: call put_z
        jmp .byte
.end:   pop r13 rbx
        ret

; ---------------------------------------------------------------- its name, and its file

name_child:                             ; [plain] -> [child_name] = the .exe without its end, _, the hash and .adn
        mov rax, [child_name]
        test rax, rax
        jnz .room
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
        lea rcx, [rcx*2+64]
        call reserve
        mov [child_name], rax
.room:  mov rdi, rax
        mov rsi, [out_name]
        mov ecx, [name_len]
        rep movsw
        mov ax, '_'
        stosw
        mov rax, GOLD
        mov rdx, [plain]
        mov rcx, [plain_len]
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
.tell:  lea rdx, [t_luck]
        call print_z
        mov rax, [turns]
        call print_num
        lea rdx, [t_turns]
        call print_z
        mov eax, [racers]
        call print_num
        lea rdx, [t_racers]
        call print_z
        lea rdx, [t_born]
        cmp [again], 0
        je .how
        lea rdx, [t_again]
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
        mov [nest_out], 0
        xor edi, edi
        call put_story
        lea rcx, [rdi+16]
        call reserve
        mov [nest_out], rax
        xor edi, edi
        call put_story
        mov rdx, [nest_out]
        call print_z
        lea rdx, [t_newline]
        call print_z
        leave
.none:  ret
