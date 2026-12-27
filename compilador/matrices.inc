; Operations with whole lists and matrices. Place by place, or each place with one number, or the product of two
; matrices. The gate of the loops (an idea of Nicolas Astorga) is here too: before multiplying it finds out once how
; large a total can get, and if it cannot outgrow the processor nothing else is checked.
;
; What is sparse stays sparse: only the places that were written are visited.

; Operations, in the low bits of r9d. Then, 16 = the left one belongs to nobody and 32 = the right one does.
OP_ADD    = 0
OP_SUB    = 1
OP_TIMES  = 2                   ; these three with a number
OP_DIVIDE = 3
OP_REST   = 4
OP_EXACT  = 5                   ; the division of the decimals
OP_MATRIX = 6
FREE_LEFT  = 16
FREE_RIGHT = 32

M_A     = 48                    ; below rbp
M_B     = 56
M_LINE  = 64
M_FLAGS = 72
M_TOP   = 80                    ; arena of big numbers when it started
M_OP    = 88                    ; routine for two places
M_C     = 96
M_ROWS  = 104                   ; the product: rows x middle by middle x columns
M_MID   = 112
M_COLS  = 120
M_J     = 136
M_HEADS = 128                   ; when they are linked by rows
M_NEXT  = 144
M_SHAPE = 176                   ; two sizes
M_SUM   = 152
M_OVER  = 184                   ; by how much the result has to be divided, as an integer of the language, or 0
CPU     = 136                   ; from rbx: 0 = not asked yet, 1 = without SSE4.1, 2 = with it

macro math_leave { lea rsp, [rbp-40]
  pop r15 r14 r13 rdi rsi rbp
  ret }

; rax = structure, rcx = structure or number, r8d = line, r9d = operation -> rax = a new structure
rt_math:
        push rbp
        mov rbp, rsp
        push rsi rdi r13 r14 r15
        sub rsp, 152
        mov [rbp-M_A], rax
        mov [rbp-M_B], rcx
        mov r8d, r8d
        mov [rbp-M_LINE], r8
        mov [rbp-M_FLAGS], r9
        mov qword [rbp-M_OVER], 0
        mov rdx, [rbx+ATOP]
        mov [rbp-M_TOP], rdx
        and r9d, 15
        cmp r9d, OP_MATRIX
        je matrix_product
        lea rdx, [place_ops]
        movsxd r10, dword [rdx+r9*4]
        add rdx, r10
        mov [rbp-M_OP], rdx
        cmp r9d, OP_SUB
        ja .numbers

        mov r9, [rax+D_NDIM]            ; same shape
        cmp qword [rax+D_MODE], LIST
        je .lengths
        cmp qword [rcx+D_MODE], LIST
        je .lengths
        mov r10, [rax+D_VOL]
        cmp r10, [rcx+D_VOL]
        jne no_match
.dim:   dec r9
        js .same
        mov r10, [rax+D_DIMS+r9*8]
        mov r11, [rcx+D_DIMS+r9*8]
        cmp r10, r11
        je .dim
        cmp qword [rax+D_VOL], WIDE
        jne no_match
        push rax
        push rcx
        push r9
        mov rax, r10
        mov rcx, r11
        call int_compare
        pop r9
        pop rcx
        pop rax
        je .dim
        jmp no_match
.lengths:
        mov rdx, rax
        call rt_size
        mov r10, rax
        mov rdx, rcx
        call rt_size
        cmp rax, r10
        jne no_match
        mov rax, [rbp-M_A]
.same:  cmp qword [rcx+D_MODE], SPARSE
        jne .dense
        cmp qword [rax+D_MODE], SPARSE
        je sparse_both
        mov eax, FREE_RIGHT
        lea rdx, [rbp-M_B]
        call side_by_side
.dense: mov rcx, [rbp-M_B]
        mov rsi, [rcx+D_PTR]
        mov r14d, 8
        jmp .result
.numbers:
        cmp qword [rax+D_MODE], SPARSE
        je sparse_number
        lea rsi, [rbp-M_B]
        xor r14d, r14d
.result:
        mov eax, FREE_LEFT
        lea rdx, [rbp-M_A]
        call owned_one                  ; the result is written over it
        cmp qword [rax+D_MODE], SPARSE
        jne .walk
        mov rdx, rax
        mov r8, [rbp-M_LINE]
        call make_dense
        mov rax, rdx
.walk:  mov r13, rax
        and qword [rbp-M_FLAGS], not FREE_LEFT
        mov rdx, rax
        call volume
        mov r15, rax
        mov rdi, [r13+D_PTR]
        test r14, r14
        jz .next
        mov rcx, [rbp-M_B]
        mov rax, [rcx+D_BIGS]
        or rax, [r13+D_BIGS]
        jnz .next
        call plain_places
.next:  dec r15
        js .end
        mov rax, [rdi]
        mov rcx, [rsi]
        call qword [rbp-M_OP]
        test al, 1
        jnz .big
        cmp qword [r13+D_BIGS], 0
        jne .big
        mov [rdi], rax
.stored:
        add rdi, 8
        add rsi, r14
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        jmp .next
.big:   mov rcx, rdi
        mov rdx, r13
        sub rcx, [r13+D_PTR]
        shr rcx, 3
        mov r8, [rbp-M_LINE]
        call rt_set_int
        jmp .stored
.end:   mov [rbp-M_C], r13

math_end:                               ; gives back what nobody keeps
        cmp qword [rbp-M_OVER], 0
        jne divide_result
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        test dword [rbp-M_FLAGS], FREE_LEFT
        jz .right
        mov rax, [rbp-M_A]
        call rt_free
.right: test dword [rbp-M_FLAGS], FREE_RIGHT
        jz .end
        mov rax, [rbp-M_B]
        call rt_free
.end:   mov rax, [rbp-M_C]
        math_leave

no_match:
        mov r8, [rbp-M_LINE]
        fail m_match

; Additions of small numbers side by side while they stay small: rdi, rsi, r15 = the first one not done
plain_places:
        mov ecx, [rbp-M_FLAGS]
        and ecx, 15
        cmp ecx, OP_SUB
        je .take
.add:   dec r15
        js .end
        mov rax, [rsi]
        add rax, [rdi]
        jo .end
        mov [rdi], rax
        add rsi, 8
        add rdi, 8
        jmp .add
.take:  dec r15
        js .end
        mov rax, [rdi]
        sub rax, [rsi]
        jo .end
        mov [rdi], rax
        add rsi, 8
        add rdi, 8
        jmp .take
.end:   inc r15
        ret

volume:                                 ; rdx = structure -> rax = its places
        mov rax, [rdx+D_USED]
        cmp qword [rdx+D_MODE], LIST
        je .end
        mov rax, [rdx+D_VOL]
.end:   ret

; eax = its flag, rdx = where the structure is written: it becomes one that can be changed -> rax
owned_one:
        test [rbp-M_FLAGS], eax
        jnz .mine
        or [rbp-M_FLAGS], eax
        push rdx
        mov rax, [rdx]
        mov r8, [rbp-M_LINE]
        call rt_copy
        pop rdx
        mov [rdx], rax
.mine:  mov rax, [rdx]
        ret
side_by_side:                           ; the same, and dense -> rax
        push rdx
        call owned_one
        mov rdx, rax
        mov r8, [rbp-M_LINE]
        call make_dense
        pop rdx
        mov rax, [rdx]
        ret

; Two places: rax, rcx -> rax. They keep rsi, rdi, r13 to r15.
place_ops dd place_add - place_ops, place_sub - place_ops, place_times - place_ops, place_divide - place_ops, place_rest - place_ops, place_exact - place_ops
place_add:
        mov r8, [rbp-M_LINE]
; rax, rcx = integers, r8d = line -> rax
int_add:
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz .big
        add rax, rcx
        jo .undo
        ret
.undo:  sub rax, rcx
.big:   jmp rt_big_add
place_sub:
        mov r8, [rbp-M_LINE]
int_sub:
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz .big
        sub rax, rcx
        jo .undo
        ret
.undo:  add rax, rcx
.big:   jmp rt_big_sub
place_times:
        mov r8, [rbp-M_LINE]
int_mul:
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz .big
        mov rdx, rax
        sar rdx, 2
        imul rdx, rcx
        jo .big
        mov rax, rdx
        ret
.big:   jmp rt_big_mul
int_compare:                            ; flags as the signed comparison of rax with rcx
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz rt_compare
        cmp rax, rcx
        ret
place_divide:
        call small_division
        jc .big
        shl rax, 2
        ret
.big:   mov r8, [rbp-M_LINE]
        jmp rt_div
place_exact:
        mov r9, rax
        call small_division
        jc .big
        test rdx, rdx
        jnz .rest
        shl rax, 2
        ret
.rest:  mov rax, r9
.big:   mov r8, [rbp-M_LINE]
        jmp rt_dec_div
place_rest:
        call small_division
        jc .big
        mov rax, rdx
        ret
.big:   mov r8, [rbp-M_LINE]
        jmp rt_rem
small_division:                         ; carry set, and nothing touched, if it is not for the processor
        mov edx, eax
        or edx, ecx
        test dl, 1
        jnz .no
        lea rdx, [rcx+4]                ; 0 fails with its line, and -1 can outgrow
        cmp rdx, 4
        jbe .no
        cqo
        idiv rcx
        clc
        ret
.no:    stc
        ret

; ---------------------------------------------------------------- sparse ones

; rax = model, rcx = value of the untouched places -> rax = an empty sparse grid with that shape
sparse_like:
        push rsi
        push rdi
        mov rsi, rax
        push rcx
        mov rcx, [rsi+D_NDIM]
        lea rcx, [rcx*8+D_DIMS]
        mov r8, [rbp-M_LINE]
        call take
        mov rdi, rax
        mov rax, [rsi+D_VOL]
        mov [rdi+D_VOL], rax
        mov rcx, [rsi+D_NDIM]
        mov [rdi+D_NDIM], rcx
.dim:   mov rax, [rsi+D_DIMS+rcx*8-8]
        mov [rdi+D_DIMS+rcx*8-8], rax
        dec rcx
        jnz .dim
        cmp qword [rdi+D_VOL], WIDE
        jne .counted
        mov rax, rdi
        mov r8, [rbp-M_LINE]
        call own_sizes
.counted:
        pop rax
        test al, 1
        jz .value
        mov r8, [rbp-M_LINE]
        call big_clone
        inc qword [rdi+D_BIGS]
.value: mov [rdi+D_DEF], rax
        mov rax, rdi
        pop rdi
        pop rsi
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        ret

sparse_store:                           ; r13 = grid, r15 = key, rax = value
        mov rdx, r13
        lea rcx, [r15-1]
        mov r8, [rbp-M_LINE]
        call rt_set_int
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        ret

sparse_both:
        mov rcx, [rcx+D_DEF]
        mov rax, [rax+D_DEF]
        call qword [rbp-M_OP]
        mov rcx, rax
        mov rax, [rbp-M_A]
        call sparse_like
        mov r13, rax
        mov [rbp-M_C], rax
        mov rax, [rbp-M_A]
        mov rsi, [rax+D_PTR]
        mov rdi, [rax+D_CAP]
.left:  dec rdi
        js .second
        mov r15, [rsi]
        test r15, r15
        jz .left_next
        mov rdx, [rbp-M_B]
        lea rax, [r15-1]
        call rt_get
        mov rcx, rax
        mov rax, [rsi+8]
        call qword [rbp-M_OP]
        call sparse_store
.left_next:
        add rsi, 16
        jmp .left
.second:                                ; the ones that only the right one has
        mov rax, [rbp-M_B]
        mov rsi, [rax+D_PTR]
        mov rdi, [rax+D_CAP]
.right: dec rdi
        js math_end
        mov r15, [rsi]
        test r15, r15
        jz .right_next
        mov rdx, [rbp-M_A]
        cmp qword [rdx+D_CAP], 0
        je .only
        mov r10, r15
        call find_place
        jne .right_next
.only:  mov rax, [rbp-M_A]
        mov rax, [rax+D_DEF]
        mov rcx, [rsi+8]
        call qword [rbp-M_OP]
        call sparse_store
.right_next:
        add rsi, 16
        jmp .right

sparse_number:
        mov rax, [rax+D_DEF]
        call qword [rbp-M_OP]
        mov rcx, rax
        mov rax, [rbp-M_A]
        call sparse_like
        mov r13, rax
        mov [rbp-M_C], rax
        mov rax, [rbp-M_A]
        mov rsi, [rax+D_PTR]
        mov rdi, [rax+D_CAP]
.next:  dec rdi
        js math_end
        mov r15, [rsi]
        test r15, r15
        jz .skip
        mov rax, [rsi+8]
        mov rcx, [rbp-M_B]
        call qword [rbp-M_OP]
        call sparse_store
.skip:  add rsi, 16
        jmp .next

; ---------------------------------------------------------------- product of matrices

matrix_product:
        mov rdx, rax
        mov eax, 1
        call size_of
        mov [rbp-M_MID], rax
        mov rdx, rcx
        xor eax, eax
        call size_of
        mov rcx, [rbp-M_MID]
        call int_compare
        jne no_match
        mov rax, [rbp-M_A]              ; an untouched place that is not 0 adds something everywhere
        cmp qword [rax+D_MODE], SPARSE
        jne .left
        cmp qword [rax+D_DEF], 0
        je .left
        mov eax, FREE_LEFT
        lea rdx, [rbp-M_A]
        call side_by_side
.left:  mov rcx, [rbp-M_B]
        cmp qword [rcx+D_MODE], SPARSE
        jne .right
        cmp qword [rcx+D_DEF], 0
        je .right
        mov eax, FREE_RIGHT
        lea rdx, [rbp-M_B]
        call side_by_side
.right: mov rax, [rbp-M_A]
        mov rcx, [rbp-M_B]
        cmp qword [rax+D_MODE], SPARSE
        je linked_product
        cmp qword [rcx+D_MODE], SPARSE
        jne .dense
        mov rdx, [rcx+D_VOL]            ; side by side only if it takes no more than the left one already does
        cmp rdx, [rax+D_VOL]
        ja linked_product
        mov eax, FREE_RIGHT
        lea rdx, [rbp-M_B]
        call side_by_side
.dense: mov rax, [rbp-M_A]
        mov rcx, [rbp-M_B]
        mov rdx, [rax+D_DIMS]
        mov [rbp-M_ROWS], rdx
        mov rdx, [rax+D_DIMS+8]
        mov [rbp-M_MID], rdx
        mov rdx, [rcx+D_DIMS+8]
        mov [rbp-M_COLS], rdx
        imul rdx, [rbp-M_ROWS]
        jo .wide
        mov r14, rdx                    ; places of the result
        call new_matrix
        mov rcx, r14
        shr rcx, 60
        jnz .wide
        lea rcx, [r14*8]
        mov r8, [rbp-M_LINE]
        call take
        mov [r13+D_PTR], rax
        mov [r13+D_CAP], r14
        mov qword [r13+D_MODE], DENSE
.integers:                              ; with M_OVER set the two of them are integers already
        mov rax, [rbp-M_A]
        mov rcx, [rbp-M_B]
        mov rdx, [rax+D_BIGS]
        or rdx, [rcx+D_BIGS]
        jz .fits
        cmp qword [rbp-M_OVER], 0
        je shared_product
        jmp any_product
.fits:
        mov rdx, rax                    ; how large can a total get?
        call largest
        mov rdi, rax
        mov rdx, [rbp-M_B]
        call largest
        mov rsi, rax
        mul rdi
        jo .large
        mul qword [rbp-M_MID]
        jo .large
        shr rax, 61
        jnz .large
        mov rax, rdi
        shr rax, 31
        jnz one_by_one
        mov rax, rsi
        shr rax, 29
        jnz one_by_one
        call has_sse41
        je pairs
        jmp one_by_one
.large: lea rax, [rdi+1]                ; the sum of their bits says if 128 are enough
        bsr rax, rax
        lea rcx, [rsi+1]
        bsr rcx, rcx
        add rax, rcx
        mov rcx, [rbp-M_MID]
        bsr rcx, rcx
        lea rax, [rax+rcx+3]
        cmp rax, 126
        jbe wide_product
        jmp any_product
.wide:  mov r8, [rbp-M_LINE]
        fail m_memory

; Decimals. What the relation of relacion.inc does with a factor in common, with the denominators of a whole matrix: they
; are taken out once, the product is one of integers, which goes as fast as any other, and what was taken out divides at
; the end. If it does not fit in the processor, or there are roots, each place is worked out as it is.
shared_product:
        mov rdx, rax
        call shared_denominator
        jc any_product
        mov [rbp-M_HEADS], rax
        mov rdx, [rbp-M_B]
        call shared_denominator
        jc any_product
        mov [rbp-M_NEXT], rax
        mul qword [rbp-M_HEADS]
        jo any_product
        mov rdx, SMALL_TOP
        cmp rax, rdx
        jae any_product
        cmp rax, 1                      ; no fraction, only big integers
        je any_product
        shl rax, 2
        mov [rbp-M_OVER], rax
        mov rcx, [rbp-M_HEADS]
        mov eax, FREE_LEFT
        lea rdx, [rbp-M_A]
        call without_denominators
        mov rcx, [rbp-M_NEXT]
        mov eax, FREE_RIGHT
        lea rdx, [rbp-M_B]
        call without_denominators
        jmp matrix_product.integers

; rdx = dense one -> rax = smallest number that all its denominators divide. Carry set if it does not fit, or there are
; roots.
shared_denominator:
        push rsi
        push rdi
        push r14
        mov rsi, [rdx+D_PTR]
        mov rdi, [rdx+D_VOL]
        mov r9d, 1
        cmp qword [rdx+D_BIGS], 0
        je .end
        xor r14d, r14d                  ; the last one looked at
.next:  mov rax, [rsi]
        add rsi, 8
        test al, 1
        jz .skip
        mov rcx, [rax-1]
        bt rcx, FRACTION
        jnc .skip
        bt rcx, ROOTS
        jc .no
        mov rcx, [rax+7]
        only_count rcx
        lea rcx, [rax+rcx*8+15]
        cmp qword [rcx], 1
        jne .no
        mov r10, [rcx+8]
        cmp r10, r14
        je .skip
        mov r14, r10
        mov rax, r9
        mov rcx, r10
        call common_digit
        mov rcx, rax
        mov rax, r10
        xor edx, edx
        div rcx
        mul r9
        jo .no
        mov r9, rax
        shr rax, 61
        jnz .no
.skip:  dec rdi
        jnz .next
.end:   mov rax, r9
        clc
        jmp .out
.no:    stc
.out:   pop r14
        pop rdi
        pop rsi
        ret

; eax = its flag, rdx = where the dense one is written, rcx = by how much: another one takes its place, with each number
; that many times
without_denominators:
        cmp rcx, 1
        je .same
        push rsi rdi r13 r14 r15 rax rdx
        mov r15, rcx
        mov rsi, [rdx]
        mov ecx, D_DIMS + 16
        mov r8, [rbp-M_LINE]
        call take
        mov r13, rax
        mov qword [r13+D_NDIM], 2
        mov rax, [rsi+D_DIMS]
        mov [r13+D_DIMS], rax
        mov rax, [rsi+D_DIMS+8]
        mov [r13+D_DIMS+8], rax
        mov rcx, [rsi+D_VOL]
        mov [r13+D_VOL], rcx
        mov [r13+D_CAP], rcx
        mov qword [r13+D_MODE], DENSE
        shl rcx, 3
        mov r8, [rbp-M_LINE]
        call take
        mov [r13+D_PTR], rax
        mov rdi, rax
        mov rsi, [rsi+D_PTR]
        xor r14d, r14d
.next:  mov rax, [rsi+r14*8]
        test al, 1
        jz .small
        mov rdx, 4 or (1 shl FRACTION)  ; one digit above and one below
        cmp [rax-1], rdx
        jne .any
        mov rcx, [rax+31]
        mov r9, [rax+7]
        mov r10, [rax+15]
        mov rax, r15
        xor edx, edx
        div rcx                         ; exact
        mul r10
        jo .again
        mov rdx, SMALL_TOP
        cmp rax, rdx
        jae .again
        sar r9, 63
        xor rax, r9
        sub rax, r9
        shl rax, 2
        jmp .store
.again: mov rax, [rsi+r14*8]
        jmp .any
.small: mov rcx, rax
        imul rcx, r15
        jo .any
        mov rax, rcx
.store: mov [rdi+r14*8], rax
        jmp .stored
.any:   lea rcx, [r15*4]
        call place_times
        mov rcx, r14
        mov rdx, r13
        mov r8, [rbp-M_LINE]
        call rt_set_int
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
.stored:
        inc r14
        cmp r14, [r13+D_VOL]
        jb .next
        pop rdx
        pop rax
        mov rcx, [rdx]
        mov [rdx], r13
        test [rbp-M_FLAGS], eax
        jnz .free
        or [rbp-M_FLAGS], eax
        jmp .end
.free:  mov rax, rcx
        call rt_free
.end:   pop r15 r14 r13 rdi rsi
.same:  ret

; What was taken out divides each place of the result, once
divide_result:
        mov r13, [rbp-M_C]
        mov r14, [r13+D_VOL]
        mov rsi, [r13+D_PTR]
        xor r15d, r15d
.next:  mov rax, [rsi+r15*8]
        test rax, rax
        jz .zero
        mov rcx, [rbp-M_OVER]
        call place_exact
        mov rcx, r15
        mov rdx, r13
        mov r8, [rbp-M_LINE]
        call rt_set_int
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
.zero:  inc r15
        cmp r15, r14
        jb .next
        mov qword [rbp-M_OVER], 0
        jmp math_end

new_matrix:                             ; r14 = places -> r13, without them yet
        mov ecx, D_DIMS + 16
        mov r8, [rbp-M_LINE]
        call take
        mov r13, rax
        mov [rbp-M_C], rax
        mov [rax+D_VOL], r14
        mov qword [rax+D_NDIM], 2
        mov rdx, [rbp-M_ROWS]
        mov [rax+D_DIMS], rdx
        mov rdx, [rbp-M_COLS]
        mov [rax+D_DIMS+8], rdx
        ret

largest:                                ; rdx = dense one with small numbers -> rax = the largest one, without sign
        mov r9, [rdx+D_PTR]
        mov rcx, [rdx+D_VOL]
        xor eax, eax
        xor edx, edx
.next:  mov r10, [r9]
        cmp r10, rax
        cmovg rax, r10
        cmp r10, rdx
        cmovl rdx, r10
        add r9, 8
        dec rcx
        jnz .next
        sar rax, 2
        sar rdx, 2
        neg rdx
        cmp rdx, rax
        cmova rax, rdx
        ret

has_sse41:                              ; zero flag set if it is there
        cmp dword [rbx+CPU], 0
        jne .known
        push rbx
        mov eax, 1
        cpuid
        pop rbx
        shr ecx, 19
        and ecx, 1
        inc ecx
        mov [rbx+CPU], ecx
.known: cmp dword [rbx+CPU], 2
        ret

; In the three that follow a row of the left one goes through the right one row by row, side by side in memory
; rsi = row of the left one, rdi = row of the result, r14 = rows left
product_start:
        mov rax, [rbp-M_A]
        mov rsi, [rax+D_PTR]
        mov rdi, [r13+D_PTR]
        mov r14, [rbp-M_ROWS]
        mov r15, [rbp-M_COLS]
        ret

; Nothing can outgrow, one number at a time
one_by_one:
        call product_start
.row:   mov rax, [rbp-M_B]
        mov r9, [rax+D_PTR]
        mov r10, [rbp-M_MID]
.mid:   mov r11, [rsi]
        add rsi, 8
        sar r11, 2
        jz .zero
        xor ecx, ecx
.place: mov rax, [r9+rcx*8]
        imul rax, r11
        add [rdi+rcx*8], rax
        inc rcx
        cmp rcx, r15
        jb .place
.zero:  lea r9, [r9+r15*8]
        dec r10
        jnz .mid
        lea rdi, [rdi+r15*8]
        dec r14
        jnz .row
        jmp math_end

; Two at a time, four rows of the right one in each pass. The numbers fit in 32 bits with their two low ones.
pairs:  call product_start
.row:   mov rax, [rbp-M_B]
        mov r8, [rax+D_PTR]
        mov r10, [rbp-M_MID]
.four:  sub r10, 4
        jb .few
        mov rax, [rsi]
        or rax, [rsi+8]
        or rax, [rsi+16]
        or rax, [rsi+24]
        jz .skip
        irps n, 0 1 2 3 {
        mov rax, [rsi+n*8]
        sar rax, 2
        movq xmm#n, rax
        punpcklqdq xmm#n, xmm#n
        }
        lea r9, [r8+r15*8]
        lea r11, [r9+r15*8]
        lea rdx, [r11+r15*8]
        xor ecx, ecx
        mov rax, r15
        and rax, -2
        jz .odd
.two:   movdqu xmm4, [r8+rcx*8]
        pmuldq xmm4, xmm0
        movdqu xmm5, [r9+rcx*8]
        pmuldq xmm5, xmm1
        paddq xmm4, xmm5
        movdqu xmm5, [r11+rcx*8]
        pmuldq xmm5, xmm2
        paddq xmm4, xmm5
        movdqu xmm5, [rdx+rcx*8]
        pmuldq xmm5, xmm3
        paddq xmm4, xmm5
        movdqu xmm5, [rdi+rcx*8]
        paddq xmm4, xmm5
        movdqu [rdi+rcx*8], xmm4
        add rcx, 2
        cmp rcx, rax
        jb .two
.odd:   cmp rcx, r15
        jae .skip
        movq xmm4, [r8+rcx*8]
        pmuldq xmm4, xmm0
        movq xmm5, [r9+rcx*8]
        pmuldq xmm5, xmm1
        paddq xmm4, xmm5
        movq xmm5, [r11+rcx*8]
        pmuldq xmm5, xmm2
        paddq xmm4, xmm5
        movq xmm5, [rdx+rcx*8]
        pmuldq xmm5, xmm3
        paddq xmm4, xmm5
        movq rax, xmm4
        add [rdi+rcx*8], rax
.skip:  add rsi, 32
        mov rax, r15
        shl rax, 5
        add r8, rax
        jmp .four
.few:   add r10, 4
        jz .done
.one:   mov r11, [rsi]
        add rsi, 8
        sar r11, 2
        jz .zero
        xor ecx, ecx
.place: mov rax, [r8+rcx*8]
        imul rax, r11
        add [rdi+rcx*8], rax
        inc rcx
        cmp rcx, r15
        jb .place
.zero:  lea r8, [r8+r15*8]
        dec r10
        jnz .one
.done:  lea rdi, [rdi+r15*8]
        dec r14
        jnz .row
        jmp math_end

; A total can outgrow the processor but not 128 bits: rsi = row of the left one, r15 = place of the result
wide_product:
        call product_start
        xor r15d, r15d
.row:   mov qword [rbp-M_J], 0
.cell:  mov rax, [rbp-M_B]
        mov rcx, [rbp-M_J]
        mov rax, [rax+D_PTR]
        lea r9, [rax+rcx*8]             ; goes down the column
        mov r10, [rbp-M_COLS]
        shl r10, 3
        xor ecx, ecx
        xor r8d, r8d                    ; the total in r11:r8
        xor r11d, r11d
.mid:   mov rax, [rsi+rcx*8]
        mov rdx, [r9]
        sar rax, 2
        sar rdx, 2
        imul rdx
        add r8, rax
        adc r11, rdx
        add r9, r10
        inc rcx
        cmp rcx, [rbp-M_MID]
        jb .mid
        call wide_number
        mov rcx, r15
        mov rdx, r13
        mov r8, [rbp-M_LINE]
        call rt_set_int
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        inc r15
        mov rax, [rbp-M_J]
        inc rax
        mov [rbp-M_J], rax
        cmp rax, [rbp-M_COLS]
        jb .cell
        mov rax, [rbp-M_MID]
        lea rsi, [rsi+rax*8]
        dec r14
        jnz .row
        jmp math_end

wide_number:                            ; r11:r8 -> rax = the number, in the arena if it is big
        push rdi
        mov rax, r11
        sar rax, 63
        xor r8, rax
        xor r11, rax
        sub r8, rax
        sbb r11, rax
        and eax, 1
        push rax
        push r8
        push r11
        mov ecx, 2
        mov r8, [rbp-M_LINE]
        call arena_take
        mov rdi, rax
        pop r11
        pop r8
        mov [rdi+8], r8
        mov [rdi+16], r11
        mov ecx, 2
        pop rax
        call big_finish
        pop rdi
        ret

; Numbers of any size
any_product:
        call product_start
        xor r15d, r15d
.row:   mov qword [rbp-M_J], 0
.cell:  mov qword [rbp-M_SUM], 0
        xor r14d, r14d
.mid:   mov rax, r14
        imul rax, [rbp-M_COLS]
        add rax, [rbp-M_J]
        mov rcx, [rbp-M_B]
        mov rcx, [rcx+D_PTR]
        mov rcx, [rcx+rax*8]
        mov rax, [rsi+r14*8]
        test rax, rax
        jz .zero
        test rcx, rcx
        jz .zero
        call place_times
        mov rcx, rax
        mov rax, [rbp-M_SUM]
        call place_add
        mov [rbp-M_SUM], rax
.zero:  inc r14
        cmp r14, [rbp-M_MID]
        jb .mid
        mov rax, [rbp-M_SUM]
        mov rcx, r15
        mov rdx, r13
        mov r8, [rbp-M_LINE]
        call rt_set_int
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        inc r15
        mov rax, [rbp-M_J]
        inc rax
        mov [rbp-M_J], rax
        cmp rax, [rbp-M_COLS]
        jb .cell
        mov rax, [rbp-M_MID]
        lea rsi, [rsi+rax*8]
        cmp r15, [r13+D_VOL]
        jb .row
        jmp math_end

; Only the places written in both add something. The ones of the right one are linked by rows: a grid says which is
; the last written of each row, and each of them which was before. So the shapes can be of any size.
; Positions here are integers of the language.
linked_product:
        mov rdx, rax                    ; the result: rows of the left one by columns of the right one
        xor eax, eax
        call size_of
        mov [rbp-M_ROWS], rax
        mov rdx, rcx
        mov eax, 1
        call size_of
        mov [rbp-M_COLS], rax
        mov rcx, [rbp-M_ROWS]
        mov [rbp-M_SHAPE], rax          ; the last size first
        mov [rbp-M_SHAPE+8], rcx
        mov ecx, 2
        call empty_grid
        mov [rbp-M_C], rax
        mov rax, [rbp-M_MID]
        mov [rbp-M_SHAPE], rax
        mov ecx, 1
        call empty_grid
        mov [rbp-M_HEADS], rax
        mov rax, [rbp-M_B]
        mov rdi, [rax+D_CAP]            ; places to look at
        lea rcx, [rdi*8+8]
        mov r8, [rbp-M_LINE]
        call take
        mov [rbp-M_NEXT], rax
        xor r14d, r14d
.link:  cmp r14, rdi
        jae .linked
        mov rax, [rbp-M_B]
        call written
        jz .link_next
        mov rcx, [rbp-M_COLS]
        mov r8, [rbp-M_LINE]
        call rt_div
        mov rdx, [rbp-M_HEADS]
        call to_position
        mov r15, rax
        call rt_get
        mov rcx, [rbp-M_NEXT]
        mov [rcx+r14*8], rax
        lea rax, [r14+1]
        mov rcx, r15
        mov rdx, [rbp-M_HEADS]
        mov r8, [rbp-M_LINE]
        call rt_set
        call arena_back
.link_next:
        inc r14
        jmp .link
.linked:
        mov rax, [rbp-M_A]
        mov r15, [rax+D_CAP]
        xor r14d, r14d
.next:  cmp r14, r15
        jae .end
        mov rax, [rbp-M_A]
        call written
        jz .skip
        mov [rbp-M_SUM], rcx            ; its value
        mov r13, rax
        mov rcx, [rbp-M_MID]
        mov r8, [rbp-M_LINE]
        call rt_rem
        mov rdx, [rbp-M_HEADS]
        call to_position
        call rt_get
        test rax, rax
        jz .skip
        mov rdi, rax
        mov rax, r13
        mov rcx, [rbp-M_MID]
        mov r8, [rbp-M_LINE]
        call rt_div
        mov rcx, [rbp-M_COLS]
        call place_times
        mov r13, rax                    ; where its row of the result starts
.match: dec rdi
        push qword [rbx+ATOP]
        push r14
        mov r14, rdi
        mov rax, [rbp-M_B]
        call written
        pop r14
        push rcx
        mov rcx, [rbp-M_COLS]
        mov r8, [rbp-M_LINE]
        call rt_rem
        mov rcx, r13
        call place_add
        mov rdx, [rbp-M_C]
        call to_position
        mov rsi, rax
        call rt_get
        xchg rax, [rsp]                 ; the total waits
        mov rcx, rax
        mov rax, [rbp-M_SUM]
        call place_times
        pop rcx
        call place_add
        mov rdx, [rbp-M_C]
        mov rcx, rsi
        mov r8, [rbp-M_LINE]
        call rt_set_int
        pop qword [rbx+ATOP]
        mov rcx, [rbp-M_NEXT]
        mov rdi, [rcx+rdi*8]
        test rdi, rdi
        jnz .match
.skip:  call arena_back
        inc r14
        jmp .next
.end:   mov rax, [rbp-M_NEXT]
        call free_text
        mov rax, [rbp-M_HEADS]
        call rt_free
        jmp math_end

arena_back:
        mov rdx, [rbp-M_TOP]
        mov [rbx+ATOP], rdx
        ret

empty_grid:                             ; ecx = dimensions, sizes at M_SHAPE -> rax = a sparse grid of zeros
        push rdi
        push rcx
        lea rcx, [rcx*8+D_DIMS]
        mov r8, [rbp-M_LINE]
        call take
        mov rdi, rax
        pop qword [rax+D_NDIM]
        lea rcx, [rbp-M_SHAPE]
        mov r8, [rbp-M_LINE]
        call set_shape
        mov rax, rdi
        pop rdi
        ret

; rax = grid, r14 = which of its places -> zero flag set if it adds nothing; rax = position, rcx = value
written:
        mov r9, [rax+D_PTR]
        cmp qword [rax+D_MODE], SPARSE
        je .sparse
        mov rcx, [r9+r14*8]
        mov rax, r14
        test rcx, rcx
        jz .end
        jmp .number
.sparse:
        mov rdx, r14
        shl rdx, 4
        mov rcx, [r9+rdx+8]
        mov r9, [r9+rdx]
        test r9, r9
        jz .end
        cmp qword [rax+D_VOL], WIDE
        lea rax, [r9-1]
        jne .number
        mov rax, r9
        push rcx
        mov ecx, 4
        call place_sub
        pop rcx
        jmp .yes
.number:
        mov rdx, rax
        shr rdx, 61
        jnz .long
        shl rax, 2
.yes:   or edx, 1
.end:   ret
.long:  push rcx                        ; a position that is not a small integer
        push rax
        mov ecx, 1
        mov r8, [rbp-M_LINE]
        call arena_take
        pop rdx
        mov qword [rax], 1
        mov [rax+8], rdx
        inc rax
        pop rcx
        jmp .yes

; rax = position as an integer, rdx = grid -> rax = as rt_get and rt_set want it. Keeps rdx.
to_position:
        cmp qword [rdx+D_VOL], WIDE
        je .wide
        test al, 1
        jnz .long
        shr rax, 2
        ret
.long:  mov rax, [rax+7]
        ret
.wide:  push rdx
        mov ecx, 4
        call place_add
        dec rax
        pop rdx
        ret
