; Shortcuts of loops, ideas of Nicolas Astorga. They are written in the source before compiling, like the loops in
; one line (nidos.inc), and the loop as it was written is always there for when they do not hold.
;
; The half: 3 x 5 is 5 x 3, so a table is its own mirror. When both numbers of G i, j go over the same ones, and all
; that is done inside is to add to totals something that does not change if i and j trade places, it goes over the
; half where j is less than i, doubles it, and adds the diagonal, that has no mirror. Integers have no limit, so the
; order of the additions does not change a total.
;
; The last turn: when each turn only writes again the same variables, without reading anything a turn leaves to the
; next one but the counter, only the last one counts. The counter goes there directly and the loop makes that turn.
;
; The total: 1 + 2 + ... + 100 is 50 pairs of 101, the first with the last, the second with the one before the last... If
; what each turn adds moves evenly with the counter, all the pairs are worth the same. So the loop makes its first turn
; and its last one, and what they add, times the turns, is twice the total.
;
; Does an expression change if i and j trade places? Each different operation on each different values gets its own
; number, for the expression as it is and for the traded one, and both have to be the same: it is a proof, not a guess
; (idea of Yui). The order of what is added or multiplied does not count, and the signs go outside, so that the square
; of i - j is the one of j - i. If it cannot be proved, the table is gone over whole.

HALF_MIN = 32                   ; numbers in a row from which the half is worth it: measured with three kinds of table
TOTAL_MIN = 48                  ; turns from which the total is worth it: measured with three kinds of sum
MAX_NAMES = 16                  ; criterion: with more variables it is compiled as written
SYM_CAP = 2048                  ; criterion: operations in one table; with more it is compiled as written
SYM_NUMBER = 256
SYM_NAME_CHAR = 257

; ---------------------------------------------------------------- names written in a loop

names_add:                              ; the current word; r8d = its place in the list, or carry set if it is full
        call names_find
        jnc .end
        mov r8d, [name_count]
        cmp r8d, MAX_NAMES
        jae .full
        inc [name_count]
        lea r9, [name_list]
        mov ecx, r8d
        shl ecx, 4
        mov rax, [tok_ptr]
        mov [r9+rcx], rax
        mov eax, [tok_len]
        mov [r9+rcx+8], eax
        clc
.end:   ret
.full:  stc
        ret
names_find:                             ; r8d = place of the current word in the list, or carry set
        xor r8d, r8d
.next:  cmp r8d, [name_count]
        jae .none
        mov edx, r8d
        shl edx, 4
        lea r9, [name_list]
        mov ecx, [r9+rdx+8]
        mov r9, [r9+rdx]
        call is_word
        je .found
        inc r8d
        jmp .next
.found: clc
        ret
.none:  stc
        ret
is_word:                                ; r9, ecx = a name: zero flag set if it is the current word
        cmp ecx, [tok_len]
        jne .end
        push rsi
        push rdi
        push rcx
        mov rsi, r9
        mov rdi, [tok_ptr]
        repe cmpsb
        pop rcx
        pop rdi
        pop rsi
.end:   ret

; ---------------------------------------------------------------- the last turn

; At a G: is it one of those loops? Carry set if not. Stays at the G. Keeps rbx, rdi and r12 to r15.
last_turn:
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .look
        setc al
        push rax
        lea rdx, [rsp+8]
        call load_place
        pop rax
        add rsp, 64
        shr al, 1
        ret

.look:  call turn_header
        jc .no
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .written
        jc .drop
        mov rdx, rsp
        call load_place
        mov [names_done], 0
        call .read
.drop:  lea rsp, [rsp+64]               ; keeps the carry flag
        ret

.written:                               ; first time: what it writes, and that it only writes
        cmp [tok], K_TAA
        je .all
        cmp [tok], K_Z
        jne .no
        call next_token
        cmp [tok], K_NAME
        jne .no
        call is_counter
        je .step
        call names_add
        jc .no
.skip:  call next_token
        mov eax, [tok]
        cmp eax, K_A
        je .sentence
        cmp eax, K_NAME                 ; words of an expression that always has a value
        je .skip
        cmp eax, K_NUM
        je .skip
        cmp eax, K_STR
        je .skip
        cmp eax, K_YESNO
        je .skip
        cmp eax, K_OPEN
        je .skip
        cmp eax, K_CLOSE
        je .skip
        cmp eax, K_CMP
        je .skip
        cmp eax, K_C
        je .skip
        cmp eax, K_P
        je .skip
        cmp eax, K_NQ
        jb .no
        cmp eax, K_BO
        jbe .skip
        cmp eax, K_OJ
        ja .no
        call next_token                 ; divided by a number that is not 0
        cmp [tok], K_NUM
        jne .no
        cmp [tok_val], 0
        jne .skip
        cmp [tok_big], 0
        jne .skip
        jmp .no
.step:  call turn_moves
        jc .no
        jmp .written
.sentence:
        call next_token
        jmp .written
.all:   jmp ends_loop
.fine:  clc
        ret
.no:    stc
        ret

.read:                                  ; second time: what it reads was not left there by the turn before
        cmp [tok], K_TAA
        je .fine
        call next_token                 ; the name after Z
        call names_find                 ; its place, or none for the counter
        mov eax, 0
        jc .counter
        lea eax, [r8+1]
.counter:
        push rax
.value: call next_token
        cmp [tok], K_A
        je .read_one
        cmp [tok], K_NAME
        jne .value
        call is_counter
        je .value
        call names_find
        jc .value                       ; the loop does not write it
        cmp r8d, [names_done]
        jb .value                       ; written before in this turn
        pop rax
        jmp .no
.read_one:                              ; they are listed in the order they are first written
        pop rax
        cmp eax, [names_done]
        jbe .follow
        mov [names_done], eax
.follow:
        call next_token
        jmp .read

; Something is written, the counter moves, and its end does not. Carry set if not.
ends_loop:
        cmp [turn_step], 0
        je .no
        cmp [name_count], 0
        je .no
        cmp [turn_way], 0               ; its end cannot change
        je .fine
        mov rax, [turn_bound]
        xchg rax, [tok_ptr]
        push rax
        mov eax, [turn_blen]
        xchg eax, [tok_len]
        push rax
        call names_find
        pop rax
        mov [tok_len], eax
        pop [tok_ptr]
        cmc
        ret
.fine:  clc
        ret
.no:    stc
        ret

; G counter, or G counter <comparison> end, with a number or another variable: leaves what it is in [turn_...], at the
; first word inside. Carry set if it is anything else.
turn_header:
        mov [name_count], 0
        mov [turn_way], 0
        mov [turn_step], 0
        call next_token
        cmp [tok], K_NAME
        jne .no
        mov rax, [tok_ptr]
        mov [turn_name], rax
        mov eax, [tok_len]
        mov [turn_len], eax
        call next_token
        cmp [tok], K_CMP
        jne .fine
        mov rax, [tok_val]
        cmp eax, 0Ch
        jb .no
        mov [turn_way], eax
        call next_token
        mov rax, [tok_ptr]
        mov [turn_bound], rax
        call negative_number
        jc .no
        cmp [tok], K_NUM
        je .bound
        cmp [tok], K_NAME
        jne .no
        call is_counter
        je .no
.bound: mov rax, [tok_ptr]
        sub rax, [turn_bound]
        add eax, [tok_len]
        mov [turn_blen], eax
        call next_token
.fine:  clc
        ret
.no:    stc
        ret

; An end like JB 3: goes to its number. Carry set if there is no number on the same line.
negative_number:
        cmp [tok], K_JB
        jne .fine
        mov eax, [tok_line]
        push rax
        call next_token
        pop rax
        cmp eax, [tok_line]
        jne .no
        cmp [tok], K_NUM
        je .fine
        cmp [tok], K_DECIMAL
        jne .no
.fine:  clc
        ret
.no:    stc
        ret

is_counter:
        mov r9, [turn_name]
        mov ecx, [turn_len]
        jmp is_word

; At the counter after a Z: carry clear if the sentence is its step, one way, written once. Goes past it.
turn_moves:
        cmp [turn_step], 0
        jne .no
        call next_token
        cmp [tok], K_NAME
        jne .no
        call is_counter
        jne .no
        call next_token
        mov eax, K_BJ
        mov ecx, K_JB
        test [turn_way], 1              ; H< and H<= are even; without comparison it goes down
        cmovnz eax, ecx
        cmp [turn_way], 0
        cmove eax, ecx
        cmp [tok], eax
        jne .no
        call next_token
        cmp [tok], K_NUM
        jne .no
        cmp [tok_big], 0
        jne .no
        cmp [tok_val], 1
        jl .no
        mov rax, [tok_ptr]
        mov [turn_step], rax
        mov eax, [tok_len]
        mov [turn_slen], eax
        call next_token
        cmp [tok], K_A
        jne .no
        call next_token
        clc
        ret
.no:    stc
        ret

; ---------------------------------------------------------------- the total

; At a G: does it only add to totals something that moves evenly with the counter? Carry set if not. Stays at the G.
even_total:
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .look
        setc al
        push rax
        lea rdx, [rsp+8]
        call load_place
        pop rax
        add rsp, 64
        shr al, 1
        ret

.look:  call turn_header
        jc .no
        mov rax, [tok_ptr]
        mov [half_body], rax
        mov eax, [tok_line]
        mov [half_line], eax
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .written
        jc .drop
        mov rdx, rsp
        call load_place
        mov [sym_bad], 0
        call .even
.drop:  lea rsp, [rsp+64]               ; keeps the carry flag
        ret

.written:                               ; first time: the totals, and one step of the counter
        cmp [tok], K_TAA
        je .all
        cmp [tok], K_Z
        jne .no
        call next_token
        cmp [tok], K_NAME
        jne .no
        call is_counter
        je .step
        call names_add
        jc .no
.skip:  call next_token
        mov eax, [tok]
        cmp eax, K_TAA
        je .no
        cmp eax, K_EOF
        je .no
        cmp eax, K_A
        jne .skip
        call next_token
        jmp .written
.step:  call turn_moves
        jc .no
        jmp .written
.all:   mov rax, [tok_ptr]
        sub rax, [half_body]
        mov [half_blen], eax
        jmp ends_loop

.even:                                  ; second time: what is added has the counter once at most
        cmp [tok], K_TAA
        je .fine
        call next_token
        call names_find
        jc .past
        push r8
        call next_token
        call names_find
        pop rax
        jc .no
        cmp eax, r8d
        jne .no
        cmp [tok], K_NAME
        jne .no
        call next_token
        cmp [tok], K_BJ
        je .adds
        cmp [tok], K_JB
        jne .no
.adds:  xor eax, eax
        call power_sum.more
        cmp eax, 1
        ja .no
        cmp [sym_bad], 0
        jne .no
        cmp [tok], K_A
        jne .no
        call next_token
        jmp .even
.past:  call next_token
        cmp [tok], K_A
        jne .past
        call next_token
        jmp .even
.fine:  clc
        ret
.no:    stc
        ret

; eax = the most times the counter is multiplied by itself in an expression; 2 = twice or more
power_sum:
        call power_term
.more:  cmp [tok], K_BJ
        je .add
        cmp [tok], K_JB
        jne .end
.add:   push rax
        call next_token
        call power_term
        pop rcx
        cmp eax, ecx
        cmovb eax, ecx
        jmp .more
.end:   ret
power_term:
        call power_sign
.more:  cmp [tok], K_BO
        je .times
        cmp [tok], K_JO
        je .divided
        cmp [tok], K_OJ
        je .divided
        ret
.times: push rax
        call next_token
        call power_sign
        pop rcx
        add eax, ecx
        mov ecx, 2
        cmp eax, ecx
        cmova eax, ecx
        jmp .more
.divided:                               ; what is divided cannot have the counter
        test eax, eax
        jnz power_no
        call next_token
        cmp [tok], K_NUM
        jne power_no
        cmp [tok_big], 0
        jne .whole
        cmp [tok_val], 0
        je power_no
.whole: call next_token
        xor eax, eax
        jmp .more
power_sign:
        cmp rsp, [stack_limit]
        jb power_no
        cmp [tok], K_JB
        jne .value
        call next_token
        jmp power_sign
.value: cmp [tok], K_NAME
        je .name
        cmp [tok], K_NUM
        je .one
        cmp [tok], K_DECIMAL
        je .one
        cmp [tok], K_OPEN
        jne power_no
        call next_token
        call power_sum
        cmp [tok], K_CLOSE
        jne power_no
        push rax
        call next_token
        pop rax
        ret
.name:  call is_counter
        je .counter
        call names_find                 ; a total cannot be read
        jnc power_no
.one:   call next_token
        xor eax, eax
        ret
.counter:
        call next_token
        mov eax, 1
        ret
power_no:
        mov [sym_bad], 1
        mov eax, 2
        ret

; ---------------------------------------------------------------- the half

; At the first word inside G i, j: r10 = the inner one, r11 = the outer one. Carry set if the half does not hold.
; Stays at the same word.
half_table:
        mov [half_inner], r10
        mov [half_outer], r11
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .look
        setc al
        push rax
        lea rdx, [rsp+8]
        call load_place
        pop rax
        add rsp, 64
        shr al, 1
        ret

.look:  mov r10, [half_inner]
        mov r11, [half_outer]
        mov rax, [r10+N_KEY]
        or rax, [r11+N_KEY]
        jnz .no
        cmp dword [r10+N_FIXED], 1      ; an end that is an operation may depend on the other number
        je .no
        cmp dword [r11+N_FIXED], 1
        je .no
        cmp dword [r10+N_FIXED], 2
        jne .ends
        mov ecx, [r10+N_BLEN]           ; j does not end at i
        cmp ecx, [r11+N_LEN]
        jne .ends
        push rsi
        push rdi
        mov rsi, [r10+N_BOUND]
        mov rdi, [r11+N_NAME]
        repe cmpsb
        pop rdi
        pop rsi
        je .no
.ends:  mov rax, [tok_ptr]
        mov [half_body], rax
        mov eax, [tok_line]
        mov [half_line], eax
        mov [name_count], 0
        sub rsp, 64
        mov rdx, rsp
        call save_place
        call .totals
        jc .drop
        mov rdx, rsp
        call load_place
        mov [sym_bad], 0
        mov [sym_count], 0
        call sym_block
        cmp [tok], K_TAA
        jne .bad
        cmp [sym_bad], 0
        jne .bad
        clc
        jmp .drop
.bad:   stc
.drop:  lea rsp, [rsp+64]
        ret
.no:    stc
        ret

.totals:                                ; the variables it writes, up to its TAA
        xor ecx, ecx
        push rcx
.word:  mov eax, [tok]
        cmp eax, K_S
        je .opens
        cmp eax, K_TAA
        je .closes
        cmp eax, K_Z
        je .name
        cmp eax, K_EOF
        je .stop
        cmp eax, K_M
        je .stop
.next:  call next_token
        jmp .word
.opens: inc dword [rsp]
        jmp .next
.closes:
        dec dword [rsp]
        jns .next
        pop rcx
        cmp [name_count], 0
        je .no
        mov rax, [tok_ptr]
        sub rax, [half_body]
        mov [half_blen], eax
        clc
        ret
.name:  call next_token
        cmp [tok], K_NAME
        jne .stop
        call names_add
        jnc .next
.stop:  pop rcx
        jmp .no

; Sentences that add to totals, alone or inside S. Stops at the first word that is anything else.
sym_block:
        cmp rsp, [stack_limit]
        jb sym_no
.next:  mov eax, [tok]
        cmp eax, K_Z
        je .total
        cmp eax, K_S
        jne .end
        call next_token
        call sym_value
        call sym_same
        cmp [tok], K_T
        jne sym_no
        call next_token
        call sym_block
        cmp [tok], K_Y
        jne .close
        call next_token
        call sym_block
.close: cmp [tok], K_TAA
        jne sym_no
        call next_token
        cmp [sym_bad], 0
        je .next
.end:   ret
.total: call next_token                 ; Z t t BJ ... A
        call names_find
        jc sym_no
        push r8
        call next_token
        call names_find
        pop rax
        jc sym_no
        cmp eax, r8d
        jne sym_no
        cmp [tok], K_NAME
        jne sym_no
        call next_token
        cmp [tok], K_BJ
        je .adds
        cmp [tok], K_JB
        jne sym_no
.adds:  call sym_added
        call sym_same
        cmp [tok], K_A
        jne sym_no
        call next_token
        cmp [sym_bad], 0
        je .next
        ret

sym_next:                               ; the next word, keeping both numbers
        push rdx
        call next_token
        pop rdx
        ret

sym_no: mov [sym_bad], 1
        xor eax, eax
        xor edx, edx
        ret
sym_same:
        cmp rax, rdx
        jne sym_no
        ret

; A value, from its first word: rax as it is, rdx with i and j traded
sym_value:
        cmp rsp, [stack_limit]
        jb sym_no
        call .and
.more:  cmp [tok], K_NQ
        jne .end
        push rax
        push rdx
        call next_token
        call .and
        mov ecx, K_NQ
        call sym_either
        jmp .more
.end:   ret
.and:   call .not
.and_more:
        cmp [tok], K_C
        jne .end
        push rax
        push rdx
        call next_token
        call .not
        mov ecx, K_C
        call sym_either
        jmp .and_more
.not:   cmp [tok], K_P
        jne .comparison
        call next_token
        cmp rsp, [stack_limit]
        jb sym_no
        call .not
        push rax
        push rdx
        xor eax, eax
        xor edx, edx
        mov ecx, K_P
        call sym_ordered
        ret
.comparison:
        call sym_sum
        mov ecx, CC_NE
        cmp [tok], K_P
        je .compared
        cmp [tok], K_CMP
        jne .end
        mov rcx, [tok_val]
.compared:
        push rcx
        push rax
        push rdx
        call next_token
        call sym_sum
        mov rcx, [rsp+16]
        cmp ecx, 0Ch
        jb .equal
        test ecx, ecx
        cmp ecx, 0Dh                    ; a H>= b is b H<= a, and a H> b is b H< a
        je .turn
        cmp ecx, 0Fh
        je .turn
        call sym_ordered
        pop rcx
        ret
.turn:  xor ecx, 3                      ; 0Dh H>= -> 0Eh H<=, 0Fh H> -> 0Ch H<
        xchg rax, [rsp+8]
        xchg rdx, [rsp]
        call sym_ordered
        pop rcx
        ret
.equal: call sym_either
        pop rcx
        ret

; Sums and products put their values on the stack, as they are and traded, r12d = how many. A number of a value is
; twice its place in sym_nodes, plus 1 if it is negated.
sym_added:                              ; only what comes after BJ and JB
        push r12
        xor r12d, r12d
        jmp sym_sum.next
sym_sum:
        push r12
        xor r12d, r12d
        call sym_term
.put:   cmp r12d, SYM_CAP
        jae .many
        push rax
        push rdx
        inc r12d
.next:  mov ecx, [tok]
        cmp ecx, K_BJ
        je .add
        cmp ecx, K_JB
        je .add
        mov ecx, K_BJ
        call sym_fold
        shl r12, 4
        add rsp, r12
        pop r12
        ret
.add:   push rcx
        call next_token
        call sym_term
        pop rcx
        cmp ecx, K_JB
        jne .put
        xor eax, 1
        xor edx, 1
        jmp .put
.many:  mov [sym_bad], 1
        jmp .next

sym_term:
        push r12
        xor r12d, r12d
.value: call sym_sign
.put:   cmp r12d, SYM_CAP
        jae .many
        push rax
        push rdx
        inc r12d
.next:  mov ecx, [tok]
        cmp ecx, K_BO
        je .times
        mov ecx, K_BO
        call sym_fold
        shl r12, 4
        add rsp, r12
        xor r12d, r12d
        mov ecx, [tok]
        cmp ecx, K_JO
        je .divided
        cmp ecx, K_OJ
        je .divided
        pop r12
        ret
.times: call next_token
        jmp .value
.many:  mov [sym_bad], 1
        jmp .next
.divided:                               ; the product up to here, divided by a number that is not 0
        push rcx
        push rax
        push rdx
        call next_token
        cmp [tok], K_NUM
        jne .bad
        cmp [tok_val], 0
        je .bad
        call sym_sign
        mov rcx, [rsp+16]
        call sym_ordered
        pop rcx
        jmp .put
.bad:   add rsp, 24
        call sym_no
        jmp .put

; The r12d values on the stack before the return address, added (ecx = K_BJ) or multiplied (K_BO): rax, rdx
sym_fold:
        lea r8, [rsp+8]
        call .column
        push rax
        lea r8, [rsp+24]
        call .column
        pop rdx
        ret
.column:                                ; one every 16 bytes from r8
        push rcx
        push rdx
        push rsi
        push rdi
        push rbx
        mov edi, ecx
        mov esi, r12d
        shl rsi, 4
        add rsi, r8                     ; its end
        xor ebx, ebx                    ; 1 = the result is negated
        cmp edi, K_BO
        jne .sort
        mov r9, r8
.sign:  mov rax, [r9]
        mov edx, eax
        and edx, 1
        xor ebx, edx
        and rax, -2
        mov [r9], rax
        add r9, 16
        cmp r9, rsi
        jb .sign
.sort:  mov r9, r8
.one:   add r9, 16
        cmp r9, rsi
        jae .sorted
        mov rax, [r9]
        mov rdx, rax
        call .place
        mov r11, rdx
        mov r10, r9
.back:  cmp r10, r8
        je .here
        mov rdx, [r10-16]
        call .place
        cmp rdx, r11
        jbe .here
        mov rdx, [r10-16]
        mov [r10], rdx
        sub r10, 16
        jmp .back
.here:  mov [r10], rax
        jmp .one
.place:                                 ; rdx = value -> where it goes. In a product, matrices keep their order.
        cmp edi, K_BO
        jne .number
        cmp [any_structs], 0
        je .number
        cmp rdx, 6
        jb .number
        push rdx
        shr rdx, 1
        lea rcx, [rdx+rdx*2-9]          ; three words each
        lea rdx, [sym_nodes]
        cmp dword [rdx+rcx*8+20], 0
        pop rdx
        je .number
        or rdx, -1
.number:
        ret
.sorted:
        cmp edi, K_BJ
        jne .join
        test byte [r8], 1               ; the first one goes without sign
        jz .join
        mov ebx, 1
        mov r9, r8
.turn:  xor qword [r9], 1
        add r9, 16
        cmp r9, rsi
        jb .turn
.join:  mov rax, [r8]
.next:  add r8, 16
        cmp r8, rsi
        jae .end
        mov r10, [r8]
        mov r11d, edi
        call sym_intern
        jmp .next
.end:   xor rax, rbx
        pop rbx
        pop rdi
        pop rsi
        pop rdx
        pop rcx
        ret

sym_sign:
        cmp [tok], K_JB
        jne .value
        call next_token
        cmp rsp, [stack_limit]
        jb sym_no
        call sym_sign
        xor eax, 1
        xor edx, 1
        ret
.value: cmp [tok], K_NAME
        je .name
        cmp [tok], K_NUM
        je .number
        cmp [tok], K_OPEN
        jne sym_no
        call next_token
        call sym_value
        cmp [tok], K_CLOSE
        jne sym_no
        jmp sym_next
.number:
        cmp [tok_big], 0
        jne sym_no
        mov rax, [tok_val]
        xor r10d, r10d
        mov r11d, SYM_NUMBER
        call sym_intern
        mov rdx, rax
        jmp sym_next
.name:  call names_find                 ; a total cannot be read
        jnc sym_no
        mov r8, [half_outer]
        mov r9, [r8+N_NAME]
        mov ecx, [r8+N_LEN]
        call is_word
        je .outer
        mov r8, [half_inner]
        mov r9, [r8+N_NAME]
        mov ecx, [r8+N_LEN]
        call is_word
        je .inner
        xor eax, eax
        mov r8, [tok_ptr]
        mov ecx, [tok_len]
.letter:
        movzx r10d, byte [r8]
        mov r11d, SYM_NAME_CHAR
        push rcx
        call sym_intern
        pop rcx
        inc r8
        dec ecx
        jnz .letter
        mov rdx, rax
        jmp sym_next
.outer: mov eax, 2
        mov edx, 4
        jmp sym_next
.inner: mov eax, 4
        mov edx, 2
        jmp sym_next

; rax = number of the operation r11d on the values rax and r10. 2 and 4 are the counters, and 0 is no value. Keeps rdx,
; r8, r10 and r11.
sym_intern:
        xor ecx, ecx
        lea r9, [sym_nodes]
.find:  cmp ecx, [sym_count]
        jae .new
        cmp rax, [r9]
        jne .next
        cmp r10, [r9+8]
        jne .next
        cmp r11d, [r9+16]
        je .found
.next:  inc ecx
        add r9, 24
        jmp .find
.new:   cmp ecx, SYM_CAP
        jae .full
        mov [r9], rax
        mov [r9+8], r10
        mov [r9+16], r11d
        push rdx
        push rcx
        mov edx, 1                      ; may it be a matrix? a name, or an operation with one
        cmp r11d, SYM_NAME_CHAR
        je .noted
        xor edx, edx
        cmp r11d, SYM_NUMBER
        je .noted
        mov rcx, rax
        call .may
        mov rcx, r10
        call .may
.noted: mov [r9+20], edx
        pop rcx
        pop rdx
        inc [sym_count]
.found: lea eax, [rcx*2+6]
        ret
.may:   cmp rcx, 6
        jb .no
        push r8
        shr rcx, 1
        lea rcx, [rcx+rcx*2-9]
        lea r8, [sym_nodes]
        or edx, [r8+rcx*8+20]
        pop r8
.no:    ret
.full:  mov [sym_bad], 1
        xor eax, eax
        ret

; The value on the stack (both of its numbers) and the one in rax, rdx, joined by operation ecx, where the order counts
; or not. Takes the first one from the stack.
sym_ordered:
        pop r11
        pop r8
        pop r10
        push r11
        mov r11d, ecx
        push rdx
        push rax
        mov rax, r10
        pop r10
        call .join
        push rax
        mov rax, r8
        mov r10, [rsp+8]
        call .join
        mov rdx, rax
        pop rax
        add rsp, 8
        ret
.join:  jmp sym_intern
sym_either:
        pop r11
        pop r8
        pop r10
        push r11
        mov r11d, ecx
        push rdx
        push rax
        mov rax, r10
        pop r10
        call .join
        push rax
        mov rax, r8
        mov r10, [rsp+8]
        call .join
        mov rdx, rax
        pop rax
        add rsp, 8
        ret
.join:  cmp rax, r10
        jbe .sorted
        xchg rax, r10
.sorted: jmp sym_intern

; ---------------------------------------------------------------- writing them

; They count turns and look for the last one, which only works in the integers: with a decimal, a loop may start at 0.5
; and end at 2.75. The word 5 asks about the name that follows, and costs nothing when the program runs.
put_whole:
        put 5
        ret
put_whole_ends:                         ; the counter and its end
        call put_whole
        call put_counter
        cmp [turn_way], 0
        je .end
        call put_whole
        jmp put_end
.end:   ret

put_counter:
        mov rdx, [turn_name]
        mov ecx, [turn_len]
        call put_text
        put ' '
        ret
put_end:
        mov rdx, [turn_bound]
        mov ecx, [turn_blen]
        call put_text
        put ' '
        ret
put_by: mov rdx, [turn_step]
        mov ecx, [turn_slen]
        call put_text
        put ' '
        ret

; Before the G: the counter goes to its last turn
;       S i H<= n T Z i i BJ (n JB i) JO c BO c A TAA           G i goes to c if it gets to 0
put_last_turn:
        put 'S '
        call put_whole_ends
        call put_counter
        mov eax, [turn_way]
        test eax, eax
        jz .bare
        lea rdx, [ways+rax*4-0Ch*4]
        mov ecx, 4
        call put_text
        call put_end
        put 'T Z '
        call put_counter
        call put_counter
        test [turn_way], 1
        jnz .down
        put 'BJ ('
        call put_end
        put 'JB '
        call put_counter
        jmp .strict
.down:  put 'JB ('
        call put_counter
        put 'JB '
        call put_end
.strict:
        cmp [turn_way], 0Ch
        je .one
        cmp [turn_way], 0Fh
        jne .whole
.one:   put 'JB 1 '
.whole: put ') ', 4, ' '
        call put_by
        put 'BO '
        call put_by
        put 'A TAA '
        ret
.bare:  put 'H> '
        call put_by
        put 'C '
        call put_counter
        put 'OJ '
        call put_by
        put 'H== 0 T Z '
        call put_counter
        call put_by
        put 'A TAA '
        ret

; Before the loops of G i, j: the half, for when they go over the same numbers; the whole table follows after Y.
; eax = line of the G. Hidden: c, d = lowest and highest number of each one, k... = totals before it. Keeps r12-r15.
put_half:
        push r12
        push r13
        push rax
        call put_line
        mov r12, [half_outer]
        call .range
        mov r12, [half_inner]
        call .range
        put 'S '
        call put_whole
        call .low
        call put_whole
        call .high
        mov r12, [half_inner]
        call put_whole
        call .c
        call put_whole
        call .d
        call .low
        put 'H== '
        call .low_inner
        put 'C '
        call .high
        put 'H== '
        mov r12, [half_inner]
        call .d
        put 'C '
        call .high
        put 'JB '
        call .low
        put 'H> '
        mov eax, HALF_MIN - 2
        test eax, eax
        jns .least
        put '-1 '                       ; there has to be at least one
        jmp .enough
.least: call put_number
.enough:
        put 'T '
        lea r8, [.save]
        call .each
        call .outer_loop
        put 'Z '
        mov r12, [half_inner]
        call put_name
        put 'INT '                      ; the ends may be decimals: this is not run then, but it has to be right
        call .low
        put 'A G '
        mov r12, [half_inner]
        call put_name
        put 'H< '
        mov r12, [half_outer]
        call put_name
        call .body
        put 'Z '
        mov r12, [half_inner]
        call put_name
        call put_name
        put 'BJ 1 A TAA '
        call .next
        lea r8, [.double]
        call .each
        call .outer_loop
        put 'Z '
        mov r12, [half_inner]
        call put_name
        put 'INT '
        mov r12, [half_outer]
        call put_name
        put 'A '
        call .body
        call .next
        lea r8, [.restore]
        call .each
        mov r12, [half_outer]
        call .past
        mov r12, [half_inner]
        call .past
        put 'Y '
        pop rax
        pop r13
        pop r12
        ret

.range: put 'Z '
        mov al, 'c'
        call put_hidden
        mov eax, [r12+N_WAY]
        test eax, 1
        jz .from_start
        cmp qword [r12+N_BOUND], 0
        je .from_one
        call .bound
        cmp dword [r12+N_WAY], 0Fh
        jne .low_known
        put 'BJ 1 '
        jmp .low_known
.from_one:
        put '1 '
        jmp .low_known
.from_start:
        call put_name
.low_known:
        put 'A Z '
        mov al, 'd'
        call put_hidden
        mov eax, [r12+N_WAY]
        test eax, 1
        jnz .to_start
        call .bound
        cmp dword [r12+N_WAY], 0Ch
        jne .high_known
        put 'JB 1 '
        jmp .high_known
.to_start:
        call put_name
.high_known:
        put 'A '
        ret
.bound: mov rdx, [r12+N_BOUND]
        mov ecx, [r12+N_BLEN]
        call put_text
        put ' '
        ret
.low:   mov r12, [half_outer]
.c:     mov al, 'c'
        jmp put_hidden
.low_inner:
        mov r12, [half_inner]
        jmp .c
.high:  mov r12, [half_outer]
.d:     mov al, 'd'
        jmp put_hidden
.outer_loop:                            ; Z i low A G i H<= high
        put 'Z '
        mov r12, [half_outer]
        call put_name
        put 'INT '
        call .low
        put 'A G '
        call put_name
        put 'H<= '
        call .high
        ret
.next:  put 'Z '
        mov r12, [half_outer]
        call put_name
        call put_name
        put 'BJ 1 A TAA '
        ret
.body:  mov eax, [half_line]
        call put_line
        mov rdx, [half_body]
        mov ecx, [half_blen]
        call put_text
        mov eax, [rsp+8]                ; the line of the G again
        call put_line
        ret
.past:  put 'Z '                        ; where the loop leaves the number
        call put_name
        put 'INT '
        test dword [r12+N_WAY], 1
        jnz .below
        call .d
        put 'BJ 1 A '
        ret
.below: call .c
        put 'JB 1 A '
        ret
.each:  xor r13d, r13d
.name:  push r8
        call r8
        pop r8
        inc r13d
        cmp r13d, [name_count]
        jb .name
        ret
.total: mov ecx, r13d
        shl ecx, 4
        lea r9, [name_list]
        mov rdx, [r9+rcx]
        mov ecx, [r9+rcx+8]
        call put_text
        put ' '
        ret
.kept:  lea eax, [r13+'k']
        mov r12, [half_outer]
        jmp put_hidden
.save:  put 'Z '
        call .kept
        call .total
        put 'A Z '
        call .total
        put 3                           ; its zero: a number or a matrix
        call .total
        put 'A '
        ret
.double:
        put 'Z '
        call .total
        call .total
        put 'BO 2 A '
        ret
.restore:
        put 'Z '
        call .total
        call .total
        put 'BJ '
        call .kept
        put 'A '
        ret

; Before the G: when it goes to its end, the first turn and the last one, by half of the turns. The loop as written
; comes after and finds the counter past its end. r15d = line of the G. Hidden: t = turns less one, a... = the totals before.
put_total:
        push r12
        push r13
        inc [nest_ids]
        put 'S '
        call put_whole_ends
        call put_counter
        mov eax, [turn_way]
        test eax, eax
        jz .bare
        lea rdx, [ways+rax*4-0Ch*4]
        mov ecx, 4
        call put_text
        call put_end
        put 'T Z '
        call .turns
        put '('
        test [turn_way], 1
        jnz .down
        call put_end
        put 'JB '
        call put_counter
        jmp .strict
.down:  call put_counter
        put 'JB '
        call put_end
.strict:
        cmp [turn_way], 0Ch
        je .one
        cmp [turn_way], 0Fh
        jne .whole
.one:   put 'JB 1 '
.whole: put ') ', 4, ' '
        call put_by
        jmp .known
.bare:  put 'H> 0 C '
        call put_counter
        put 'OJ '
        call put_by
        put 'H== 0 T Z '
        call .turns
        call put_counter
        put 4, ' '
        call put_by
        put 'JB 1 '
.known: put 'A S '
        call .turns
        put 'H> '
        mov eax, TOTAL_MIN - 2
        call put_number
        put 'T '
        mov eax, [half_line]            ; if a total does not exist, the error is where it is written
        call put_line
        lea r12, [.save]
        call .each
        call .body
        put 'Z '
        call put_counter
        call put_counter
        cmp [turn_way], 0
        je .back
        test [turn_way], 1
        jnz .back
        put 'BJ ('
        jmp .jump
.back:  put 'JB ('
.jump:  call .turns
        put 'JB 1) BO '
        call put_by
        put 'A '
        call .body
        lea r12, [.sum]
        call .each
        put 'TAA TAA '
        mov eax, r15d                   ; the line of the G again
        call put_line
        pop r13
        pop r12
        ret
.turns: mov al, 't'
.hidden:
        mov byte [nest_name], 1
        mov [nest_name+1], al
        lea rdx, [nest_name]
        mov ecx, 2
        call put_text
        mov eax, [nest_ids]
        jmp put_number
.body:  mov eax, [half_line]
        call put_line
        mov rdx, [half_body]
        mov ecx, [half_blen]
        call put_text
        put ' '
        ret
.each:  xor r13d, r13d
.name:  call r12
        inc r13d
        cmp r13d, [name_count]
        jb .name
        ret
.kept:  lea eax, [r13+'a']
        jmp .hidden
.total: jmp put_half.total
.save:  put 'Z '
        call .kept
        call .total
        put 'A Z '
        call .total
        put 3                           ; its zero: a number or a matrix
        call .total
        put 'A '
        ret
.sum:   put 'Z '
        call .total
        call .kept
        put 'BJ '
        call .total
        put 'BO ('
        call .turns
        put 'BJ 1) JO 2 A '
        ret
