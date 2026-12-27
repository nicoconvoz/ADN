; A matrix with roots is taken apart into layers, one for each root: the fractions in one matrix, and what goes with each
; root in another one, with 0 where a place has nothing of it. First the roots are worked out, that say which layer goes
; with which one and where it lands; then each one is an operation of fractions (calibre.inc), which are the ones of
; integers. Idea of Nicolas Astorga, as well as this: with one root for all of it there are no layers, only the matrix with
; its root written once.
;
; D_ROOT is what is under the root that all its places are multiplied by, as in raices.inc, or 0 if they are worth what they
; keep; and D_NEXT is the next layer, or 0. A place is worth what all the layers have there. It is not seen from outside,
; like the denominators: reading a place adds the layers, and writing something that does not fit in the only one there is
; brings them together again. So does reading as many places as it has.
;
; While layers are worked with, their roots are in a list of the arena: how many, and the root and the structure of each one.
; There every layer is a matrix like any other. This is the frame of dec_enter:
L_A     = Q_A
L_B     = Q_B
L_LEFT  = Q_C                   ; the layers of the left one
L_RIGHT = Q_D                   ; the ones of the right one, or the terms of a number
L_DONE  = Q_G                   ; the ones of the result
L_OP    = Q_X
L_FLAGS = Q_Y
L_KEY   = 120

LAYERS_MOST = 32                ; more different roots than these are left place by place
LAYERS_EMPTY = 16               ; and so are they if only one place in this many would have something

macro layer_operation left, right, flags { mov r9d, flags
  mov rcx, right
  mov rax, left
  mov r8, [rbp-Q_LINE]
  call rt_math }

; rax, rcx = operands, r8d = line, edx = operation of rt_math -> rax = the result, or 0 if this is not for layers
layers_math:
        dec_enter
        mov [rbp-L_A], rax
        mov [rbp-L_B], rcx
        mov [rbp-L_OP], rdx
        cmp edx, OP_REST
        je .no
        mov rdx, rax
        call find_layers
        test eax, eax
        js .no
        mov r13d, eax
        cmp dword [rbp-L_OP], OP_SUB
        jbe .matrix
        cmp dword [rbp-L_OP], OP_MATRIX
        je .matrix
        mov rax, [rbp-L_B]
        xor ecx, ecx
        call any_roots
        jnz .number
        test r13d, r13d
        jnz .terms
.no:    xor eax, eax
        dec_leave
.number:
        cmp dword [rbp-L_OP], OP_EXACT
        jne .terms
        mov dword [rbp-L_OP], OP_TIMES
        int_operation rt_dec_div, ONE, [rbp-L_B]
        mov [rbp-L_B], rax
.terms: mov rax, [rbp-L_B]
        call count_terms
        mov r13, rcx
        cmp rcx, 1                      ; 0 has none, and dividing by it has to fail
        adc r13, 0
        mov rcx, r13
        call pair_list
        mov [rbp-L_RIGHT], rax
        mov [rax], r13
        lea rdi, [rax+8]
        xor r14d, r14d
.term:  mov rax, [rbp-L_B]
        mov rcx, r14
        call term_of
        mov [rdi], rdx
        mov [rdi+8], rax
        add rdi, 16
        inc r14
        cmp r14, r13
        jb .term
        mov rdx, [rbp-L_A]
        call layer_list
        mov [rbp-L_LEFT], rax
        jmp .listed
.matrix:
        mov rdx, [rbp-L_B]
        call find_layers
        test eax, eax
        js .no
        or r13d, eax
        jz .no
        mov rdx, [rbp-L_A]
        call layer_list
        mov [rbp-L_LEFT], rax
        mov rdx, [rbp-L_B]
        cmp rdx, [rbp-L_A]
        je .itself
        call layer_list
.itself:
        mov [rbp-L_RIGHT], rax
        call part_layers
        mov rax, [rbp-L_LEFT]
.listed:
        call part_layers
        mov rax, [rbp-L_LEFT]
        mov rax, [rax]
        mov rcx, [rbp-L_RIGHT]
        mov rcx, [rcx]
        imul rcx, rax
        add rcx, rax
        mov rax, [rbp-L_RIGHT]
        add rcx, [rax]
        call pair_list
        mov [rbp-L_DONE], rax
        mov rsi, [rbp-L_LEFT]
        mov rdi, [rsi]
        cmp dword [rbp-L_OP], OP_SUB
        ja .products

.left:  add rsi, 16                     ; adding: the ones of the left, and then the others go to their roots
        mov rax, [rsi-8]
        mov rcx, [rsi]
        xor r9d, r9d
        call gather
        dec rdi
        jnz .left
        mov rsi, [rbp-L_RIGHT]
        mov rdi, [rsi]
.right: add rsi, 16
        mov rax, [rsi-8]
        mov rcx, [rsi]
        mov r9, [rbp-L_OP]
        call gather
        dec rdi
        jnz .right
        jmp .gathered

.products:                              ; each layer with each one: where it lands, and then its operation
        mov r13, [rbp-L_RIGHT]
        mov r14, [r13]
.each:  add r13, 16
        mov rax, [rsi+8]
        mov rcx, [r13-8]
        call root_product
        mov [rbp-L_KEY], rax
        mov r15, rdx                    ; what went out of the root
        mov rcx, [r13]
        cmp dword [rbp-L_OP], OP_TIMES
        jne .worked
        mov rax, rcx
        int_operation rt_big_mul, rax, r15
        mov r15d, ONE
        mov rcx, rax
.worked:
        layer_operation [rsi+16], rcx, [rbp-L_OP]
        cmp r15, ONE
        je .placed
        layer_operation rax, r15, OP_TIMES + FREE_LEFT
.placed:
        mov rcx, rax
        mov rax, [rbp-L_KEY]
        mov r9d, OP_ADD + FREE_RIGHT
        call gather
        dec r14
        jnz .each
        add rsi, 16
        dec rdi
        jnz .products

.gathered:
        mov rax, [rbp-L_LEFT]
        call join_layers
        cmp dword [rbp-L_OP], OP_SUB
        jbe .both
        cmp dword [rbp-L_OP], OP_MATRIX
        jne .shown
.both:  mov rax, [rbp-L_RIGHT]
        call join_layers
.shown: mov rsi, [rbp-L_DONE]           ; the ones that are all 0 go, but the last one
        mov rdi, [rsi]
        mov r13, rsi                    ; the ones that stay
        mov qword [rsi], 0
.keep:  add rsi, 16
        mov rdx, [rsi]
        cmp rdi, 1
        ja .look
        mov rax, [rbp-L_DONE]
        cmp qword [rax], 0
        je .stays
.look:  call all_zero
        jne .stays
        mov rax, [rsi]
        call rt_free
        jmp .kept
.stays: mov rax, [rsi-8]
        test al, 1
        jz .short
        mov r8, [rbp-Q_LINE]
        call big_clone
.short: mov rcx, [rsi]
        add r13, 16
        mov [r13-8], rax
        mov [r13], rcx
        mov rax, [rbp-L_DONE]
        inc qword [rax]
.kept:  dec rdi
        jnz .keep
        mov rax, [rbp-L_DONE]
        cmp qword [rax], 1
        jne .several
        mov rdx, [rax+16]
        call all_zero
        jne .several
        mov rax, [rbp-L_DONE]           ; 0 has no root
        mov rcx, [rax+8]
        mov qword [rax+8], ONE
        test cl, 1
        jz .several
        lea rax, [rcx-1]
        call free_text
.several:
        mov rax, [rbp-L_DONE]
        call join_layers
        mov rdx, [rbp-L_DONE]
        mov rdx, [rdx+16]
        call places_of
        mov [rdx+D_PAID], r9
        mov rax, rdx
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        dec_leave

; rax = root, rcx = layer, r9d = operation, and FREE_RIGHT if the layer belongs to nobody: it goes with the one of the
; result that has its root, or it is a new one
gather:
        push rsi
        push rdi
        push r13
        push r14
        push r15
        mov r13, rax
        mov r14, rcx
        mov [rbp-L_FLAGS], r9
        mov rsi, [rbp-L_DONE]
        mov rdi, [rsi]
.next:  dec rdi
        js .new
        add rsi, 16
        mov rax, r13
        mov rcx, [rsi-8]
        call root_ratio
        test rax, rax
        jz .next
        cmp rax, ONE
        je .together
        mov r9, [rbp-L_FLAGS]
        and r9d, FREE_RIGHT
        shr r9d, 1                      ; FREE_LEFT
        or r9d, OP_TIMES
        mov rcx, rax
        mov rax, r14
        mov r8, [rbp-Q_LINE]
        call rt_math
        mov r14, rax
        or qword [rbp-L_FLAGS], FREE_RIGHT
.together:
        mov r9, [rbp-L_FLAGS]
        or r9d, FREE_LEFT
        mov rcx, r14
        mov rax, [rsi]
        mov r8, [rbp-Q_LINE]
        call rt_math
        mov [rsi], rax
        jmp .end
.new:   mov r9, [rbp-L_FLAGS]
        test r9d, 15
        jnz .turned
        mov rax, r14
        test r9d, FREE_RIGHT
        jnz .put
        mov r8, [rbp-Q_LINE]
        call rt_copy
        jmp .put
.turned:
        layer_operation r14, -ONE, OP_TIMES
.put:   mov rsi, [rbp-L_DONE]
        mov rcx, [rsi]
        inc qword [rsi]
        shl rcx, 4
        mov [rsi+rcx+8], r13
        mov [rsi+rcx+16], rax
.end:   pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

pair_list:                              ; rcx = pairs at most -> rax = an empty list
        lea rcx, [rcx*2+1]
        mov r8, [rbp-Q_LINE]
        call arena_take
        mov qword [rax], 0
        ret

; rdx = structure -> rax = the list of its layers. One without roots is a layer of 1.
layer_list:
        mov r10, rdx
        xor ecx, ecx
.count: inc rcx
        mov r10, [r10+D_NEXT]
        test r10, r10
        jnz .count
        push rcx
        push rdx
        call pair_list
        pop rdx
        pop qword [rax]
        lea r9, [rax+8]
.next:  mov rcx, [rdx+D_ROOT]
        test rcx, rcx
        jnz .rooted
        mov ecx, ONE
.rooted:
        mov [r9], rcx
        mov [r9+8], rdx
        add r9, 16
        mov rdx, [rdx+D_NEXT]
        test rdx, rdx
        jnz .next
        ret

part_layers:                            ; rax = list: each one by itself
        mov rcx, [rax]
.next:  add rax, 16
        mov rdx, [rax]
        mov qword [rdx+D_ROOT], 0
        mov qword [rdx+D_NEXT], 0
        dec rcx
        jnz .next
        ret

join_layers:                            ; rax = list: with their roots, and one after the other
        mov rcx, [rax]
        cmp rcx, 1
        jne .next
        cmp qword [rax+8], ONE
        je .end
.next:  add rax, 16
        mov rdx, [rax]
        mov r9, [rax-8]
        mov [rdx+D_ROOT], r9
        dec rcx
        jz .end
        mov r9, [rax+16]
        mov [rdx+D_NEXT], r9
        jmp .next
.end:   ret

all_zero:                               ; rdx = structure -> zero flag set if it has nothing
        cmp qword [rdx+D_BIGS], 0
        jne .end
        cmp qword [rdx+D_DEF], 0
        jne .end
        push rsi
        push rdi
        push r13
        call each_place
.next:  dec rdi
        js .zero
        mov rax, [rsi]
        add rsi, r13
        test rax, rax
        jz .next
        jmp .out
.zero:  xor eax, eax
.out:   pop r13
        pop rdi
        pop rsi
.end:   ret

; rax = structure, r8d = line -> rax = another one with its shape and all 0
empty_like:
        push rsi
        push rdi
        mov rsi, rax
        mov rcx, [rsi+D_NDIM]
        lea rcx, [rcx*8+D_DIMS]
        call take
        mov rdi, rax
        mov rcx, [rsi+D_NDIM]
.dim:   mov rax, [rsi+D_DIMS+rcx*8-8]
        mov [rdi+D_DIMS+rcx*8-8], rax
        dec rcx
        jnz .dim
        mov rax, [rsi+D_NDIM]
        mov [rdi+D_NDIM], rax
        mov rax, [rsi+D_VOL]
        mov [rdi+D_VOL], rax
        mov rcx, [rsi+D_MODE]
        mov [rdi+D_MODE], rcx
        cmp rcx, SPARSE
        je .end
        mov rax, [rsi+D_USED]
        mov [rdi+D_USED], rax
        mov rdx, rsi
        call volume
        mov [rdi+D_CAP], rax
        lea rcx, [rax*8]
        test rcx, rcx
        jz .end
        call take
        mov [rdi+D_PTR], rax
.end:   mov rax, rdi
        pop rdi
        pop rsi
        ret

exchange:                               ; rdx, rax = structures of the same shape: each one gets what the other had
        xor ecx, ecx
.next:  mov r9, [rdx+rcx]
        mov r10, [rax+rcx]
        mov [rdx+rcx], r10
        mov [rax+rcx], r9
        add ecx, 8
        cmp ecx, D_DIMS
        jb .next
        ret

; rdx = structure, rax = value, r8d = line: it is what its untouched places are worth
new_default:
        test al, 1
        jz .small
        call big_clone
        inc qword [rdx+D_BIGS]
.small: mov [rdx+D_DEF], rax
        ret

; rdx = structure, frame of dec_enter -> eax = 1 if it has roots, and then it is in layers; 0 if it has none; -1 if it is
; better place by place
find_layers:
        mov eax, 1
        cmp qword [rdx+D_ROOT], 0
        jne .end
        mov eax, -1
        cmp qword [rdx+D_VOL], WIDE
        je .end
        xor eax, eax
        cmp qword [rdx+D_BIGS], 0
        je .end
        push rsi
        push rdi
        push r13
        push r14
        push r15
        mov r14, rdx
        mov ecx, LAYERS_MOST + 1
        call pair_list
        mov r15, rax                    ; the roots, and later the layer of each one
        mov rdx, r14
        call each_place
        push rdi                        ; places
        push 0                          ; terms with something
        push 0                          ; 1 if there is a root
        mov rax, [r14+D_DEF]
        jmp .value
.next:  mov rax, [rsi]
        add rsi, r13
.value: test rax, rax
        jz .skip
        mov ecx, eax
        and ecx, 1
        jz .whole
        bt qword [rax-1], ROOTS
        jnc .whole
        mov qword [rsp], 1
        push rsi
        push rdi
        mov rdi, rax
        xor esi, esi
.term:  mov rax, rdi
        mov rcx, rsi
        call term_of
        mov rax, rdx
        call .find
        inc rsi
        inc qword [rsp+16+8]
        mov rax, rdi
        call count_terms
        cmp rsi, rcx
        jae .found
        cmp qword [r15], LAYERS_MOST
        jbe .term
.found: pop rdi
        pop rsi
        jmp .counted
.whole: mov eax, ONE
        call .find
        inc qword [rsp+8]
.counted:
        cmp qword [r15], LAYERS_MOST
        ja .apart
.skip:  dec rdi
        jns .next
        cmp qword [rsp], 0
        je .none
        cmp qword [r14+D_MODE], SPARSE
        je .split
        mov rax, [r15]
        imul rax, [rsp+16]
        mov rcx, [rsp+8]
        imul rcx, LAYERS_EMPTY
        cmp rax, rcx
        jbe .split
.apart: mov eax, -1
        jmp .out
.none:  xor eax, eax
        jmp .out

.split: mov rdi, [r15]
        lea rsi, [r15+16]
.layer: mov rax, r14
        mov r8, [rbp-Q_LINE]
        call empty_like
        mov [rsi], rax
        add rsi, 16
        dec rdi
        jnz .layer
        mov rdi, [r14+D_DEF]
        mov r13, -1
        call .place                     ; first: the places of a sparse one are kept if they are not that
        mov rsi, [r14+D_PTR]
        mov rdi, [r14+D_CAP]
        xor r13d, r13d
        cmp qword [r14+D_MODE], SPARSE
        je .sparse
        mov rdx, r14
        call volume
        mov [rsp+16], rax
.dense: cmp r13, [rsp+16]
        jae .placed
        mov rdi, [rsi+r13*8]
        call .place
        inc r13
        jmp .dense
.sparse:
        mov [rsp+16], rdi
.entry: dec qword [rsp+16]
        js .placed
        mov r13, [rsi]
        dec r13
        js .empty
        cmp qword [r14+D_DEF], 0
        je .write
        call .clear
.write: mov rdi, [rsi+8]
        call .place
.empty: add rsi, 16
        jmp .entry
.placed:
        mov rdi, [r15]                  ; the layers get their roots, and the first one goes where the structure is
        lea rsi, [r15+8]
.root:  mov rax, [rsi]
        test al, 1
        jz .short
        mov r8, [rbp-Q_LINE]
        call big_clone
        mov [rsi], rax
.short: add rsi, 16
        dec rdi
        jnz .root
        mov rdx, r14
        mov rax, [r15+16]
        call exchange
        call rt_free
        mov [r15+16], r14
        mov rax, r15
        call join_layers
        mov rdx, r14
        call places_of
        mov [rdx+D_PAID], r9
        mov eax, 1
.out:   add rsp, 24
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
.end:   ret

.find:                                  ; rax = root -> rcx = its layer, from 0, rax = what it is of the one there
        push rsi
        push rdi
        mov rdi, rax
        xor esi, esi
.same:  cmp rsi, [r15]
        jae .new
        mov rax, rsi
        shl rax, 4
        mov rcx, [r15+rax+8]
        mov eax, ONE
        cmp rcx, rdi
        je .is
        mov rax, rcx                    ; two small ones that are different, below SURE_ROOT, are different roots
        call sure_root
        jnc .search
        mov rax, rdi
        call sure_root
        jc .other
.search:
        mov rax, rdi
        call root_ratio
        test rax, rax
        jnz .is
.other: inc rsi
        jmp .same
.new:   mov rax, rsi
        shl rax, 4
        mov [r15+rax+8], rdi
        inc qword [r15]
        mov eax, ONE
.is:    mov rcx, rsi
        pop rdi
        pop rsi
        ret

.clear:                                 ; r13 = position: 0 in all the layers
        push rsi
        push rdi
        lea rsi, [r15+16]
        mov rdi, [r15]
.zero:  mov rdx, [rsi]
        mov rcx, r13
        xor eax, eax
        mov r8, [rbp-Q_LINE]
        call rt_set_dec
        add rsi, 16
        dec rdi
        jnz .zero
        pop rdi
        pop rsi
        ret

.place:                                 ; rdi = value, r13 = position, or -1 if it is the one of the untouched places
        test rdi, rdi
        jz .written
        push rsi
        push qword [rbx+ATOP]
        xor esi, esi
.each:  mov rax, rdi
        mov rcx, rsi
        call term_of
        push rax
        mov rax, rdx
        call .find
        shl rcx, 4
        mov rdx, [r15+rcx+16]
        cmp rax, ONE
        je .times
        push rdx
        int_operation rt_big_mul, rax, [rsp+8]
        pop rdx
        mov [rsp], rax
.times: pop rax
        mov r8, [rbp-Q_LINE]
        test r13, r13
        js .default
        mov rcx, r13
        call rt_set_dec
        jmp .put
.default:
        call new_default
.put:   mov rcx, [rsp]
        mov [rbx+ATOP], rcx
        inc rsi
        mov rax, rdi
        call count_terms
        cmp rsi, rcx
        jb .each
        add rsp, 8
        pop rsi
.written:
        ret

; rdx = structure with layers, rax = position, r8d = line -> rax = value: what all of them have there
layers_get:
        dec qword [rdx+D_PAID]          ; whoever reads all of it, again and again, does better with it in one piece
        jns .add
        call let_go
        jmp rt_get_dec
.add:   dec_enter
        call place_sum
        call lower_number
        dec_leave

; The same with the frame of dec_enter, and position -1 is the value of the untouched ones
place_sum:
        push rsi
        push rdi
        push r15
        mov rsi, rdx
        mov rdi, rax
        xor ecx, ecx
.count: inc rcx
        mov rdx, [rdx+D_NEXT]
        test rdx, rdx
        jnz .count
        call new_list
.next:  mov rdx, rsi
        mov rax, [rsi+D_DEF]
        cmp rdi, -1
        je .known
        mov rax, rdi
        call rt_get
.known: mov rcx, [rsi+D_DENOM]
        test rcx, rcx
        jz .value
        mov r8, [rbp-Q_LINE]
        call place_value
.value: mov rcx, [rsi+D_ROOT]
        call add_term
        mov rsi, [rsi+D_NEXT]
        test rsi, rsi
        jnz .next
        call list_number
        pop r15
        pop rdi
        pop rsi
        ret

; rdx = structure with layers, r8d = line: it is one again, and each place is worth what it keeps. Keeps rax, rcx, rdx.
unite:
        push rax
        push rcx
        push rdx
        call .united
        pop rdx
        pop rcx
        pop rax
        ret
.united:
        dec_enter
        mov rsi, rdx
.model: cmp qword [rdx+D_MODE], SPARSE  ; if one of them is dense, so will it be
        jne .chosen
        mov rdx, [rdx+D_NEXT]
        test rdx, rdx
        jnz .model
        mov rdx, rsi
.chosen:
        mov rax, rdx
        call empty_like
        mov rdi, rax
        mov rdx, rsi
        mov rax, -1
        call place_sum
        mov rdx, rdi
        mov r8, [rbp-Q_LINE]
        call new_default
        cmp qword [rdi+D_MODE], SPARSE
        je .sparse
        mov rdx, rdi
        call volume
        mov r14, rax
        xor r13d, r13d
.dense: cmp r13, r14
        jae .end
        call .place
        inc r13
        jmp .dense
.sparse:
        mov r15, rsi                    ; the places that any of them has
.layer: xor r14d, r14d
.entry: cmp r14, [r15+D_CAP]
        jae .other
        mov rcx, r14
        shl rcx, 4
        add rcx, [r15+D_PTR]
        mov r13, [rcx]
        inc r14
        dec r13
        js .entry
        call .place
        jmp .entry
.other: mov r15, [r15+D_NEXT]
        test r15, r15
        jnz .layer
.end:   mov rdx, rsi
        mov rax, rdi
        call exchange
        call rt_free
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        dec_leave
.place: mov rdx, rsi
        mov rax, r13
        call place_sum
        mov rdx, rdi
        mov rcx, r13
        mov r8, [rbp-Q_LINE]
        call rt_set_int
        mov rcx, [rbp-Q_TOP]
        mov [rbx+ATOP], rcx
        ret
