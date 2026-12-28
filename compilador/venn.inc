; Lists as sets: what two of them share, what only one has, or all. From the Venn of Janax SO, also by Nicolas Astorga: regions,
; which one is looked at first, criterion and direction. An element is given once, from the list looked at first, in its order.
;
; The elements are gone over once: who is in a list is known by a table with the golden mix, like the ones of the sparse grids.
; To put in order, runs of two are merged, then of four... and equal ones stay as they were.

IN_BOTH = 1                     ; regions
IN_LEFT = 2
IN_RIGHT = 4
LET_LEFT = 16                   ; that structure has no owner: it is given back
LET_RIGHT = 32

; Frame, below rbp
E_TYPE  = 48
E_ASKED = 56
E_LINE  = 64
E_MARK  = 72
E_LEFT  = 80                    ; the lists
E_RIGHT = 88
E_LIST  = 96                    ; the new one
E_A     = 104                   ; their elements and how many
E_AN    = 112
E_B     = 120
E_BN    = 128
E_MASK  = 136                   ; to put integers in order (order_mask)
E_TA    = 144                   ; tables: where they are, and at + 8, their places less 1
E_TB    = 160
E_TO    = 176
macro set_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 152
  mov [rbp-E_LINE], r8
  mov r10, [rbx+ATOP]
  mov [rbp-E_MARK], r10 }
macro set_leave { mov rcx, [rbp-E_MARK]
  mov [rbx+ATOP], rcx
  lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }

; rax, rcx = lists, r9d = regions, lists without owner and type (from bit 8), r8d = line -> rax = a new list
rt_venn:
        set_enter
        mov [rbp-E_LEFT], rax
        mov [rbp-E_RIGHT], rcx
        movzx eax, r9b
        mov [rbp-E_ASKED], rax
        shr r9d, 8
        mov [rbp-E_TYPE], r9
        lea rdx, [rbp-E_LIST]
        mov qword [rdx], 0
        call rt_list
        mov rdx, [rbp-E_LEFT]
        call elements
        mov [rbp-E_A], rax
        mov [rbp-E_AN], rcx
        mov rdx, [rbp-E_RIGHT]
        call elements
        mov [rbp-E_B], rax
        mov [rbp-E_BN], rcx
        add rcx, [rbp-E_AN]
        lea rdx, [rbp-E_TO]
        call table_new
        mov eax, [rbp-E_ASKED]
        and eax, IN_BOTH + IN_LEFT
        jz .right
        mov rsi, [rbp-E_A]
        mov rdi, [rbp-E_AN]
        cmp eax, IN_BOTH + IN_LEFT
        je .left_all
        mov rax, [rbp-E_B]
        mov rcx, [rbp-E_BN]
        lea rdx, [rbp-E_TB]
        call table_fill
        mov r14d, [rbp-E_ASKED]         ; 1 = only the ones that are there
        and r14d, IN_BOTH
        lea r13, [rbp-E_TB]
        call give_elements
        jmp .right
.left_all:
        xor r13d, r13d
        call give_elements
.right: test dword [rbp-E_ASKED], IN_RIGHT
        jz .done
        mov rsi, [rbp-E_B]
        mov rdi, [rbp-E_BN]
        xor r13d, r13d
        test dword [rbp-E_ASKED], IN_LEFT
        jnz .rest                       ; the ones of the other list were given already
        mov rax, [rbp-E_A]
        mov rcx, [rbp-E_AN]
        lea rdx, [rbp-E_TA]
        call table_fill
        lea r13, [rbp-E_TA]
        xor r14d, r14d
.rest:  call give_elements
.done:  test dword [rbp-E_ASKED], LET_LEFT
        jz .kept
        mov rax, [rbp-E_LEFT]
        call rt_free
.kept:  test dword [rbp-E_ASKED], LET_RIGHT
        jz .end
        mov rax, [rbp-E_RIGHT]
        call rt_free
.end:   mov rax, [rbp-E_LIST]
        set_leave

; rdx = list -> rax = its values one after another, in the arena, and rcx = how many
elements:
        push rsi
        push rdi
        push r13
        push r14
        mov rsi, rdx
        call volume
        mov rdi, rax
        mov rcx, rax
        mov r8, [rbp-E_LINE]
        shr rax, 60
        jz .room
        fail m_memory
.room:  call arena_take
        mov r14, rax
        xor r13d, r13d
        cmp qword [rsi+D_MODE], LIST
        jne .next
        cmp qword [rsi+D_DENOM], 0
        jne .next
        cmp qword [rsi+D_ROOT], 0
        jne .next
        push rdi
        push rax
        mov rcx, rdi
        mov rsi, [rsi+D_PTR]
        mov rdi, rax
        rep movsq
        pop rax
        pop rdi
        jmp .end
.next:  cmp r13, rdi
        jae .end
        mov rdx, rsi
        mov rax, r13
        mov r8, [rbp-E_LINE]
        call rt_get_dec
        mov [r14+r13*8], rax
        inc r13
        jmp .next
.end:   mov rax, r14
        mov rcx, rdi
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rcx = how many could go in, rdx = where to leave it: an empty table, never more than half full
table_new:
        push rdi
        push rdx
        inc rcx
        bsr rcx, rcx
        mov eax, 4
        shl rax, cl
        push rax
        mov rcx, rax
        mov r8, [rbp-E_LINE]
        call arena_take
        mov rdi, rax
        mov rcx, [rsp]
        mov rdx, [rsp+8]
        mov [rdx], rax
        xor eax, eax
        rep stosq
        pop rcx
        dec rcx
        mov [rdx+8], rcx
        pop rdx
        pop rdi
        ret

; rax = elements, rcx = how many, rdx = where to leave a table with them
table_fill:
        push rsi
        push rdi
        push r13
        mov rsi, rax
        mov rdi, rcx
        mov r13, rdx
        call table_new
.next:  dec rdi
        js .end
        mov rax, rsi
        mov rdx, r13
        call table_find
        jnz .there
        mov [r9], rsi
.there: add rsi, 8
        jmp .next
.end:   pop r13
        pop rdi
        pop rsi
        ret

; rsi = elements, rdi = how many, r13 = table or 0: the ones that are in it (r14d = 1) or are not (0) go to the new list, once
give_elements:
.next:  dec rdi
        js .end
        test r13, r13
        jz .asked
        mov rax, rsi
        mov rdx, r13
        call table_find
        setnz al
        movzx eax, al
        cmp eax, r14d
        jne .past
.asked: mov rax, rsi
        lea rdx, [rbp-E_TO]
        call table_find
        jnz .past
        mov [r9], rsi
        mov rax, [rsi]
        call give_element
.past:  add rsi, 8
        jmp .next
.end:   ret
; rax = value: to the end of the new list
give_element:
        mov rcx, [rbp-E_LIST]
        mov r8, [rbp-E_LINE]
        cmp dword [rbp-E_TYPE], 2
        je rt_append_text
        cmp dword [rbp-E_TYPE], 5
        je rt_append_dec
        cmp dword [rbp-E_TYPE], 1
        je rt_append_int
        jmp rt_append

; rax = where an element is, rdx = table -> r9 = its place there, or the empty one where it would go: then, zero flag set
table_find:
        push rsi
        push rdi
        push r13
        mov rsi, [rax]
        mov r13, rdx
        mov r9, GOLD
        cmp dword [rbp-E_TYPE], 2
        je .text
        mov rax, rsi
        cmp dword [rbp-E_TYPE], 3
        je .mix                         ; si/no is not a number, whose lowest bit tells the big ones
        test al, 1
        jz .mix
        mov rcx, [rsi-1]
        mov r10, rcx
        only_count rcx
        mov rax, r10
.digit: imul rax, r9
        rol rax, 32
        xor rax, [rsi+rcx*8-1]
        dec rcx
        jnz .digit
        jmp .mix
.text:  mov rcx, [rsi]
        mov rax, rcx
        lea r10, [rsi+8]
.whole: sub rcx, 8
        jb .tail
        imul rax, r9
        rol rax, 32
        xor rax, [r10]
        add r10, 8
        jmp .whole
.tail:  add rcx, 8
        jz .mix
        neg ecx
        shl ecx, 3
        mov r11, [r10]                  ; it can be read: only what is text counts
        shl r11, cl
        imul rax, r9
        rol rax, 32
        xor rax, r11
.mix:   imul rax, r9
        rol rax, 32                     ; the high half, that has all of it
        mov rdi, rax
.look:  and rdi, [r13+8]
        mov r9, [r13]
        lea r9, [r9+rdi*8]
        mov rcx, [r9]
        test rcx, rcx
        jz .end
        mov rcx, [rcx]
        mov rax, rsi
        cmp dword [rbp-E_TYPE], 2
        je .texts
        cmp rax, rcx
        je .found
        test al, 1
        jz .other
        test cl, 1
        jz .other
        mov r10, [rax-1]
        only_count r10
.same:  mov r11, [rax+r10*8-1]
        cmp r11, [rcx+r10*8-1]
        jne .other
        dec r10
        jns .same
        jmp .found
.texts: push r9
        call rt_text_eq
        pop r9
        test eax, eax
        jnz .found
.other: inc rdi
        jmp .look
.found: or eax, 1
.end:   pop r13
        pop rdi
        pop rsi
        ret

; rax = list, ecx = type, edx = 1 from the largest to the smallest, + LET_LEFT, r8d = line -> rax = a new list in order
rt_order:
        set_enter
        mov [rbp-E_LEFT], rax
        mov [rbp-E_TYPE], rcx
        mov [rbp-E_ASKED], rdx
        lea rdx, [rbp-E_LIST]
        mov qword [rdx], 0
        call rt_list
        mov rdx, [rbp-E_LEFT]
        call elements
        mov [rbp-E_A], rax
        mov [rbp-E_AN], rcx
        mov r8, [rbp-E_LINE]
        call arena_take
        mov [rbp-E_B], rax
        call order_mask
        call order_turn
        mov r15d, 1                     ; how long the runs already in order are
.pass:  cmp r15, [rbp-E_AN]
        jae .ready
        xor r14d, r14d                  ; where the next two start
        mov rdi, [rbp-E_B]
.pair:  mov rcx, [rbp-E_AN]
        cmp r14, rcx
        jae .passed
        mov rax, [rbp-E_A]
        lea rsi, [rax+r14*8]            ; the first one, up to r9
        lea r9, [r14+r15]
        cmp r9, rcx
        cmova r9, rcx
        lea r10, [r9+r15]
        cmp r10, rcx
        cmova r10, rcx
        mov r14, r10
        lea r13, [rax+r9*8]             ; the second one, up to r10
        mov r9, r13
        lea r10, [rax+r10*8]
        cmp qword [rbp-E_MASK], 0
        je .one
.quick: cmp rsi, r9                     ; without guessing which one goes: guessing wrong half of the times costs more
        jae .second
        cmp r13, r10
        jae .first
        mov rax, [rsi]
        mov rcx, [r13]
        xor edx, edx
        cmp rcx, rax
        cmovl rax, rcx
        setl dl
        mov [rdi], rax
        add rdi, 8
        lea r13, [r13+rdx*8]
        xor edx, 1
        lea rsi, [rsi+rdx*8]
        jmp .quick
.one:   cmp rsi, r9
        jae .second
        cmp r13, r10
        jae .first
        mov rax, [rsi]
        mov rcx, [r13]
        call .goes_after
        ja .second
.first: movsq
        cmp rsi, r9
        jb .one
        cmp r13, r10
        jb .one
        jmp .pair
.second:
        cmp r13, r10
        jae .pair
        mov rax, [r13]
        mov [rdi], rax
        add r13, 8
        add rdi, 8
        jmp .one
.passed:
        mov rax, [rbp-E_A]
        xchg rax, [rbp-E_B]
        mov [rbp-E_A], rax
        add r15, r15
        jmp .pass
.ready: call order_turn
        mov rsi, [rbp-E_A]
        mov rdi, [rbp-E_AN]
.give:  dec rdi
        js rt_venn.done
        mov rax, [rsi]
        add rsi, 8
        call give_element
        jmp .give
; rax, rcx = values -> flags as an unsigned comparison: above if the first one goes after the second one. Keeps r9, r10.
.goes_after:
        test dword [rbp-E_ASKED], 1
        jz .up
        xchg rax, rcx
.up:    cmp dword [rbp-E_TYPE], 2
        je .texts
        mov edx, eax
        or edx, ecx
        cmp dword [rbp-E_TYPE], 3
        je .short
        test dl, 1
        jnz .long
.short:
        mov rdx, 8000000000000000h
        xor rax, rdx
        xor rcx, rdx
        cmp rax, rcx
        ret
.long:  push r9
        push r10
        mov r8, [rbp-E_LINE]
        call rt_compare
        setg al
        pop r10
        pop r9
        movzx eax, al
        cmp eax, 0                      ; above only if it is 1
        ret
.texts: push rsi
        push rdi
        lea rsi, [rax+8]
        lea rdi, [rcx+8]
        mov rax, [rax]
        mov rdx, [rcx]
        mov rcx, rax
        cmp rcx, rdx
        cmova rcx, rdx
        cmp rcx, rcx
        repe cmpsb
        jne .told
        cmp rax, rdx                    ; one starts like the other: the shortest goes first
.told:  pop rdi
        pop rsi
        ret

; Integers of one register are compared as they are. For the other way round, all their bits are turned, and turned back at the
; end. E_MASK = the bits to turn, or 1 if none has to; 0 = they are not all like that.
order_mask:
        mov qword [rbp-E_MASK], 0
        cmp dword [rbp-E_TYPE], 2
        je .end
        cmp dword [rbp-E_TYPE], 3
        je .end
        mov rax, [rbp-E_A]
        mov rcx, [rbp-E_AN]
        xor edx, edx
.next:  dec rcx
        js .seen
        or rdx, [rax+rcx*8]
        jmp .next
.seen:  test dl, 1
        jnz .end
        mov eax, 1
        mov rcx, -4
        test dword [rbp-E_ASKED], 1
        cmovnz rax, rcx
        mov [rbp-E_MASK], rax
.end:   ret
order_turn:
        mov rdx, [rbp-E_MASK]
        cmp rdx, 1
        jbe .end
        mov rax, [rbp-E_A]
        mov rcx, [rbp-E_AN]
.next:  dec rcx
        js .end
        xor [rax+rcx*8], rdx
        jmp .next
.end:   ret

; rdx = list, rcx = from which one, rax = how many, r9d = type, r8d = line -> rax = a new list with the ones that there are
rt_some:
        set_enter
        mov [rbp-E_TYPE], r9
        mov [rbp-E_LEFT], rdx
        test cl, 1
        jnz .far
        sar rcx, 2
        jle no_place
        dec rcx
        jmp .from
.far:   bt qword [rcx-1], SIGN_BIT
        jc no_place
        mov rcx, 7FFFFFFFFFFFFFFFh
.from:  test al, 1
        jnz .many
        sar rax, 2
        js no_place
        jmp .count
.many:  bt qword [rax-1], SIGN_BIT
        jc no_place
        mov rax, 7FFFFFFFFFFFFFFFh
.count: mov rsi, rcx
        mov rdi, rax
        lea rdx, [rbp-E_LIST]
        mov qword [rdx], 0
        call rt_list
        mov rdx, [rbp-E_LEFT]
        call volume
        mov r13, rax                    ; without a sign, the ones that have no end too
.next:  cmp rsi, r13
        jae .end
        dec rdi
        js .end
        mov rcx, [rbp-E_MARK]
        mov [rbx+ATOP], rcx
        mov rdx, [rbp-E_LEFT]
        mov rax, rsi
        mov r8, [rbp-E_LINE]
        call rt_get_dec
        call give_element
        inc rsi
        jmp .next
.end:   mov rax, [rbp-E_LIST]
        set_leave
