; Objects joined by relations, a conceptual map. The idea is Nicolas Astorga's: every relation is written once and read
; from both sides, each kind of relation is one more dimension, and each word carries flags that say if it is an object, a
; relation or both. The flags are counts of how many times it is each thing, so they go off by themselves.
;
; A relation is three words: object, relation, object. It hangs from eight chains, one for each way of leaving words out,
; so any question finds its answers side by side without looking at the rest. The chains keep the order of writing.
;
; It shares the header of the lists and grids (estructuras.inc): D_USED = relations, D_MODE = MAP. Then:
MAP     = 3
M_WORDS  = 64                   ; table of words
M_CHAINS = 88                   ; table of chains
M_STAMP  = 112                  ; number of the last step taken
M_SIZE   = 120
; Table: address of its rows, how many there are (a power of two), records in it. Records of one row are linked.
X_ROWS = 0
X_CAP  = 8
X_USED = 16
; Every record starts with
X_NEXT = 0
X_HASH = 8
; Word
W_TEXT   = 16
W_OBJECT = 24                   ; the flags: how many times it is an object
W_LINK   = 32                   ; and a relation
W_STAMP  = 40                   ; step in which it was last reached
W_SIZE   = 48
; Chain
C_KEY   = 16                    ; three words; 0 = left out
C_FIRST = 40
C_LAST  = 48
C_COUNT = 56
C_SIZE  = 64
; Relation: its three words, and
R_CHAIN = 24                    ; for each chain, the one before and the one after
R_TAKES = 152

; Frame. The words are pushed in order before the call.
P_MAP  = 48                     ; below rbp
P_LINE = 56
P_N    = 64
P_KEY  = 88                     ; three words: 88, 80, 72
P_LIST = 96
P_NEW  = 104
P_ONLY = 112
P_THEN = 120
P_MASK = 128
P_HASH = 136
P_KEY2 = 160                    ; 160, 152, 144
P_WANTED = 184                  ; 184, 176, 168
macro map_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 168
  mov [rbp-P_MAP], rdx
  mov r8d, r8d
  mov [rbp-P_LINE], r8
  mov ecx, ecx
  mov [rbp-P_N], rcx }
macro map_leave { lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }

; rdx = address of the variable: an empty map
rt_map:
        push rsi
        mov rsi, rdx
        xor eax, eax
        xchg rax, [rsi]
        push r8
        call rt_free
        pop r8
        call empty_map
        mov [rsi], rax
        pop rsi
        ret
empty_map:
        mov ecx, M_SIZE
        call take
        mov qword [rax+D_MODE], MAP
        ret

; ---------------------------------------------------------------- tables

; rsi = table with rows, rax = hash -> rcx = address of its row
row_of: mov rcx, [rsi+X_CAP]
        dec rcx
        and rcx, rax
        shl rcx, 3
        add rcx, [rsi+X_ROWS]
        ret

table_put:                              ; rsi = table, rdi = record with its hash
        mov rcx, [rsi+X_CAP]
        cmp [rsi+X_USED], rcx
        jb .room
        add rcx, rcx                    ; born with two rows, and doubles when there are as many records
        jnz .grow
        mov ecx, 2
.grow:  call table_size
.room:  inc qword [rsi+X_USED]
table_link:
        mov rax, [rdi+X_HASH]
        call row_of
        mov rax, [rcx]
        mov [rdi+X_NEXT], rax
        mov [rcx], rdi
        ret

table_take:                             ; rsi = table, rdi = record: it leaves and its memory goes back
        mov rax, [rdi+X_HASH]
        call row_of
.look:  cmp [rcx], rdi
        je .found
        mov rcx, [rcx]                  ; X_NEXT is first
        jmp .look
.found: mov rax, [rdi+X_NEXT]
        mov [rcx], rax
        mov rax, rdi
        call free_text
        dec qword [rsi+X_USED]
        mov rcx, [rsi+X_CAP]
        cmp rcx, 2
        jbe .end
        mov rax, [rsi+X_USED]           ; a quarter used: half the rows go back
        shl rax, 2
        cmp rax, rcx
        ja .end
        shr rcx, 1
        jmp table_size
.end:   ret

table_size:                             ; rsi = table, rcx = rows it will have. Keeps rdi.
        push rdi
        push r13
        push r14
        push r15
        push rcx
        shl rcx, 3
        mov r8, [rbp-P_LINE]
        call take
        mov r13, [rsi+X_ROWS]
        mov r14, [rsi+X_CAP]
        mov [rsi+X_ROWS], rax
        pop qword [rsi+X_CAP]
        push r13
.row:   dec r14
        js .end
        mov rdi, [r13]
        add r13, 8
.record:
        test rdi, rdi
        jz .row
        mov r15, [rdi+X_NEXT]
        call table_link
        mov rdi, r15
        jmp .record
.end:   pop rax
        test rax, rax
        jz .done
        call free_text
.done:  pop r15
        pop r14
        pop r13
        pop rdi
        ret

; ---------------------------------------------------------------- words

; rax = text -> rdi = its word in the map or 0 (zero flag), rsi = table of words, [P_HASH]
find_word:
        push r13
        mov r13, rax
        mov rcx, [rax]
        mov r9, GOLD
        mov rdx, r9
.byte:  dec rcx
        js .mixed
        movzx r8d, byte [rax+8]
        inc rax
        xor rdx, r8
        imul rdx, r9
        jmp .byte
.mixed: rol rdx, 32                     ; the rows look at the low bits, and the high ones know more
        mov [rbp-P_HASH], rdx
        mov rsi, [rbp-P_MAP]
        add rsi, M_WORDS
        xor edi, edi
        cmp qword [rsi+X_CAP], 0
        je .end
        mov rax, rdx
        call row_of
        mov rdi, [rcx]
.look:  test rdi, rdi
        jz .end
        mov rax, [rbp-P_HASH]
        cmp rax, [rdi+X_HASH]
        jne .next
        mov rax, r13
        mov rcx, [rdi+W_TEXT]
        call rt_text_eq
        test eax, eax
        jnz .end
.next:  mov rdi, [rdi+X_NEXT]
        jmp .look
.end:   mov rax, r13
        pop r13
        test rdi, rdi
        ret

word_of:                                ; rax = text -> rdi = its word, new if it was not there
        call find_word
        jnz .end
        push rax
        mov ecx, W_SIZE
        mov r8, [rbp-P_LINE]
        call take
        mov rdi, rax
        pop rax
        mov [rdi+W_TEXT], rax
        mov rax, [rbp-P_HASH]
        mov [rdi+X_HASH], rax
        jmp table_put
.end:   ret

word_gone:                              ; rdi = word that lost one use: with both flags off it leaves the map
        mov rax, [rdi+W_OBJECT]
        or rax, [rdi+W_LINK]
        jnz .end
        mov rsi, [rbp-P_MAP]
        add rsi, M_WORDS
        jmp table_take
.end:   ret

; ---------------------------------------------------------------- chains

; Three words in P_KEY, eax = which count (1 first, 2 relation, 4 last) -> rdi = their chain or 0 (zero flag),
; rsi = table of chains, P_KEY2 and [P_HASH] = its key
find_chain:
        mov r9, GOLD
        xor edx, edx
        xor ecx, ecx
.word:  xor r8d, r8d
        bt eax, ecx
        jnc .out
        mov r8, [rbp-P_KEY+rcx*8]
.out:   mov [rbp-P_KEY2+rcx*8], r8
        xor rdx, r8
        imul rdx, r9
        rol rdx, 32
        inc ecx
        cmp ecx, 3
        jb .word
        mov [rbp-P_HASH], rdx
        mov rsi, [rbp-P_MAP]
        add rsi, M_CHAINS
        xor edi, edi
        cmp qword [rsi+X_CAP], 0
        je .end
        mov rax, rdx
        call row_of
        mov rdi, [rcx]
.look:  test rdi, rdi
        jz .end
        mov rax, [rbp-P_KEY2]
        cmp rax, [rdi+C_KEY]
        jne .next
        mov rax, [rbp-P_KEY2+8]
        cmp rax, [rdi+C_KEY+8]
        jne .next
        mov rax, [rbp-P_KEY2+16]
        cmp rax, [rdi+C_KEY+16]
        je .end
.next:  mov rdi, [rdi+X_NEXT]
        jmp .look
.end:   test rdi, rdi
        ret

; Three words pushed, rdx = map: joins them. Twice is the same as once.
rt_map_add:
        map_enter
        mov r14d, 2
.word:  mov rax, r14
        neg rax
        mov rax, [rbp+32+rax*8]         ; the first one is the farthest
        call word_of
        mov [rbp-P_KEY+r14*8], rdi
        dec r14
        jns .word
        mov eax, 7
        call find_chain
        jnz .end
        mov ecx, R_TAKES
        mov r8, [rbp-P_LINE]
        call take
        mov r13, rax
        mov rax, [rbp-P_KEY]
        mov [r13], rax
        inc qword [rax+W_OBJECT]
        mov rax, [rbp-P_KEY+8]
        mov [r13+8], rax
        inc qword [rax+W_LINK]
        mov rax, [rbp-P_KEY+16]
        mov [r13+16], rax
        inc qword [rax+W_OBJECT]
        xor r14d, r14d
.chain: mov eax, r14d
        call find_chain
        jnz .hang
        mov ecx, C_SIZE
        mov r8, [rbp-P_LINE]
        call take
        mov rdi, rax
        irps n, 0 8 16 {
        mov rax, [rbp-P_KEY2+n]
        mov [rdi+C_KEY+n], rax
        }
        mov rax, [rbp-P_HASH]
        mov [rdi+X_HASH], rax
        call table_put
.hang:  mov rcx, r14
        shl rcx, 4
        mov rax, [rdi+C_LAST]
        mov [rdi+C_LAST], r13
        mov [r13+R_CHAIN+rcx], rax
        test rax, rax
        jnz .after
        mov [rdi+C_FIRST], r13
        jmp .hung
.after: mov [rax+R_CHAIN+8+rcx], r13
.hung:  inc qword [rdi+C_COUNT]
        inc r14d
        cmp r14d, 8
        jb .chain
        mov rax, [rbp-P_MAP]
        inc qword [rax+D_USED]
.end:   map_leave

drop_relation:                          ; r13 = relation: lets go of everything it holds. Uses P_KEY.
        irps n, 0 8 16 {
        mov rax, [r13+n]
        mov [rbp-P_KEY+n], rax
        }
        xor r14d, r14d
.chain: mov eax, r14d
        call find_chain
        mov rcx, r14
        shl rcx, 4
        mov rax, [r13+R_CHAIN+rcx]      ; before
        mov rdx, [r13+R_CHAIN+8+rcx]    ; after
        lea r8, [rdi+C_FIRST]
        test rax, rax
        jz .first
        lea r8, [rax+R_CHAIN+8+rcx]
.first: mov [r8], rdx
        lea r8, [rdi+C_LAST]
        test rdx, rdx
        jz .last
        lea r8, [rdx+R_CHAIN+rcx]
.last:  mov [r8], rax
        dec qword [rdi+C_COUNT]
        jnz .next
        call table_take
.next:  inc r14d
        cmp r14d, 8
        jb .chain
        mov rdi, [rbp-P_KEY]
        dec qword [rdi+W_OBJECT]
        call word_gone
        mov rdi, [rbp-P_KEY+8]
        dec qword [rdi+W_LINK]
        call word_gone
        mov rdi, [rbp-P_KEY+16]
        dec qword [rdi+W_OBJECT]
        call word_gone
        mov rax, r13
        call free_text
        mov rax, [rbp-P_MAP]
        dec qword [rax+D_USED]
        ret

; ---------------------------------------------------------------- how a question is read

; The words pushed become the ones of the map -> r15 = address of the first one (the next is 8 below); zero flag set
; if one is not there
known_words:
        mov rax, [rbp-P_N]
        lea r15, [rbp+rax*8+8]
        mov r13, r15
        mov r14, rax
.next:  mov rax, [r13]
        call find_word
        jz .end
        mov [r13], rdi
        sub r13, 8
        dec r14
        jnz .next
        or eax, 1
.end:   ret

; The flags decide -> eax = READ_x, 0 if it says nothing
READ_ON      = 1                ; object relation relation... : what is reached
READ_BACK    = 2                ; relation relation... object : from where it is reached
READ_BETWEEN = 3                ; object object : what joins them
READ_REACHED = 4                ; object relation... object : the last one, if it is reached
read_question:
        mov rcx, [rbp-P_N]
        cmp qword [rbp-P_ONLY], 0       ; written with a comma: two objects
        jne .between
        mov rdx, r15
        xor r8d, r8d                    ; relations at the start
.start: mov rax, [rdx]
        cmp qword [rax+W_LINK], 0
        je .started
        sub rdx, 8
        inc r8
        cmp r8, rcx
        jb .start
.started:
        mov rdx, rcx
        neg rdx
        lea rdx, [r15+rdx*8+8]          ; the last word
        mov r11, [rdx]
        xor r9d, r9d                    ; and at the end
.finish:
        mov rax, [rdx]
        cmp qword [rax+W_LINK], 0
        je .finished
        add rdx, 8
        inc r9
        cmp r9, rcx
        jb .finish
.finished:
        mov r10, [r15]
        mov rdx, [r10+W_OBJECT]         ; is the first one an object? and the last one?
        mov r11, [r11+W_OBJECT]
        dec rcx
        mov eax, READ_ON
        test rdx, rdx
        jz .back
        cmp r9, rcx
        jae .end
.back:  mov eax, READ_BACK
        test r11, r11
        jz .none
        cmp r8, rcx
        jae .end
        test rdx, rdx
        jz .none
        mov eax, READ_BETWEEN
        cmp rcx, 1
        je .end
        mov rdx, r15                    ; everything in the middle has to be a relation
.middle:
        sub rdx, 8
        dec rcx
        jz .reached
        mov rax, [rdx]
        cmp qword [rax+W_LINK], 0
        jne .middle
.none:  xor eax, eax
        ret
.reached:
        mov eax, READ_REACHED
.end:   ret
.between:
        mov eax, READ_BETWEEN
        ret

; n words pushed (ecx), rdx = map, r9d = 1 if they had a comma, r8d = line -> rax = a new list with the answers
rt_map_ask:
        map_enter
        mov r9d, r9d
        mov [rbp-P_ONLY], r9
        mov qword [rbp-P_LIST], 0
        lea rdx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_list
        call known_words
        jz .end
        call read_question
        test eax, eax
        jz .end
        cmp eax, READ_BETWEEN
        je .between
        mov [rbp-P_ONLY], rax
        mov r13, r15                    ; where it starts, and how many steps
        mov r14d, -8
        mov rcx, [rbp-P_N]
        dec rcx
        cmp eax, READ_BACK
        jne .on
        mov r14d, 8
        neg rcx
        lea r13, [r15+rcx*8]
        neg rcx
.on:    cmp eax, READ_REACHED
        jne .steps
        dec rcx
.steps: movsxd r14, r14d
        mov [rbp-P_N], rcx
        mov rax, [r13]
        mov rcx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_append
.step:  add r13, r14
        call one_step
        dec qword [rbp-P_N]
        jnz .step
        cmp qword [rbp-P_ONLY], READ_REACHED
        jne .texts
        add r13, r14                    ; only the one that was asked for
        mov rax, [r13]
        mov rcx, [rbp-P_MAP]
        mov rcx, [rcx+M_STAMP]
        mov r13, rax
        cmp [rax+W_STAMP], rcx
        pushfq
        lea rdx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_list
        popfq
        jne .end
        mov rax, r13
        mov rcx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_append
        jmp .texts
.between:                               ; from both sides, each relation once
        mov rax, [rbp-P_MAP]
        inc qword [rax+M_STAMP]
        mov r13, [r15]
        mov r14, [r15-8]
        mov r15d, 2
.side:  mov [rbp-P_KEY], r13
        mov [rbp-P_KEY+16], r14
        mov eax, 5
        mov ecx, 8
        call reach
        xchg r13, r14
        dec r15d
        jnz .side
.texts: mov rcx, [rbp-P_LIST]           ; from words to their texts
        mov rsi, [rcx+D_PTR]
        mov rcx, [rcx+D_USED]
.text:  dec rcx
        js .end
        mov rax, [rsi+rcx*8]
        mov rax, [rax+W_TEXT]
        mov [rsi+rcx*8], rax
        jmp .text
.end:   mov rax, [rbp-P_LIST]
        map_leave

one_step:                               ; [r13] = relation, r14 = -8 onwards or 8 backwards: P_LIST moves one step
        push r15
        mov rax, [rbp-P_MAP]
        inc qword [rax+M_STAMP]
        mov rax, [rbp-P_LIST]
        mov [rbp-P_NEW], rax
        mov qword [rbp-P_LIST], 0
        lea rdx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_list
        xor r15d, r15d
.next:  mov rcx, [rbp-P_NEW]
        cmp r15, [rcx+D_USED]
        jae .end
        mov rcx, [rcx+D_PTR]
        mov rdx, [rcx+r15*8]
        mov rax, [r13]
        mov [rbp-P_KEY+8], rax
        mov [rbp-P_KEY], rdx
        mov [rbp-P_KEY+16], rdx
        mov eax, 3
        mov ecx, 16
        test r14, r14
        js .go
        mov eax, 6
        xor ecx, ecx
.go:    call reach
        inc r15
        jmp .next
.end:   mov rax, [rbp-P_NEW]
        call rt_free
        pop r15
        ret

; P_KEY and eax as find_chain, ecx = which word of each relation answers (0, 8 or 16): to P_LIST, once in each step
reach:  push r13
        push r14
        push r15
        mov r14d, ecx
        mov r15d, eax
        shl r15d, 4
        call find_chain
        jz .end
        mov r13, [rdi+C_FIRST]
.next:  mov rax, [r13+r14]
        mov rcx, [rbp-P_MAP]
        mov rcx, [rcx+M_STAMP]
        cmp [rax+W_STAMP], rcx
        je .seen
        mov [rax+W_STAMP], rcx
        mov rcx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_append
.seen:  mov r13, [r13+R_CHAIN+8+r15]
        test r13, r13
        jnz .next
.end:   pop r15
        pop r14
        pop r13
        ret

; n words pushed (ecx from 1 to 3), rdx = map, r9d as above: three cut that relation; two, the ones that would answer;
; one, all the ones where it is an object or, if it is only a relation, all of its kind. What is not there does not
; matter.
rt_map_drop:
        map_enter
        mov r9d, r9d
        mov [rbp-P_ONLY], r9
        call known_words
        jz .end
        mov rax, [r15]
        irps n, 0 8 16 {
        mov [rbp-P_WANTED+n], rax
        }
        mov rcx, [rbp-P_N]
        cmp rcx, 2
        je .two
        ja .three
        mov eax, 1                      ; where it is the first, and then where it is the last
        mov edx, 4
        mov rcx, [r15]
        cmp qword [rcx+W_OBJECT], 0
        jne .chosen
        mov eax, 2
        xor edx, edx
        jmp .chosen
.three: mov rax, [r15-8]
        mov [rbp-P_WANTED+8], rax
        mov rax, [r15-16]
        mov [rbp-P_WANTED+16], rax
        mov eax, 7
        xor edx, edx
        jmp .chosen
.two:   call read_question
        mov rcx, [r15-8]
        xor edx, edx
        test eax, eax
        jz .end
        cmp eax, READ_ON
        jne .last
        mov [rbp-P_WANTED+8], rcx
        mov eax, 3
        jmp .chosen
.last:  mov [rbp-P_WANTED+16], rcx      ; the relation is already in the middle
        cmp eax, READ_BACK
        mov eax, 6
        je .chosen
        mov eax, 5                      ; what joins them, from both sides
        mov edx, 5
.chosen:
        mov [rbp-P_MASK], rax
        mov [rbp-P_THEN], rdx
        mov r14, [rbp-P_N]              ; held while they are used: one could leave with its last relation
        mov r13, r15
.hold:  mov rax, [r13]
        inc qword [rax+W_OBJECT]
        sub r13, 8
        dec r14
        jnz .hold
.pass:  irps n, 0 8 16 {
        mov rax, [rbp-P_WANTED+n]
        mov [rbp-P_KEY+n], rax
        }
        mov rax, [rbp-P_MASK]
        call find_chain
        jz .passed
        mov r13, [rdi+C_FIRST]
.cut:   mov rcx, [rbp-P_MASK]
        shl ecx, 4
        push qword [r13+R_CHAIN+8+rcx]
        call drop_relation
        pop r13
        test r13, r13
        jnz .cut
.passed:
        xor eax, eax                    ; once more, the other way around
        xchg rax, [rbp-P_THEN]
        mov [rbp-P_MASK], rax
        mov rcx, [rbp-P_WANTED]
        xchg rcx, [rbp-P_WANTED+16]
        mov [rbp-P_WANTED], rcx
        test eax, eax
        jnz .pass
.let_go:
        mov rdi, [r15]
        dec qword [rdi+W_OBJECT]
        call word_gone
        sub r15, 8
        dec qword [rbp-P_N]
        jnz .let_go
.end:   map_leave

; ---------------------------------------------------------------- the whole map

first_relation:                         ; -> r13 = the first one written, or 0
        xor eax, eax
        xor r13d, r13d
        call find_chain
        jz .end
        mov r13, [rdi+C_FIRST]
.end:   ret

; rax = map, r8d = line -> rax = another one, equal and independent
map_copy:
        mov rdx, rax
        map_enter
        mov r8, [rbp-P_LINE]
        call empty_map
        mov r14, rax
        call first_relation
.next:  test r13, r13
        jz .end
        irps n, 0 8 16 {
        mov rax, [r13+n]
        push qword [rax+W_TEXT]
        }
        mov rdx, r14
        mov r8, [rbp-P_LINE]
        call rt_map_add
        add rsp, 24
        mov r13, [r13+R_CHAIN+8]
        jmp .next
.end:   mov rax, r14
        map_leave

; rax = map: each relation in its line
map_show:
        mov rdx, rax
        map_enter
        call first_relation
        test r13, r13
        jz .end
.next:  irps n, 0 8 16 {
        mov rax, [r13+n]
        mov rax, [rax+W_TEXT]
        call rt_text
        if n < 16
        call rt_space
        end if
        }
        mov r13, [r13+R_CHAIN+8]
        test r13, r13
        jz .end
        lea rdx, [m_newline]
        mov ecx, 1
        call rt_write
        jmp .next
.end:   map_leave

; rax = map: gives back everything but its header. Keeps rax.
map_clear:
        push rsi
        push rdi
        push r13
        push r14
        push rax
        mov r14, rax
        lea rsi, [r14+M_CHAINS]
        call .table
        lea rsi, [r14+M_WORDS]
        call .table
        pop rax
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret
.table: mov rdi, [rsi+X_CAP]
        test rdi, rdi
        jz .empty
.row:   dec rdi
        js .rows
        mov rax, [rsi+X_ROWS]
        mov r13, [rax+rdi*8]
.record:
        test r13, r13
        jz .row
        push qword [r13+X_NEXT]
        lea rax, [r14+M_CHAINS]
        cmp rax, rsi
        jne .plain
        mov rax, [r13+C_KEY]            ; the chain with nothing chosen has every relation
        or rax, [r13+C_KEY+8]
        or rax, [r13+C_KEY+16]
        jnz .plain
        push r13
        mov r13, [r13+C_FIRST]
.relation:
        push qword [r13+R_CHAIN+8]
        mov rax, r13
        call free_text
        pop r13
        test r13, r13
        jnz .relation
        pop r13
.plain: mov rax, r13
        call free_text
        pop r13
        jmp .record
.rows:  mov rax, [rsi+X_ROWS]
        jmp free_text
.empty: ret
