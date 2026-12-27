; Union: bits one after another, OB. The idea is Nicolas Astorga's: join bits, and anything can be joined; and keep with
; each number its inverse, so that it can go back to what it was.
;
; A bit and its inverse are never equal. So the length of each piece is written with every bit next to its inverse, from
; the lowest one, and the first pair of equal bits is the seam where the length ends. The bits of the piece follow, as
; they are:
;   seam 00   a number: its sign, and its bits from the lowest one without the highest, which is always 1. 0 has none.
;   seam 11   1 bit: si or no. A multiple of 8: a text. 4 more than that: a decimal, which is the piece of its numerator
;             and the one of its denominator, and zeros up to that length. 2 more: one with roots, which is, for each
;             of its terms, the piece of its coefficient and the one of what is under its root, and then zeros.
; So 5 takes 9 bits, and a text of 1000 letters 28 more than its letters.
;
; It shares the header of the lists and grids (estructuras.inc): D_PTR = the bits, D_CAP = room in qwords, D_USED = pieces.
; The lowest bit of each qword goes first, and what is past the end is always 0, up to one qword to spare. It does not
; know where its pieces are: it looks for them when they are asked for, and only remembers the last one.
STRIP = 4
U_BITS  = D_VOL                 ; bits written
U_PIECE = D_DEF                 ; last piece looked for, from 0, and the bit where it starts
U_AT    = D_DIMS
U_SIZE  = D_DIMS + 8

; Kinds, those of the compiler
KIND_INT   = 1
KIND_TX    = 2
KIND_LOG   = 3
KIND_UNION = 4
KIND_DEC   = 5                  ; it is written as KIND_INT when it is whole, and one that joins may say so always
KIND_OWNED = 100h               ; that union has no owner: it is given back

J_LINE = 48                     ; below rbp
J_ROOM = 56                     ; bits on their way
J_ATOP = 64
J_DIGIT = 72                    ; the only digit of a small number
J_SIGN = 80
macro union_enter { push rbp
  mov rbp, rsp
  push rsi rdi r13 r14 r15
  sub rsp, 40
  mov r8d, r8d
  mov [rbp-J_LINE], r8 }
macro union_leave { lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }

; rdx = address of the variable: an empty union
rt_union:
        push rsi
        mov rsi, rdx
        xor eax, eax
        xchg rax, [rsi]
        push r8
        call rt_free
        pop r8
        call empty_union
        mov [rsi], rax
        pop rsi
        ret
; Asking the system for memory takes longer than joining a few pieces: a small union that is given back rests, already
; empty, until another one is needed. There are never more resting than those that were in use at the same time.
REST_CAP = 128                  ; qwords; a larger one goes back to the system. Criterion, not a measurement.
U_NEXT  = D_USED                ; the next one that rests
empty_union:
        mov rax, [rbx+RESTING]
        test rax, rax
        jz .take
        xor ecx, ecx
        xchg rcx, [rax+U_NEXT]
        mov [rbx+RESTING], rcx
        ret
.take:  mov ecx, U_SIZE
        call take
        mov qword [rax+D_MODE], STRIP
        mov qword [rax+D_NDIM], 1
        ret

union_rest:                             ; rax = union that nobody uses any more
        cmp qword [rax+D_CAP], REST_CAP
        ja free_both
        push rdi
        mov rdx, rax
        mov rcx, [rdx+U_BITS]
        add rcx, 63
        shr rcx, 6
        mov rdi, [rdx+D_PTR]
        xor eax, eax
        rep stosq
        mov [rdx+U_BITS], rax
        mov [rdx+U_PIECE], rax
        mov [rdx+U_AT], rax
        mov rax, [rbx+RESTING]
        mov [rdx+U_NEXT], rax
        mov [rbx+RESTING], rdx
        pop rdi
        ret

; rax = value, ecx = its kind, r8d = line -> rax = a union that starts with it
rt_join_new:
        cmp ecx, KIND_UNION + KIND_OWNED
        je .same
        push rax
        push rcx
        push r8
        call empty_union
        mov rdx, rax
        pop r8
        pop rcx
        pop rax
        jmp rt_join
.same:  ret

; rdx = union, rax = value, ecx = its kind, r8d = line: adds it at the end -> rax = the union
rt_join:
        union_enter
        mov rsi, rdx
        cmp cl, KIND_UNION
        je .union
        inc qword [rsi+D_USED]
        cmp cl, KIND_TX
        je .text
        cmp cl, KIND_LOG
        je .yesno
        test al, 1
        jz .number
        bt qword [rax-1], FRACTION
        jc .decimal
.number:
        call number_piece
        jmp .end
.decimal:
        bt qword [rax-1], ROOTS
        jc .roots
        call parts_of
        push rdx
        push rax
        call number_length
        mov rdi, rax
        mov rax, [rsp+8]
        call number_length
        add rdi, rax
        lea rax, [rdi+3]                ; up to 4 more than a multiple of 8
        and rax, -8
        add rax, 4
        sub rdi, rax                    ; the zeros, less than 0
        mov r9d, 3
        call put_length
        pop rax
        call number_piece
        pop rax
        call number_piece
        mov qword [rbp-J_ROOM], 0
        lea rdx, [rbp-J_ROOM]
        mov rcx, rdi
        neg rcx
        jmp .put
.roots: mov r13, rax                    ; its terms go first to a union of their own, which knows how long they are
        call empty_union
        mov rdi, rax
        mov rax, r13
        call count_terms
        mov r15, rcx
        xor r14d, r14d
.term:  mov rax, r13
        mov rcx, r14
        call term_of
        push rdx
        call .aside
        pop rax
        call .aside
        inc r14
        cmp r14, r15
        jb .term
        mov r13, [rdi+U_BITS]
        lea r14, [r13+7]                ; 2 more than a multiple of 8, with two zeros at least: a coefficient that is 0
        and r14, -8
        add r14, 2
        mov rax, r14
        mov r9d, 3
        call put_length
        mov rdx, [rdi+D_PTR]
        mov rcx, r13
        call put_bits
        mov rax, rdi
        call union_rest
        mov qword [rbp-J_ROOM], 0
        lea rdx, [rbp-J_ROOM]
        mov rcx, r14
        sub rcx, r13
        jmp .put
.aside: mov rdx, rdi
        mov ecx, KIND_DEC
        mov r8, [rbp-J_LINE]
        jmp rt_join
.text:  mov r13, rax
        mov rax, [r13]
        shl rax, 3
        mov r9d, 3
        call put_length
        lea rdx, [r13+8]
        mov rcx, [r13]
        shl rcx, 3
        jmp .put
.yesno: mov r13, rax
        mov eax, 1
        mov r9d, 3
        call put_length
        mov [rbp-J_ROOM], r13
        lea rdx, [rbp-J_ROOM]
        mov ecx, 1
.put:   call put_bits
.end:   mov rax, rsi
        union_leave
.union: mov r13, rax                    ; its bits are already as they have to be
        mov r14d, ecx
        mov rcx, [r13+U_BITS]
        call room_for                   ; it may be the same union: it could move
        mov rax, [r13+D_USED]
        add [rsi+D_USED], rax
        mov rdx, [r13+D_PTR]
        mov rcx, [r13+U_BITS]
        call put_bits
        test r14d, KIND_OWNED
        jz .end
        mov rax, r13
        call rt_free
        jmp .end

number_bits:                            ; rax = integer -> r13 = its digits, r14 = bits below the highest one, r15 = length
        lea rdx, [rbp-J_DIGIT]
        call big_view
        mov r13, rdx
        mov [rbp-J_SIGN], rax
        xor r15d, r15d
        test rcx, rcx
        jz .end
        dec rcx
        bsr r14, [r13+rcx*8]
        shl rcx, 6
        add r14, rcx
        lea r15, [r14+1]
.end:   ret

number_piece:                           ; rax = integer: its piece at the end of the union rsi
        call number_bits
        mov rax, r15
        xor r9d, r9d
        call put_length
        test r15, r15
        jz .end
        lea rdx, [rbp-J_SIGN]
        mov ecx, 1
        call put_bits
        mov rdx, r13
        mov rcx, r14
        jmp put_bits
.end:   ret

number_length:                          ; rax = integer, not 0 -> rax = bits that its piece takes
        call number_bits
        bsr rax, r15
        lea rax, [r15+rax*2+4]          ; each bit of the length with its inverse, and the seam
        ret

; rax = length, r9d = seam: each bit next to its inverse, and the seam
put_length:
        push r13
        push r14
        mov r13, rax
        mov r14d, r9d
.start: xor edx, edx
        xor ecx, ecx
.bit:   test r13, r13
        jz .seam
        mov r8d, r13d
        and r8d, 1
        mov eax, 2
        sub eax, r8d                    ; 01 for a 1, 10 for a 0
        shl rax, cl
        or rdx, rax
        shr r13, 1
        add ecx, 2
        cmp ecx, 64
        jb .bit
        call .out
        jmp .start
.seam:  mov eax, r14d
        shl rax, cl
        or rdx, rax
        add ecx, 2
        call .out
        pop r14
        pop r13
        ret
.out:   mov [rbp-J_ROOM], rdx
        lea rdx, [rbp-J_ROOM]
        jmp put_bits

; rsi = union, rcx = bits that are coming: room for them, and a qword to spare
room_for:
        mov rax, [rsi+U_BITS]
        lea rcx, [rax+rcx+127]
        shr rcx, 6
        mov rax, [rsi+D_CAP]
        cmp rcx, rax
        jbe .end
        add rax, rax                    ; it doubles, or takes what it needs if that is more
        cmp rcx, rax
        cmovb rcx, rax
        push rcx
        shl rcx, 3
        mov rax, [rsi+D_PTR]
        mov r8, [rbp-J_LINE]
        call resize
        mov [rsi+D_PTR], rax
        pop qword [rsi+D_CAP]
.end:   ret

; rsi = union, rdx = where the bits are (whole qwords can be read there), rcx = how many: adds them at the end
put_bits:
        push rdx
        push rcx
        call room_for
        pop r11
        pop rdx
        test r11, r11
        jz .end
        mov r9, [rsi+U_BITS]
        add [rsi+U_BITS], r11
        mov r10, r9
        shr r10, 6
        shl r10, 3
        add r10, [rsi+D_PTR]
        and r9d, 63
.next:  mov rax, [rdx]
        add rdx, 8
        cmp r11, 64
        jae .whole
        mov ecx, r11d
        mov r8, -1
        shl r8, cl
        not r8
        and rax, r8
.whole: mov ecx, r9d
        mov r8, rax
        shl rax, cl
        or [r10], rax
        neg ecx
        jz .even
        shr r8, cl
        or [r10+8], r8
.even:  add r10, 8
        sub r11, 64
        ja .next
.end:   ret

; rsi = union, rax = first bit, rcx = how many, rdi = where they go, in whole qwords
get_bits:
        test rcx, rcx
        jz .end
        mov r11, rcx
        mov r10, rax
        shr r10, 6
        shl r10, 3
        add r10, [rsi+D_PTR]
        mov r9d, eax
        and r9d, 63
.next:  mov rax, [r10]
        mov ecx, r9d
        shr rax, cl
        neg ecx
        jz .even
        mov rdx, [r10+8]
        shl rdx, cl
        or rax, rdx
.even:  add r10, 8
        cmp r11, 64
        jae .put
        mov ecx, r11d
        mov rdx, -1
        shl rdx, cl
        not rdx
        and rax, rdx
.put:   mov [rdi], rax
        add rdi, 8
        sub r11, 64
        ja .next
.end:   ret

; rsi = union, rax = bit where a piece starts -> r14 = first of its own bits, r15 = how many, ecx = kind
piece_at:
        mov r8, rax
        xor r15d, r15d
        xor r11d, r11d
.load:  mov r10, r8
        shr r10, 6
        shl r10, 3
        add r10, [rsi+D_PTR]
        mov ecx, r8d
        and ecx, 63
        mov r9, [r10]
        shr r9, cl
        neg ecx
        jz .even
        mov rdx, [r10+8]
        shl rdx, cl
        or r9, rdx
.even:  mov r10d, 32
.pair:  mov eax, r9d
        and eax, 3
        add r8, 2
        cmp eax, 2
        je .zero
        cmp eax, 1
        jne .seam                       ; two equal bits
        bts r15, r11
.zero:  inc r11d
        shr r9, 2
        dec r10d
        jnz .pair
        jmp .load
.seam:  mov r14, r8
        mov ecx, KIND_INT
        test eax, eax
        jz .end
        mov ecx, KIND_LOG
        cmp r15, 1
        je .end
        mov ecx, KIND_TX
        mov eax, r15d
        and eax, 7
        jz .end
        mov ecx, KIND_DEC
.end:   ret

; r14 = where the bits of a decimal start -> rax, in the arena. Uses r14, r15.
piece_decimal:
        test r15d, 2
        jnz piece_roots
        mov rax, r14
        call piece_at
        call piece_number
        push rax
        lea rax, [r14+r15]
        call piece_at
        call piece_number
        mov rcx, rax
        pop rax
        mov r8, [rbp-J_LINE]
        jmp fraction_from

; The same for one with roots
piece_roots:
        push r13
        push rdi
        mov r13, r14
        xor edi, edi
        mov rax, r14
.count: call piece_at
        test r15, r15
        jz .counted
        lea rax, [r14+r15]
        call piece_at
        lea rax, [r14+r15]
        inc edi
        jmp .count
.counted:
        mov rcx, rdi
        call new_list
        push r15
.next:  call .value
        test rax, rax
        jz .end
        push rax
        call .value
        pop rcx
        mov r15, [rsp]
        mov rdx, [r15]
        inc qword [r15]
        shl rdx, 4
        mov [r15+rdx+8], rcx
        mov [r15+rdx+16], rax
        jmp .next
.end:   pop r15
        call list_number
        pop rdi
        pop r13
        ret
.value: mov rax, r13
        call piece_at
        lea r13, [r14+r15]
        cmp ecx, KIND_DEC
        je piece_decimal
        jmp piece_number

; r14, r15 = the bits of a number -> rax, in the arena if it is big
piece_number:
        xor eax, eax
        test r15, r15
        jz .end
        lea rcx, [r15-1]
        shr rcx, 6
        inc rcx                         ; digits
        push rcx
        mov r8, [rbp-J_LINE]
        call arena_take
        push rax
        mov rcx, [rsp+8]
        lea rdi, [rax+rcx*8]
        mov qword [rdi], 0
        lea rdi, [rax+8]
        lea rax, [r14+1]
        lea rcx, [r15-1]
        call get_bits
        pop rdi
        pop rcx
        lea rax, [r15-1]
        and eax, 63
        mov rdx, [rdi+rcx*8]
        bts rdx, rax                    ; the highest one, which is not written
        mov [rdi+rcx*8], rdx
        mov rdx, r14
        shr rdx, 3
        add rdx, [rsi+D_PTR]
        movzx eax, byte [rdx]
        mov edx, r14d
        and edx, 7
        bt eax, edx
        setc al
        movzx eax, al
        jmp big_finish
.end:   ret

piece_yesno:                            ; r14 = its bit -> eax
        mov rax, r14
        mov ecx, 1
        lea rdi, [rbp-J_ROOM]
        call get_bits
        mov eax, [rbp-J_ROOM]
        ret

piece_text:                             ; r14, r15 = the bits of a text -> rax = the text, in the arena
        lea rcx, [r15+63]
        shr rcx, 6
        mov r8, [rbp-J_LINE]
        call arena_take
        push rax
        mov rcx, r15
        shr rcx, 3
        mov [rax], rcx
        lea rdi, [rax+8]
        mov rax, r14
        mov rcx, r15
        call get_bits
        pop rax
        ret

; rdx = union, rax = which piece (from 1), ecx = kind wanted, r8d = line -> rax = its value
rt_piece:
        test al, 1
        jnz no_place
        sar rax, 2
        dec rax
        cmp rax, [rdx+D_USED]
        jae no_place
        union_enter
        mov rsi, rdx
        mov r13, rax
        push rcx
        mov rdi, [rsi+U_PIECE]          ; from the last one, or from the start if that one is behind
        mov rax, [rsi+U_AT]
        cmp r13, rdi
        jae .look
        xor edi, edi
        xor eax, eax
.look:  cmp rdi, r13
        jae .found
        call piece_at
        lea rax, [r14+r15]
        inc rdi
        jmp .look
.found: mov [rsi+U_PIECE], r13
        mov [rsi+U_AT], rax
        call piece_at
        pop rdx
        mov r8, [rbp-J_LINE]
        cmp ecx, edx
        je .asked
        cmp edx, KIND_DEC               ; a whole one is written as an integer
        jne .other
        cmp ecx, KIND_INT
        jne .other
.asked: cmp ecx, KIND_TX
        je .text
        jb .number
        cmp ecx, KIND_LOG
        je .yesno
        call piece_decimal
        union_leave
.number:
        call piece_number
        union_leave
.yesno: call piece_yesno
        union_leave
.text:  mov rax, [rbx+ATOP]
        mov [rbp-J_ATOP], rax
        call piece_text
        mov r8, [rbp-J_LINE]
        call kept_text
        mov rcx, [rbp-J_ATOP]
        mov [rbx+ATOP], rcx
        union_leave
.other: fail m_piece

; rax = union: shows its pieces, one next to the other
union_show:
        union_enter
        mov rsi, rax
        mov r13, [rsi+D_USED]
        mov rax, [rbx+ATOP]
        mov [rbp-J_ATOP], rax
        xor eax, eax
.next:  dec r13
        js .end
        call piece_at
        lea rdx, [r14+r15]
        push rdx                        ; the next one
        cmp ecx, KIND_TX
        je .text
        jb .number
        cmp ecx, KIND_LOG
        je .yesno
        call piece_decimal
        jmp .show
.number:
        call piece_number
.show:  mov r8, [rbp-J_LINE]
        call rt_int
        jmp .shown
.yesno: call piece_yesno
        call rt_log
        jmp .shown
.text:  call piece_text
        call rt_text
.shown: mov rax, [rbp-J_ATOP]
        mov [rbx+ATOP], rax
        pop rax
        jmp .next
.end:   union_leave

; rax, rcx = unions, r8d = 1 if the first one has no owner, plus 2 if the second -> rax = 1 if they are equal
rt_union_eq:
        push rsi
        push rdi
        push r13
        push r14
        push rcx
        push rax
        mov r14d, r8d
        xor r13d, r13d
        mov rdx, [rax+U_BITS]
        cmp rdx, [rcx+U_BITS]
        jne .free
        mov rsi, [rax+D_PTR]
        mov rdi, [rcx+D_PTR]
        lea rcx, [rdx+63]
        shr rcx, 6
        cmp rcx, rcx                    ; two empty ones are equal
        repe cmpsq
        sete r13b
.free:  pop rax
        test r14d, 1
        jz .second
        call rt_free
.second:
        pop rax
        test r14d, 2
        jz .end
        call rt_free
.end:   mov eax, r13d
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = union, r8d = line -> rax = the text that it shows, in the arena
union_text:
        union_enter
        mov rsi, rax
        mov r13, [rsi+D_USED]
        xor edi, edi                    ; bytes, at most
        xor eax, eax
.next:  dec r13
        js .sized
        call piece_at
        lea rax, [r14+r15]
        cmp ecx, KIND_TX
        je .text
        cmp ecx, KIND_DEC
        je .decimal
        shr r15, 1                      ; a number of n bits has fewer than n/2 + 1 digits, and its sign
        lea rdi, [rdi+r15+2]
        jmp .next
.decimal:                               ; one with n bits below its point has at most n digits there
        lea rdi, [rdi+r15+SHOWN_REPEAT+8]
        jmp .next
.text:  shr r15, 3
        add rdi, r15
        jmp .next
.sized: mov rcx, rdi
        mov r8, [rbp-J_LINE]
        call aside_start
        mov rdi, rcx
        mov rax, rsi
        mov r8, [rbp-J_LINE]
        call union_show
        mov rcx, rdi
        call aside_end
        union_leave

; rax = union, ecx = 1 if it has no owner, r8d = line -> rax = its text, which stays
rt_union_text:
        union_enter
        mov rsi, rax
        mov r13d, ecx
        mov r14, [rbx+ATOP]
        call union_text
        mov r8, [rbp-J_LINE]
        call kept_text
used_union:                             ; rsi = union, r13d = 1 if it is given back, r14 = the arena as it was
        mov rdi, rax
        mov [rbx+ATOP], r14
        test r13d, r13d
        jz .end
        mov rax, rsi
        call rt_free
.end:   mov rax, rdi
        union_leave

; rax = union, rcx = text, edx = 1 if the union has no owner, r8d = line -> rax = 1 if that is what it shows
rt_union_is:
        union_enter
        mov rsi, rax
        mov rdi, rcx
        mov r13d, edx
        mov r14, [rbx+ATOP]
        call union_text
        mov rcx, rdi
        call rt_text_eq
        jmp used_union
