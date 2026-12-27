; Objects joined by relations, a conceptual map. The idea is Nicolas Astorga's: every relation is written once and read
; from both sides, each kind of relation is one more dimension, and each word carries flags that say if it is an object, a
; relation or both. The flags are counts of how many times it is each thing, so they go off by themselves.
;
; Also his: the map does not know what is joined to what until somebody asks, and then it looks one step away, only in
; that direction. Writing a relation just adds it to a row, and each object holds the end of its own ropes: the ones that
; leave it and the ones that arrive. A question follows the ropes of one object on one side.
;
; An object with many ropes of different kinds would make every question walk past the ones that are not asked for. Only
; that object, and only on that side, gets them sorted by kind, and only once the steps already wasted would have paid
; for it (each_rope). What nobody asks is never sorted.
;
; A word is a name or a value: 52 is an object like any other, so "ana edad 52" is a relation and is read from both sides.
; Each word says what it is in its two lowest bits: the numbers have them already (grandes.inc), and the rest use the two
; combinations left.
;   00 small number   01 big number, and the word owns its digits   10 text   11 si or no
;
; It shares the header of the lists and grids (estructuras.inc): D_PTR = row of relations, D_CAP = its room, D_USED =
; relations alive, D_MODE = MAP. Then:
MAP     = 3
M_WORDS  = 64                   ; table of words
M_GROUPS = 88                   ; table of ropes sorted by kind
M_STAMP  = 112                  ; number of the last step taken
M_TOP    = 120                  ; relations written in the row, alive or cut
M_HEADS  = 128                  ; to know if a relation is there: as many heads of chains as room in the row
M_SIZE   = 136
; Table: address of its rows, how many there are (a power of two), records in it. Records of one row are linked.
X_ROWS = 0
X_CAP  = 8
X_USED = 16
; Every record starts with
X_NEXT = 0
X_HASH = 8
; Word
W_VALUE   = 16
W_LINK   = 24                   ; flag: how many times it is a relation
W_STAMP  = 32                   ; step in which it was last reached
W_OUT    = 40                   ; the side of the ropes that leave it
W_IN     = 80                   ; and of the ones that arrive
W_SIZE   = 120
; Side
S_COUNT  = 0                    ; ropes alive; the flag of an object is the sum of both sides
S_FIRST  = 8                    ; relations are named by their place in the row, from 1
S_LAST   = 16
S_WASTE  = 24                   ; steps that sorting would have saved
S_SORTED = 32                   ; 1 if its ropes are also in groups
SIDE     = W_IN - W_OUT
; Group: the ropes of one word, on one side, of one kind
G_WORD  = 16
G_KIND  = 24
G_SIDE  = 32
G_LIST  = 40                    ; their places in the row, cut ones included
G_SIZE  = 48
; Relation in the row. Its first word is 0 if it was cut.
R_FROM  = 0
R_KIND  = 8
R_TO    = 16
R_ROPE  = 24                    ; the next one of the same first word, and of the same last word
R_CHAIN = 40
R_SIZE  = 48

; When to sort, in steps along a rope. Measured, see documentacion/bitacora.md: a step takes 2.95 ns on a Pentium G5420.
LOOKUP_STEPS = 2                ; finding a group, 5 ns
SORT_STEPS   = 217              ; sorting each rope, up to 640 ns when every one is of a different kind. So sorting never
                                ; costs more than what was already wasted.

; Frame. The words are pushed in order before the call.
P_MAP    = 48                   ; below rbp
P_LINE   = 56
P_N      = 64
P_KEY    = 88                   ; three words: 88, 80, 72
P_LIST   = 96
P_NEW    = 104
P_ONLY   = 112
P_HASH   = 120
P_DO     = 128                  ; of each_rope: what to do with each one
P_KIND   = 136
P_SIDE   = 144
P_OTHER  = 152                  ; if it is not 0, the word at the other end
P_ANSWER = 160                  ; which word answers
P_GROUP  = 184                  ; key of a group: 184, 176, 168
P_PREV   = 192                  ; of each_rope: the last one alive, and where it is now
P_HERE   = 200
P_WANT   = 208                  ; type of the only answer wanted, or 0
macro map_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 184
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

; rax = value -> rdi = its word in the map or 0 (zero flag), rsi = table of words, [P_HASH]. Keeps rax.
find_word:
        push r13
        mov r13, rax
        mov r9, GOLD
        mov rdx, r9
        mov ecx, eax
        and ecx, 3
        cmp ecx, 1
        je .big
        cmp ecx, 2
        je .text
        xor rdx, rax
        imul rdx, r9
        jmp .mixed
.big:   dec rax
        mov rcx, [rax]
        btr rcx, SIGN_BIT
        lea rcx, [rcx*8+8]
        jmp .byte
.text:  mov rcx, [rax-2]
        add rax, 6
.byte:  dec rcx
        js .mixed
        movzx r8d, byte [rax]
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
        mov rcx, [rdi+W_VALUE]
        cmp rax, rcx
        je .end
        mov edx, eax
        xor edx, ecx
        test dl, 3
        jnz .next                       ; 52 and "52" are two different words
        test al, 2
        jnz .texts
        test al, 1
        jz .next
        call rt_compare
        je .end
        jmp .next
.texts: test al, 1
        jnz .next
        sub rax, 2
        sub rcx, 2
        call rt_text_eq
        test eax, eax
        jnz .end
.next:  mov rdi, [rdi+X_NEXT]
        jmp .look
.end:   mov rax, r13
        pop r13
        test rdi, rdi
        ret

word_of:                                ; rax = value -> rdi = its word, new if it was not there
        call find_word
        jnz .end
        push rax
        mov ecx, W_SIZE
        mov r8, [rbp-P_LINE]
        call take
        mov rdi, rax
        pop rax
        mov ecx, eax
        and ecx, 3
        cmp ecx, 1
        jne .put
        mov r8, [rbp-P_LINE]
        call big_clone
.put:   mov [rdi+W_VALUE], rax
        mov rax, [rbp-P_HASH]
        mov [rdi+X_HASH], rax
        jmp table_put
.end:   ret

free_digits:                            ; rax = word, about to go: its digits first. Keeps rax.
        push rax
        mov rax, [rax+W_VALUE]
        mov ecx, eax
        and ecx, 3
        cmp ecx, 1
        jne .end
        dec rax
        call free_text
.end:   pop rax
        ret

; rax = number, r8d = line -> rax = its text. Texts are never given back, so there is one for each number that was asked
; for as a text, in a hidden map that only has words.
number_text:
        push qword [rbx+ATOP]
        push r8
        mov ecx, 21                     ; digits of the largest small one, and its sign
        test al, 1
        jz .room
        mov rcx, [rax-1]
        btr rcx, SIGN_BIT
        lea rcx, [rcx+rcx*4+1]          ; 20 for each one of 64 bits
        shl rcx, 2
.room:  call aside_start
        push rcx
        mov r8, [rsp+8]
        call rt_int
        pop rcx
        call aside_end
        pop r8
        call kept_text
        pop qword [rbx+ATOP]
        ret

; rax = text that is about to disappear, r8d = line -> rax = an equal one that stays, only one for each different text
kept_text:
        call hidden_map
        map_enter
        add rax, 2
        call find_word
        jnz .end
        lea r13, [rax-2]
        mov rcx, [r13]
        add rcx, 8
        push rcx
        mov r8, [rbp-P_LINE]
        call take
        pop rcx
        mov rsi, r13
        mov rdi, rax
        rep movsb
        add rax, 2
        call word_of
.end:   mov rax, [rdi+W_VALUE]
        sub rax, 2
        map_leave

hidden_map:                             ; -> rdx = the map with the texts that stay. Keeps rax, r8.
        mov rdx, [rbx+NUMTEXTS]
        test rdx, rdx
        jnz .end
        push rax
        push r8
        call empty_map
        mov [rbx+NUMTEXTS], rax
        mov rdx, rax
        pop r8
        pop rax
.end:   ret

; rax = value of a word, r8d = line -> rax = its text
value_text:
        test al, 2
        jz number_text
        test al, 1
        jnz .yesno
        sub rax, 2
        ret
.yesno: test al, 4
        lea rcx, [t_yes]
        lea rax, [t_no]
        cmovnz rax, rcx
        ret

show_value:                             ; rax = value of a word
        test al, 2
        jz rt_int
        test al, 1
        jnz .yesno
        sub rax, 2
        jmp rt_text
.yesno: shr eax, 2
        jmp rt_log

word_gone:                              ; rdi = word that lost one use: with every flag off it leaves the map
        mov rax, [rdi+W_LINK]
        or rax, [rdi+W_OUT+S_COUNT]
        or rax, [rdi+W_IN+S_COUNT]
        jnz .end
        mov rax, rdi
        call free_digits
        mov rsi, [rbp-P_MAP]
        add rsi, M_WORDS
        jmp table_take
.end:   ret

; ---------------------------------------------------------------- the row of relations

place:                                  ; rax = place in the row -> rax = address of the relation. Only uses rax.
        lea rax, [rax+rax*2]
        shl rax, 4                      ; R_SIZE
        push rdx
        mov rdx, [rbp-P_MAP]
        add rax, [rdx+D_PTR]
        pop rdx
        sub rax, R_SIZE
        ret

; rax, rcx, rdx = three words -> rcx = address of the head of their chain. Uses r9, r10. The row has room.
head_of:
        mov r9, GOLD
        imul rax, r9
        rol rax, 32
        xor rax, rcx
        imul rax, r9
        rol rax, 32
        xor rax, rdx
        imul rax, r9
        rol rax, 32
        mov r10, [rbp-P_MAP]
        mov rcx, [r10+D_CAP]
        dec rcx
        and rcx, rax
        shl rcx, 3
        add rcx, [r10+M_HEADS]
        ret

find_relation:                          ; rax, rcx, rdx = three words -> rax = address of their relation or 0 (zero flag)
        mov r10, [rbp-P_MAP]
        cmp qword [r10+D_CAP], 0
        je .none
        push r13
        push r14
        push r15
        mov r13, rax
        mov r14, rcx
        mov r15, rdx
        call head_of
        mov rax, [rcx]
.look:  test rax, rax
        jz .end
        call place
        cmp [rax+R_FROM], r13
        jne .next
        cmp [rax+R_KIND], r14
        jne .next
        cmp [rax+R_TO], r15
        je .end
.next:  mov rax, [rax+R_CHAIN]
        jmp .look
.end:   pop r15
        pop r14
        pop r13
        test rax, rax
        ret
.none:  xor eax, eax
        ret

hang:                                   ; r13 = relation, r14 = its place: from its chain and from both of its words
        mov rax, [r13+R_FROM]
        mov rcx, [r13+R_KIND]
        mov rdx, [r13+R_TO]
        call head_of
        mov rax, [rcx]
        mov [r13+R_CHAIN], rax
        mov [rcx], r14
        xor ecx, ecx
.side:  mov [rbp-P_SIDE], rcx
        mov qword [r13+R_ROPE+rcx*8], 0
        mov rdx, rcx
        shl rdx, 4
        mov rdi, [r13+rdx]              ; the word on that side
        imul rdx, rcx, SIDE
        lea rdx, [rdi+W_OUT+rdx]
        mov rax, [rdx+S_LAST]
        mov [rdx+S_LAST], r14
        test rax, rax
        jnz .after
        mov [rdx+S_FIRST], r14
        jmp .hung
.after: call place
        mov [rax+R_ROPE+rcx*8], r14
.hung:  cmp qword [rdx+S_SORTED], 0
        je .next
        call to_group
.next:  mov rcx, [rbp-P_SIDE]
        inc ecx
        cmp ecx, 2
        jb .side
        ret

; Three words pushed, rdx = map: joins them. Twice is the same as once.
rt_map_add:
        map_enter
        call three_words
        call join
        map_leave

; The same, but it takes the place of whatever the first word had with that relation: nobody has two ages at once
rt_map_put:
        map_enter
        mov qword [rbp-P_OTHER], 0
        lea rax, [cut_another]
        mov [rbp-P_DO], rax
        call three_words
        irps n, 0 8 16 {                ; held: one could leave with its last relation
        mov rax, [rbp-P_KEY+n]
        inc qword [rax+W_LINK]
        }
        mov rdi, [rbp-P_KEY]
        mov rax, [rbp-P_KEY+8]
        xor ecx, ecx
        call each_rope
        call join
        irps n, 0 8 16 {
        mov rdi, [rbp-P_KEY+n]
        dec qword [rdi+W_LINK]
        }
        call tidy
        map_leave
cut_another:                            ; r13 = relation: cut, unless it is the one that is wanted
        mov rax, [rbp-P_KEY+16]
        cmp [r13+R_TO], rax
        jne cut_one
        ret

three_words:                            ; the ones pushed -> P_KEY
        mov r14d, 2
.word:  mov rax, r14
        neg rax
        mov rax, [rbp+32+rax*8]         ; the first one is the farthest
        call word_of
        mov [rbp-P_KEY+r14*8], rdi
        dec r14
        jns .word
        ret

join:                                   ; the three words of P_KEY
        mov rax, [rbp-P_KEY]
        mov rcx, [rbp-P_KEY+8]
        mov rdx, [rbp-P_KEY+16]
        call find_relation
        jnz .end
        mov rsi, [rbp-P_MAP]
        mov rcx, [rsi+M_TOP]
        cmp rcx, [rsi+D_CAP]
        jb .room
        add rcx, rcx                    ; born with two places, and doubles when it is full
        jnz .grow
        mov ecx, 2
.grow:  call row_size
.room:  inc qword [rsi+M_TOP]
        inc qword [rsi+D_USED]
        mov r14, [rsi+M_TOP]
        mov rax, r14
        call place
        mov r13, rax
        irps n, 0 8 16 {
        mov rax, [rbp-P_KEY+n]
        mov [r13+n], rax
        }
        inc qword [rax+W_IN+S_COUNT]
        mov rax, [rbp-P_KEY]
        inc qword [rax+W_OUT+S_COUNT]
        mov rax, [rbp-P_KEY+8]
        inc qword [rax+W_LINK]
        call hang
.end:   ret

row_size:                               ; rsi = map, rcx = room for relations: the row and its heads
        push r13
        push r14
        push rcx
        imul rcx, rcx, R_SIZE
        mov rax, [rsi+D_PTR]
        mov r8, [rbp-P_LINE]
        call resize
        mov [rsi+D_PTR], rax
        mov rax, [rsi+M_HEADS]
        test rax, rax
        jz .heads
        call free_text
.heads: mov rcx, [rsp]
        shl rcx, 3
        mov r8, [rbp-P_LINE]
        call take
        mov [rsi+M_HEADS], rax
        pop qword [rsi+D_CAP]
        xor r14d, r14d                  ; the chains, again
.next:  cmp r14, [rsi+M_TOP]
        jae .end
        inc r14
        mov rax, r14
        call place
        mov r13, rax
        mov rax, [r13+R_FROM]
        test rax, rax
        jz .next
        mov rcx, [r13+R_KIND]
        mov rdx, [r13+R_TO]
        call head_of
        mov rax, [rcx]
        mov [r13+R_CHAIN], rax
        mov [rcx], r14
        jmp .next
.end:   pop r14
        pop r13
        ret

; r13 = relation: cuts it. It stays in the row until tidy, and in its ropes until somebody walks them. It leaves its chain
; now: a datum that changes many times would pile them all up in the same one.
cut_one:
        push rsi
        push rdi
        push r14
        mov rax, [r13+R_FROM]
        mov rcx, [r13+R_KIND]
        mov rdx, [r13+R_TO]
        call head_of
        mov r14, rcx
.look:  mov rax, [r14]
        call place
        cmp rax, r13
        je .found
        lea r14, [rax+R_CHAIN]
        jmp .look
.found: mov rax, [r13+R_CHAIN]
        mov [r14], rax
        pop r14
        mov rax, [rbp-P_MAP]
        dec qword [rax+D_USED]
        xor edi, edi
        xchg rdi, [r13+R_FROM]
        dec qword [rdi+W_OUT+S_COUNT]
        call word_gone
        mov rdi, [r13+R_KIND]
        dec qword [rdi+W_LINK]
        call word_gone
        mov rdi, [r13+R_TO]
        dec qword [rdi+W_IN+S_COUNT]
        call word_gone
        pop rdi
        pop rsi
        ret

; When more are cut than alive, the row closes up. What was sorted is forgotten: it comes back if it is needed.
tidy:   mov rsi, [rbp-P_MAP]
        mov rax, [rsi+D_USED]
        add rax, rax
        cmp rax, [rsi+M_TOP]
        jae .end
        call forget_groups
        mov r13, [rsi+M_WORDS+X_CAP]
.row:   dec r13
        js .words
        mov rax, [rsi+M_WORDS+X_ROWS]
        mov rdi, [rax+r13*8]
.word:  test rdi, rdi
        jz .row
        irps side, W_OUT W_IN {
        mov qword [rdi+side+S_FIRST], 0
        mov qword [rdi+side+S_LAST], 0
        mov qword [rdi+side+S_WASTE], 0
        mov qword [rdi+side+S_SORTED], 0
        }
        mov rdi, [rdi+X_NEXT]
        jmp .word
.words: mov rdx, [rsi+D_PTR]            ; the ones alive, side by side
        mov rdi, rdx
        mov r8, rdx
        mov rcx, [rsi+M_TOP]
.move:  dec rcx
        js .moved
        cmp qword [r8+R_FROM], 0
        je .cut
        irps n, 0 8 16 {
        mov rax, [r8+n]
        mov [rdi+n], rax
        }
        add rdi, R_SIZE
.cut:   add r8, R_SIZE
        jmp .move
.moved: mov qword [rsi+M_TOP], 0
        mov rcx, [rsi+D_CAP]
.small: cmp rcx, 2
        jbe .size
        mov rax, [rsi+D_USED]           ; a quarter used: half the room goes back
        shl rax, 2
        cmp rax, rcx
        ja .size
        shr rcx, 1
        jmp .small
.size:  call row_size
.hang:  mov r14, [rsi+M_TOP]
        cmp r14, [rsi+D_USED]
        jae .end
        inc r14
        mov [rsi+M_TOP], r14
        mov rax, r14
        call place
        mov r13, rax
        call hang
        jmp .hang
.end:   ret

; ---------------------------------------------------------------- ropes sorted by kind

; rdi = word, rax = kind, [P_SIDE] -> rdi = its group or 0 (zero flag), rsi = table, the key in P_GROUP and [P_HASH]
find_group:
        mov [rbp-P_GROUP], rdi
        mov [rbp-P_GROUP+8], rax
        mov rcx, [rbp-P_SIDE]
        mov [rbp-P_GROUP+16], rcx
        mov r9, GOLD
        lea rdx, [rdi+rcx]
        imul rdx, r9
        rol rdx, 32
        xor rdx, rax
        imul rdx, r9
        rol rdx, 32
        mov [rbp-P_HASH], rdx
        mov rsi, [rbp-P_MAP]
        add rsi, M_GROUPS
        xor edi, edi
        cmp qword [rsi+X_CAP], 0
        je .end
        mov rax, rdx
        call row_of
        mov rdi, [rcx]
.look:  test rdi, rdi
        jz .end
        irps n, 0 8 16 {
        mov rax, [rbp-P_GROUP+n]
        cmp rax, [rdi+G_WORD+n]
        jne .next
        }
        jmp .end
.next:  mov rdi, [rdi+X_NEXT]
        jmp .look
.end:   test rdi, rdi
        ret

; rdi = word, [P_SIDE], r13 = relation, r14 = its place. Keeps rsi. A word that left may have had the same address: what
; is in that group is all cut, and nobody sees it.
to_group:
        push rsi
        mov rax, [r13+R_KIND]
        call find_group
        jnz .found
        mov ecx, G_SIZE
        mov r8, [rbp-P_LINE]
        call take
        mov rdi, rax
        irps n, 0 8 16 {
        mov rax, [rbp-P_GROUP+n]
        mov [rdi+G_WORD+n], rax
        }
        mov rax, [rbp-P_HASH]
        mov [rdi+X_HASH], rax
        call table_put
        lea rdx, [rdi+G_LIST]
        mov r8, [rbp-P_LINE]
        call rt_list
.found: mov rcx, [rdi+G_LIST]
        mov rax, r14
        mov r8, [rbp-P_LINE]
        call rt_append
        pop rsi
        ret

forget_groups:                          ; rsi = map: all of them. Keeps rsi.
        push rdi
        push r13
        mov r13, [rsi+M_GROUPS+X_CAP]
        test r13, r13
        jz .end
.row:   dec r13
        js .rows
        mov rax, [rsi+M_GROUPS+X_ROWS]
        mov rdi, [rax+r13*8]
.group: test rdi, rdi
        jz .row
        push qword [rdi+X_NEXT]
        mov rax, [rdi+G_LIST]
        call rt_free
        mov rax, rdi
        call free_text
        pop rdi
        jmp .group
.rows:  mov rax, [rsi+M_GROUPS+X_ROWS]
        call free_text
        irps n, X_ROWS X_CAP X_USED {
        mov qword [rsi+M_GROUPS+n], 0
        }
.end:   pop r13
        pop rdi
        ret

; Ropes of the word rdi on the side ecx (0 the ones that leave, 1 the ones that arrive), of the kind rax if it is not 0,
; with the word [P_OTHER] at the other end if it is not 0: calls [P_DO] for each one, with the relation in r13. It may
; cut it. The ones already cut leave the rope on the way, so each one is only passed once.
each_rope:
        push r13
        push r14
        push r15
        push rsi
        push rdi
        mov [rbp-P_SIDE], rcx
        mov [rbp-P_KIND], rax
        imul rdx, rcx, SIDE
        lea rsi, [rdi+W_OUT+rdx]
        test rax, rax
        jz .walk
        cmp qword [rsi+S_SORTED], 0
        jne .sorted
.walk:  mov r14, [rsi+S_FIRST]
        xor r15d, r15d                  ; steps for nothing
        mov [rbp-P_PREV], r15
.next:  test r14, r14
        jz .walked
        mov [rbp-P_HERE], r14
        mov rax, r14
        call place
        mov r13, rax
        mov rcx, [rbp-P_SIDE]
        mov r14, [r13+R_ROPE+rcx*8]
        cmp qword [r13+R_FROM], 0
        je .loose
        mov rax, [rbp-P_HERE]
        mov [rbp-P_PREV], rax
        mov rax, [rbp-P_KIND]
        test rax, rax
        jz .kind
        cmp rax, [r13+R_KIND]
        jne .wasted
.kind:  mov rax, [rbp-P_OTHER]
        test rax, rax
        jz .do
        xor ecx, 1
        shl ecx, 4
        cmp rax, [r13+rcx]
        jne .next
.do:    call qword [rbp-P_DO]
        jmp .next
.loose: mov rax, [rbp-P_PREV]
        lea rdx, [rsi+S_FIRST]
        test rax, rax
        jz .untie
        call place
        lea rdx, [rax+R_ROPE+rcx*8]
.untie: mov [rdx], r14
        test r14, r14
        jnz .wasted
        mov rax, [rbp-P_PREV]
        mov [rsi+S_LAST], rax
.wasted:
        inc r15
        jmp .next
.walked:
        cmp qword [rbp-P_KIND], 0
        je .end
        sub r15, LOOKUP_STEPS           ; sorted, it would have cost this
        jbe .end
        add r15, [rsi+S_WASTE]
        mov [rsi+S_WASTE], r15
        imul rax, [rsi+S_COUNT], SORT_STEPS
        cmp r15, rax
        jb .end
        mov qword [rsi+S_SORTED], 1     ; already paid: sorted from now on
        mov r14, [rsi+S_FIRST]
.sort:  test r14, r14
        jz .end
        mov rax, r14
        call place
        mov r13, rax
        cmp qword [r13+R_FROM], 0
        je .sort_next
        mov rdi, [rsp]
        call to_group
.sort_next:
        mov rcx, [rbp-P_SIDE]
        mov r14, [r13+R_ROPE+rcx*8]
        jmp .sort
.sorted:
        call find_group                 ; rax is still the kind
        jz .end
        mov rsi, [rdi+G_LIST]
        xor r14d, r14d
        xor r15d, r15d                  ; the ones alive move together over the ones cut
.place: cmp r14, [rsi+D_USED]
        jae .placed
        mov rdx, [rsi+D_PTR]
        mov rcx, [rdx+r14*8]
        inc r14
        mov rax, rcx
        call place
        mov r13, rax
        cmp qword [r13+R_FROM], 0
        je .place
        mov [rdx+r15*8], rcx
        inc r15
        call qword [rbp-P_DO]
        jmp .place
.placed:
        mov [rsi+D_USED], r15
.end:   pop rdi
        pop rsi
        pop r15
        pop r14
        pop r13
        ret

; r13, r14 = two words: ropes from the first one to the second one, walking the ones of the word that has fewer
ropes_between:
        mov rdi, r13
        mov [rbp-P_OTHER], r14
        xor ecx, ecx
        mov rax, [r13+W_OUT+S_COUNT]
        cmp rax, [r14+W_IN+S_COUNT]
        jbe .go
        mov rdi, r14
        mov [rbp-P_OTHER], r13
        inc ecx
.go:    xor eax, eax
        call each_rope
        mov qword [rbp-P_OTHER], 0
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
        mov rdx, [r10+W_OUT+S_COUNT]    ; is the first one an object? and the last one?
        or rdx, [r10+W_IN+S_COUNT]
        mov r10, [r11+W_OUT+S_COUNT]
        or r10, [r11+W_IN+S_COUNT]
        mov r11, r10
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

; n words pushed (ecx), rdx = map, r9b = 1 if they had a comma, r8d = line -> rax = a new list with the texts of the
; answers. With a type in the next byte of r9d, there has to be one answer of that type, and rax = its value: big digits
; still belong to the word.
rt_map_ask:
        map_enter
        movzx eax, r9b
        mov [rbp-P_ONLY], rax
        shr r9d, 8
        mov [rbp-P_WANT], r9
        mov qword [rbp-P_OTHER], 0
        lea rax, [answer]
        mov [rbp-P_DO], rax
        call empty_answer
        call known_words
        jz .texts
        call read_question
        test eax, eax
        jz .texts
        cmp eax, READ_BETWEEN
        je .between
        mov [rbp-P_ONLY], rax
        mov r13, r15                    ; where it starts, and how many steps
        mov r14, -8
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
        sub rcx, 2                      ; the last step is not taken: it only asks for one word
.steps: mov [rbp-P_N], rcx
        mov rax, [r13]
        mov rcx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_append
.step:  dec qword [rbp-P_N]
        js .arrived
        add r13, r14
        call one_step
        jmp .step
.arrived:
        cmp qword [rbp-P_ONLY], READ_REACHED
        jne .texts
        mov rsi, [rbp-P_LIST]
        mov qword [rbp-P_LIST], 0
        call empty_answer
        xor r14d, r14d
.try:   cmp r14, [rsi+D_USED]
        jae .tried
        mov rax, [rsi+D_PTR]
        mov rax, [rax+r14*8]
        mov rcx, [r13-8]
        mov rdx, [r13-16]
        inc r14
        call find_relation
        jz .try
        mov rax, [r13-16]
        mov rcx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_append
.tried: mov rax, rsi
        call rt_free
        jmp .texts
.between:                               ; from both sides, each relation once
        mov rax, [rbp-P_MAP]
        inc qword [rax+M_STAMP]
        mov qword [rbp-P_ANSWER], R_KIND
        mov r13, [r15]
        mov r14, [r15-8]
        call ropes_between
        xchg r13, r14
        call ropes_between
.texts: mov rcx, [rbp-P_LIST]
        mov rsi, [rcx+D_PTR]
        mov r13, [rcx+D_USED]
        cmp qword [rbp-P_WANT], 0
        jne .only
.text:  dec r13                         ; from words to their texts
        js .end
        mov rax, [rsi+r13*8]
        mov rax, [rax+W_VALUE]
        mov r8, [rbp-P_LINE]
        call value_text
        mov [rsi+r13*8], rax
        jmp .text
.only:  mov r8, [rbp-P_LINE]
        cmp r13, 1
        jb .none
        ja .many
        mov r13, [rsi]
        mov r13, [r13+W_VALUE]
        mov rax, rcx
        call rt_free
        mov r8, [rbp-P_LINE]
        mov rax, r13
        test al, 2
        jz .number
        test al, 1
        jnz .yesno
        sub rax, 2
        cmp qword [rbp-P_WANT], 2       ; the types of the compiler: INT, TX, LOG
        jmp .typed
.number:
        cmp qword [rbp-P_WANT], 1
        jmp .typed
.yesno: shr eax, 2
        cmp qword [rbp-P_WANT], 3
.typed: jne .other
        map_leave
.none:  fail m_none
.many:  fail m_many
.other: fail m_other
.end:   mov rax, [rbp-P_LIST]
        map_leave

empty_answer:                           ; P_LIST = a new empty list. The one that was there is not given back.
        mov qword [rbp-P_LIST], 0
        lea rdx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        jmp rt_list

one_step:                               ; [r13] = relation, r14 = -8 onwards or 8 backwards: P_LIST moves one step
        push r15
        mov rax, [rbp-P_MAP]
        inc qword [rax+M_STAMP]
        mov rax, [rbp-P_LIST]
        mov [rbp-P_NEW], rax
        call empty_answer
        mov qword [rbp-P_ANSWER], R_TO
        test r14, r14
        js .on
        mov qword [rbp-P_ANSWER], R_FROM
.on:    xor r15d, r15d
.next:  mov rcx, [rbp-P_NEW]
        cmp r15, [rcx+D_USED]
        jae .end
        mov rcx, [rcx+D_PTR]
        mov rdi, [rcx+r15*8]
        mov rax, [r13]
        xor ecx, ecx
        test r14, r14
        setns cl
        call each_rope
        inc r15
        jmp .next
.end:   mov rax, [rbp-P_NEW]
        call rt_free
        pop r15
        ret

answer:                                 ; r13 = relation: its word [P_ANSWER] goes to P_LIST, once in each step
        mov rax, [rbp-P_ANSWER]
        mov rax, [r13+rax]
        mov rcx, [rbp-P_MAP]
        mov rcx, [rcx+M_STAMP]
        cmp [rax+W_STAMP], rcx
        je .seen
        mov [rax+W_STAMP], rcx
        mov rcx, [rbp-P_LIST]
        mov r8, [rbp-P_LINE]
        call rt_append
.seen:  ret

; n words pushed (ecx from 1 to 3), rdx = map, r9d as above: three cut that relation; two, the ones that would answer;
; one, all the ones where it is an object or, if it is only a relation, all of its kind. What is not there does not
; matter.
rt_map_drop:
        map_enter
        mov r9d, r9d
        mov [rbp-P_ONLY], r9
        mov qword [rbp-P_OTHER], 0
        lea rax, [cut_one]
        mov [rbp-P_DO], rax
        call known_words
        jz .end
        xor eax, eax
        cmp qword [rbp-P_N], 2
        jne .hold
        call read_question
.hold:  mov [rbp-P_ONLY], rax
        mov r14, [rbp-P_N]              ; held while they are used: one could leave with its last relation
        mov r13, r15
.held:  mov rax, [r13]
        inc qword [rax+W_LINK]
        sub r13, 8
        dec r14
        jnz .held
        mov r13, [r15]
        cmp qword [rbp-P_N], 2
        je .two
        ja .three
        mov rax, [r13+W_OUT+S_COUNT]
        or rax, [r13+W_IN+S_COUNT]
        jz .kind
        xor eax, eax
        xor ecx, ecx
        mov rdi, r13
        call each_rope
        xor eax, eax
        mov ecx, 1
        mov rdi, r13
        call each_rope
        jmp .cut
.kind:  mov r14, r13                    ; nobody holds the ropes of a kind: the row is looked at once
        xor esi, esi
.look:  mov rax, [rbp-P_MAP]
        cmp rsi, [rax+M_TOP]
        jae .cut
        inc rsi
        mov rax, rsi
        call place
        cmp qword [rax+R_FROM], 0
        je .look
        cmp [rax+R_KIND], r14
        jne .look
        mov r13, rax
        call cut_one
        jmp .look
.three: mov rax, r13
        mov rcx, [r15-8]
        mov rdx, [r15-16]
        call find_relation
        jz .cut
        mov r13, rax
        call cut_one
        jmp .cut
.two:   mov r14, [r15-8]
        mov rax, [rbp-P_ONLY]
        test eax, eax
        jz .cut
        cmp eax, READ_BETWEEN
        je .between
        mov rdi, r13                    ; the object and the kind, in either order
        mov rdx, r14
        xor ecx, ecx
        cmp eax, READ_ON
        je .side
        xchg rdi, rdx
        inc ecx
.side:  mov rax, rdx
        call each_rope
        jmp .cut
.between:
        call ropes_between
        xchg r13, r14
        call ropes_between
.cut:   mov rdi, [r15]
        dec qword [rdi+W_LINK]
        call word_gone
        sub r15, 8
        dec qword [rbp-P_N]
        jnz .cut
        call tidy
.end:   map_leave

; ---------------------------------------------------------------- the whole map

; r14 = place -> r13 = the next relation alive and r14 = its place; zero flag set if there are no more
next_alive:
        mov rax, [rbp-P_MAP]
        cmp r14, [rax+M_TOP]
        jae .none
        inc r14
        mov rax, r14
        call place
        mov r13, rax
        cmp qword [rax+R_FROM], 0
        je next_alive
        ret
.none:  xor eax, eax
        ret

; rax = map, r8d = line -> rax = another one, equal and independent
map_copy:
        mov rdx, rax
        map_enter
        mov r8, [rbp-P_LINE]
        call empty_map
        mov r15, rax
        xor r14d, r14d
.next:  call next_alive
        jz .end
        irps n, 0 8 16 {
        mov rax, [r13+n]
        push qword [rax+W_VALUE]
        }
        mov rdx, r15
        mov r8, [rbp-P_LINE]
        call rt_map_add
        add rsp, 24
        jmp .next
.end:   mov rax, r15
        map_leave

; rax = map: each relation in its line
map_show:
        mov rdx, rax
        map_enter
        xor r14d, r14d
        call next_alive
        jz .end
.next:  irps n, 0 8 16 {
        mov rax, [r13+n]
        mov rax, [rax+W_VALUE]
        call show_value
        if n < 16
        call rt_space
        end if
        }
        call next_alive
        jz .end
        lea rdx, [m_newline]
        mov ecx, 1
        call rt_write
        jmp .next
.end:   map_leave

; rax = map: gives back everything but its header and its row. Keeps rax.
map_clear:
        push rsi
        push rdi
        push rax
        mov rsi, rax
        call forget_groups
        mov rax, [rsi+M_HEADS]
        test rax, rax
        jz .words
        call free_text
.words: mov rdi, [rsi+M_WORDS+X_CAP]
        test rdi, rdi
        jz .end
.row:   dec rdi
        js .rows
        mov rax, [rsi+M_WORDS+X_ROWS]
        mov rax, [rax+rdi*8]
.word:  test rax, rax
        jz .row
        push qword [rax+X_NEXT]
        call free_digits
        call free_text
        pop rax
        jmp .word
.rows:  mov rax, [rsi+M_WORDS+X_ROWS]
        call free_text
.end:   pop rax
        pop rdi
        pop rsi
        ret
