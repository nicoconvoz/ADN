; Lists and grids of the ADN runtime. The rules come from Janax: tables that are born small and double before
; passing half full (razar/lectura/crece.inc), give room back only at a quarter of that (the return stack of
; so/ambientes.inc), and spread their keys with the golden mix (Luma's school).
;
; A structure is a pointer to:
D_PTR  = 0                      ; its places (0 = none yet)
D_CAP  = 8                      ; how many places there are
D_USED = 16                     ; places used: entries of a sparse grid, length of a list
D_MODE = 24
D_DEF  = 32                     ; what an untouched place of a sparse grid is worth
D_VOL  = 40                     ; places of the whole shape
D_NDIM = 48
D_BIGS = 56                     ; big numbers it owns (grandes.inc)
D_DENOM = 64                    ; denominator of all its places (calibre.inc)
D_PAID = 72                     ; places that may be gone over to change it (calibre.inc)
D_ROOT = 80                     ; root that all of it is multiplied by, and the next layer (capas.inc)
D_NEXT = 88
D_DIMS = 96                     ; size of each dimension
;
; A shape has no limit. While its places can be counted in the processor, sizes and positions are plain numbers.
; When they cannot, D_VOL is WIDE and the sizes and the keys are integers like the ones of the language, as long as
; they need to be (grandes.inc): the grid owns their digits. Such a grid never turns dense.
WIDE = -1
;
; Modes. A sparse grid keeps only what differs from D_DEF, as {key, value} with key = position + 1 (0 = empty).
; It turns dense when its table would take as much memory as the whole shape: a table of N places takes 16N bytes
; and the shape 8 bytes a place, so no threshold is chosen by hand.
SPARSE = 0
DENSE  = 1
LIST   = 2

GOLD = 9E3779B97F4A7C15h

; Every routine that can fail receives the source line in r8d.
; Registers: rdx or rcx = structure as noted; rsi, rdi, r13-r15 are kept.

; rcx = bytes -> rax = zeroed memory
take:
        enter_api
        mov [rbx+LINE], r8d
        mov r8, rcx
        mov rcx, [rbx+HHEAP]
        mov edx, 8                      ; zeroed
        call [HeapAlloc]
        jmp took
; rax = block, rcx = new bytes -> rax = the block with that size
resize:
        test rax, rax
        jz take
        enter_api
        mov [rbx+LINE], r8d
        mov r9, rcx
        mov r8, rax
        mov rcx, [rbx+HHEAP]
        mov edx, 8
        call [HeapReAlloc]
took:   leave
        mov r8d, [rbx+LINE]
        test rax, rax
        jz .full
        ret
.full:  fail m_memory

; rax = structure or 0. Gives everything back.
rt_free:
        test rax, rax
        jz rt_freed
        cmp qword [rax+D_BIGS], 0
        je .plain
        call free_bigs
.plain:
        cmp qword [rax+D_VOL], WIDE
        jne .narrow
        call free_shape
.narrow:
        cmp qword [rax+D_MODE], MAP
        jne .other
        call map_clear
.other: cmp qword [rax+D_MODE], STRIP
        je union_rest
        cmp qword [rax+D_ROOT], 0
        je free_both
        push rax
        mov rax, [rax+D_NEXT]
        call rt_free
        mov rax, [rsp]
        mov rax, [rax+D_ROOT]
        test al, 1
        jz .short
        dec rax
        call free_text
.short: pop rax
free_both:                              ; rax = structure: its values and itself
        push rax
        mov rax, [rax+D_PTR]
        test rax, rax
        jz .own
        call free_text
.own:   pop rax
        jmp free_text
rt_freed:
        ret

; rcx = address of a variable, rax = structure that now belongs to it
rt_keep:
        mov rdx, [rcx]
        mov [rcx], rax
        mov rax, rdx
        jmp rt_free

; rdx = address of the variable: an empty list
rt_list:
        push rsi
        mov rsi, rdx
        xor eax, eax
        xchg rax, [rsi]
        push r8
        call rt_free
        pop r8
        mov ecx, D_DIMS + 8
        call take
        mov qword [rax+D_MODE], LIST
        mov qword [rax+D_NDIM], 1
        mov [rsi], rax
        pop rsi
        ret

; rcx = list, rax = value for its end
rt_append:
        cmp qword [rcx+D_MODE], LIST
        jne .fixed
        mov rdx, [rcx+D_USED]
        cmp rdx, [rcx+D_CAP]
        jae .grow
.put:   mov r9, [rcx+D_PTR]
        mov [r9+rdx*8], rax
        inc qword [rcx+D_USED]
        ret
.grow:  push rsi
        push rax
        mov rsi, rcx
        lea rcx, [rdx+rdx]
        mov eax, 2                      ; born with two places
        cmp rcx, rax
        cmovb rcx, rax
        mov [rsi+D_CAP], rcx
        shl rcx, 3
        mov rax, [rsi+D_PTR]
        call resize
        mov [rsi+D_PTR], rax
        mov rcx, rsi
        mov rdx, [rcx+D_USED]
        pop rax
        pop rsi
        jmp .put
.fixed: fail m_fixed

; rcx = list: its last value leaves
rt_drop:
        cmp qword [rcx+D_MODE], LIST
        jne rt_append.fixed
        cmp qword [rcx+D_NEXT], 0
        je .one
        push rcx
        mov rcx, [rcx+D_NEXT]
        call rt_drop
        pop rcx
.one:
        cmp qword [rcx+D_USED], 0
        je .empty
        dec qword [rcx+D_USED]
        cmp qword [rcx+D_BIGS], 0
        je .small
        mov rax, [rcx+D_USED]
        mov rdx, [rcx+D_PTR]
        push rcx
        push r8
        mov rax, [rdx+rax*8]
        mov rdx, rcx
        call drop_value
        pop r8
        pop rcx
.small: mov rax, [rcx+D_USED]
        mov rdx, [rcx+D_CAP]
        cmp rdx, 2
        jbe .end
        shl rax, 2
        cmp rax, rdx
        ja .end
        push rsi                        ; a quarter used: half the room goes back
        mov rsi, rcx
        shr rdx, 1
        mov [rsi+D_CAP], rdx
        lea rcx, [rdx*8]
        mov rax, [rsi+D_PTR]
        call resize
        mov [rsi+D_PTR], rax
        pop rsi
.end:   ret
.empty: fail m_empty

; rdx = address of the variable holding a list, ecx = dimensions, their sizes pushed in order: the list
; becomes a dense grid with that shape
rt_shape:
        push rsi
        push rdi
        push r13
        mov rsi, rdx
        mov r13d, ecx
        mov rdi, [rsi]
        cmp qword [rdi+D_NEXT], 0       ; only this one is going to change
        je .one
        mov rdx, rdi
        call let_go
.one:   mov rcx, [rdi+D_USED]           ; exactly its places
        mov [rdi+D_CAP], rcx
        mov [rdi+D_VOL], rcx
        shl rcx, 3
        mov rax, [rdi+D_PTR]
        call resize
        mov [rdi+D_PTR], rax
        mov qword [rdi+D_MODE], DENSE
        mov rax, rdi
        lea rcx, [r13*8+D_DIMS]
        call resize
        mov [rsi], rax
        mov [rax+D_NDIM], r13
        lea rcx, [rsp+32]               ; three registers kept and the return address
.dim:   dec r13
        js .end
        mov rdx, [rcx]
        mov [rax+D_DIMS+r13*8], rdx
        add rcx, 8
        jmp .dim
.end:   pop r13
        pop rdi
        pop rsi
        ret

; rdx = address of the variable, ecx = dimensions, rax = value of every place, sizes pushed in order
rt_grid_int:
        test al, 1
        jz rt_grid
        call big_clone
        mov qword [rbx+BIG_DEF], 1
        jmp rt_grid.go
rt_grid:
        mov qword [rbx+BIG_DEF], 0
.go:    push rsi
        push rdi
        push r13
        push rax
        mov rsi, rdx
        mov r13d, ecx
        xor eax, eax
        xchg rax, [rsi]
        push r8
        call rt_free
        pop r8
        lea rcx, [r13*8+D_DIMS]
        call take
        mov rdi, rax
        mov [rsi], rax
        pop qword [rdi+D_DEF]
        mov rcx, [rbx+BIG_DEF]
        mov [rdi+D_BIGS], rcx
        mov [rdi+D_NDIM], r13
        lea rcx, [rsp+32]
        call set_shape
        pop r13
        pop rdi
        pop rsi
        ret

; rdi = structure with its D_NDIM, rcx = address of its last size, as integers of the language and with the others
; after it, r8d = line: writes the sizes and D_VOL
set_shape:
        push rsi
        push r13
        mov rsi, rcx
        mov r13, [rdi+D_NDIM]
        mov eax, 1
.dim:   dec r13
        js .end
        mov r9, [rcx]
        add rcx, 8
        test r9b, 1
        jnz .wide
        sar r9, 2
        jle .size
        mov [rdi+D_DIMS+r13*8], r9
        imul rax, r9
        jno .dim
.wide:  mov r13, [rdi+D_NDIM]           ; from the beginning, now as long as they need to be
.long:  dec r13
        js .counted
        mov rax, [rsi]
        add rsi, 8
        test al, 1
        jnz .big
        test rax, rax
        jg .put
.size:  fail m_size
.big:   bt qword [rax-1], SIGN_BIT
        jc .size
        call big_clone
.put:   mov [rdi+D_DIMS+r13*8], rax
        jmp .long
.counted:
        mov rax, WIDE
.end:   mov [rdi+D_VOL], rax
        pop r13
        pop rsi
        ret

; rdx = structure, coordinates pushed in order (from 1) -> rax = position (from 0)
rt_key:
        cmp qword [rdx+D_VOL], WIDE
        je wide_key
        mov r9, [rdx+D_NDIM]
        lea r10, [rsp+r9*8]             ; the first one; the return address is below the last
        xor ecx, ecx
        xor eax, eax
.next:  mov r11, [r10]
        test r11b, 1
        jnz no_place
        sar r11, 2
        dec r11
        imul rax, [rdx+D_DIMS+rcx*8]
        cmp r11, [rdx+D_DIMS+rcx*8]
        jae no_place
        add rax, r11
        sub r10, 8
        inc rcx
        cmp rcx, r9
        jb .next
        ret
no_place:
        fail m_place

; The same with a shape that the processor cannot count. The position is the key, an integer, less 1 as the others.
wide_key:
        push rbp
        mov rbp, rsp
        push rsi rdi r13 r14
        sub rsp, 32
        mov rsi, rdx
        mov r8d, r8d
        mov [rbp-40], r8                ; line
        mov rax, [rbx+ATOP]
        mov [rbp-48], rax
        mov rax, [rdx+D_NDIM]
        lea rdi, [rbp+rax*8+8]          ; the first coordinate
        xor r13d, r13d
        xor r14d, r14d                  ; the position
.next:  mov rax, [rdi]
        test al, 1
        jz .small
        bt qword [rax-1], SIGN_BIT
        jc .out
        jmp .above
.small: test rax, rax
        jle .out
.above: mov rcx, [rsi+D_DIMS+r13*8]
        call int_compare
        jg .out
        mov rax, r14
        mov rcx, [rsi+D_DIMS+r13*8]
        mov r8, [rbp-40]
        call int_mul
        mov rcx, [rdi]
        mov r8, [rbp-40]
        call int_add
        mov ecx, 4                      ; coordinates start from 1
        mov r8, [rbp-40]
        call int_sub
        mov r14, rax
        sub rdi, 8
        inc r13
        cmp r13, [rsi+D_NDIM]
        jb .next
        mov ecx, 4
        mov r8, [rbp-40]
        call int_add
        mov rcx, [rbp-48]
        mov r8, [rbp-40]
        test al, 1
        jnz .long
        mov [rbx+ATOP], rcx
        jmp .end
.long:  call rt_lower                   ; what was used on the way is given back
.end:   dec rax
        lea rsp, [rbp-32]
        pop r14 r13 rdi rsi rbp
        ret
.out:   mov r8, [rbp-40]
        jmp no_place

; rdx = structure of one dimension, rax = place (from 1) -> rax = position (from 0)
rt_key1:
        cmp qword [rdx+D_VOL], WIDE
        jne .counted
        push rax
        call wide_key
        pop rcx
        ret
.counted:
        test al, 1
        jnz no_place
        sar rax, 2
        dec rax
        cmp qword [rdx+D_MODE], LIST
        jne .grid
        cmp rax, [rdx+D_USED]
        jae no_place
        ret
.grid:  cmp rax, [rdx+D_DIMS]
        jae no_place
        ret

; rdx = sparse grid with places, r10 = key -> r9 = its place or the empty one where it would go.
; Zero flag set when it is empty. Uses rcx, r11.
find_place:
        cmp qword [rdx+D_VOL], WIDE
        je find_wide
        mov r9, GOLD
        imul r9, r10
        mov r11, [rdx+D_CAP]
        bsf rcx, r11
        neg ecx
        shr r9, cl                      ; the high bits, as many as the table needs (cl is taken modulo 64)
        dec r11
.look:  mov rcx, r9
        shl rcx, 4
        add rcx, [rdx+D_PTR]
        cmp qword [rcx], 0
        je .end
        cmp [rcx], r10
        je .found
        inc r9
        and r9, r11
        jmp .look
.found: test rcx, rcx                   ; not zero
.end:   mov r9, rcx
        ret

; r10 = key of a wide grid, r11 = places of its table -> r9 = where it wants to be. Uses rcx.
wide_home:
        mov r9, GOLD
        test r10b, 1
        jnz .long
        imul r9, r10
        jmp .end
.long:  push rax
        push rdx
        mov rax, r9
        mov rcx, [r10-1]                ; each digit is mixed with the ones before
        xor r9d, r9d
.digit: xor r9, [r10+rcx*8-1]
        imul r9, rax
        rol r9, 32
        dec rcx
        jnz .digit
        imul r9, rax
        pop rdx
        pop rax
.end:   bsf rcx, r11
        neg ecx
        shr r9, cl
        ret

find_wide:                              ; as find_place, comparing digits
        mov r11, [rdx+D_CAP]
        call wide_home
        dec r11
.look:  mov rcx, r9
        shl rcx, 4
        add rcx, [rdx+D_PTR]
        cmp qword [rcx], 0
        je .end
        cmp [rcx], r10
        je .found
        test r10b, 1
        jz .next
        test byte [rcx], 1
        jz .next
        push rax
        push rcx
        push rsi
        mov rsi, [rcx]
        mov rcx, [r10-1]
        inc rcx                         ; the count too
.digit: mov rax, [r10+rcx*8-9]
        cmp rax, [rsi+rcx*8-9]
        jne .other
        dec rcx
        jnz .digit
.other: pop rsi
        pop rcx
        pop rax
        je .found
.next:  inc r9
        and r9, r11
        jmp .look
.found: test rcx, rcx                   ; not zero
.end:   mov r9, rcx
        ret

; The two in one step for one dimension, then rt_get
rt_get1:
        call rt_key1
; rdx = structure, rax = position -> rax = value
rt_get:
        cmp qword [rdx+D_MODE], SPARSE
        je .sparse
        mov r9, [rdx+D_PTR]
        mov rax, [r9+rax*8]
        ret
.sparse:
        cmp qword [rdx+D_CAP], 0
        je .default
        lea r10, [rax+1]
        call find_place
        je .default
        mov rax, [r9+8]
        ret
.default:
        mov rax, [rdx+D_DEF]
        ret

; rdx = structure, rcx = position, rax = value
rt_set:
        cmp qword [rdx+D_MODE], SPARSE
        je .sparse
        mov r9, [rdx+D_PTR]
        mov [r9+rcx*8], rax
        ret
.sparse:
        lea r10, [rcx+1]
        cmp qword [rdx+D_CAP], 0
        je .absent
        call find_place
        je .absent
        cmp rax, [rdx+D_DEF]
        je .remove
        mov [r9+8], rax
        ret
.absent:
        cmp rax, [rdx+D_DEF]
        je .end                         ; it was already worth that: nothing to keep
        mov rcx, [rdx+D_USED]
        lea rcx, [rcx*2+2]
        cmp rcx, [rdx+D_CAP]            ; one more would pass half: double first
        ja .grow
.insert:
        cmp qword [rdx+D_VOL], WIDE
        jne .key
        test r10b, 1
        jz .key
        push rax                        ; the grid keeps its own copy of a long key
        push r9
        mov rax, r10
        call big_clone
        mov r10, rax
        pop r9
        pop rax
.key:   mov [r9], r10
        mov [r9+8], rax
        inc qword [rdx+D_USED]
.end:   ret
.grow:  mov rcx, [rdx+D_CAP]
        add rcx, rcx
        jnz .size
        mov ecx, 2
.size:  push r8
        push rax
        push r10
        lea rax, [rcx+rcx]
        cmp rax, [rdx+D_VOL]
        jae .dense
        call rehash
        pop r10
        pop rax
        pop r8
        call find_place
        jmp .insert
.dense: call make_dense
        pop r10
        pop rax
        pop r8
        mov r9, [rdx+D_PTR]
        mov [r9+r10*8-8], rax
        ret

.remove:                                ; r9 = its place; the ones behind move up so none is lost
        cmp qword [rdx+D_VOL], WIDE
        jne .move
        mov rax, [r9]
        test al, 1
        jz .move
        push rdx
        push r8
        push r9
        dec rax
        call free_text
        pop r9
        pop r8
        pop rdx
.move:
        push rsi
        push rdi
        mov rsi, [rdx+D_PTR]
        mov rdi, [rdx+D_CAP]
        dec rdi                         ; mask
        sub r9, rsi
        shr r9, 4                       ; r9 = the hole
        mov r10, r9                     ; r10 = the one looked at
.next:  inc r10
        and r10, rdi
        mov rax, r10
        shl rax, 4
        mov r11, [rsi+rax]
        test r11, r11
        jz .hole
        cmp qword [rdx+D_VOL], WIDE     ; r11 = where it wanted to be
        je .wide
        mov rcx, GOLD
        imul r11, rcx
        lea rcx, [rdi+1]
        bsf rcx, rcx
        neg ecx
        shr r11, cl
.home:  mov rcx, r10                    ; its distance from home against its distance from the hole
        sub rcx, r11
        and rcx, rdi
        mov r11, r10
        sub r11, r9
        and r11, rdi
        cmp rcx, r11
        jb .next
        mov rcx, r9
        shl rcx, 4
        mov r11, [rsi+rax]
        mov [rsi+rcx], r11
        mov r11, [rsi+rax+8]
        mov [rsi+rcx+8], r11
        mov r9, r10
        jmp .next
.wide:  push r9
        push r10
        mov r10, r11
        lea r11, [rdi+1]
        call wide_home
        mov r11, r9
        pop r10
        pop r9
        jmp .home
.hole:  shl r9, 4
        mov qword [rsi+r9], 0
        mov qword [rsi+r9+8], 0
        pop rdi
        pop rsi
        dec qword [rdx+D_USED]
        jz .nothing
        mov rcx, [rdx+D_CAP]
        cmp rcx, 2
        jbe .end
        mov rax, [rdx+D_USED]           ; a quarter of the half it can fill: half the places go back
        shl rax, 3
        cmp rax, rcx
        ja .end
        shr rcx, 1
        jmp rehash
.nothing:
        push rdx
        mov rax, [rdx+D_PTR]
        call free_text
        pop rdx
        mov qword [rdx+D_PTR], 0
        mov qword [rdx+D_CAP], 0
        ret

; rdx = sparse grid, rcx = new number of places. Keeps rdx.
rehash:
        push rsi
        push rdi
        push r13
        push r14
        mov r13, rdx
        mov r14, rcx
        shl rcx, 4
        call take
        mov rsi, [r13+D_PTR]
        mov rdi, [r13+D_CAP]
        mov [r13+D_PTR], rax
        mov [r13+D_CAP], r14
        mov r14, rsi
        mov rdx, r13
.next:  dec rdi
        js .end
        mov r10, [rsi]
        test r10, r10
        jz .skip
        call find_place
        mov [r9], r10
        mov rax, [rsi+8]
        mov [r9+8], rax
.skip:  add rsi, 16
        jmp .next
.end:   mov rax, r14
        test rax, rax
        jz .done
        call free_text                  ; a table that grew does not leave its past behind
.done:  mov rdx, r13
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rdx = sparse grid: every place side by side, without keys. Keeps rdx.
make_dense:
        push rsi
        push rdi
        push r13
        push r14
        mov r13, rdx
        mov rcx, [rdx+D_VOL]
        mov rax, rcx
        shr rax, 60
        jnz took.full
        shl rcx, 3
        call take
        mov r14, rax
        mov rdi, rax
        mov rcx, [r13+D_VOL]
        mov rax, [r13+D_DEF]
        test rax, rax
        jz .filled
        rep stosq
.filled:
        mov rsi, [r13+D_PTR]
        mov rcx, [r13+D_CAP]
.next:  dec rcx
        js .end
        mov rax, [rsi]
        test rax, rax
        jz .skip
        mov rdx, [rsi+8]
        mov [r14+rax*8-8], rdx
.skip:  add rsi, 16
        jmp .next
.end:   mov rax, [r13+D_PTR]
        test rax, rax
        jz .done
        call free_text
.done:  mov [r13+D_PTR], r14
        mov rax, [r13+D_VOL]
        mov [r13+D_CAP], rax
        mov qword [r13+D_MODE], DENSE
        mov rdx, r13
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = structure -> rax = another one, equal and independent
rt_copy:
        cmp qword [rax+D_MODE], MAP
        je map_copy
        push rsi
        push rdi
        push r13
        mov r13, rax
        mov rcx, [rax+D_NDIM]
        lea rcx, [rcx*8+D_DIMS]
        push rcx
        call take
        pop rcx
        mov rsi, r13
        mov r13, rax
        mov rdi, rax
        rep movsb
        mov rcx, [r13+D_CAP]
        shl rcx, 3
        jz .end
        cmp qword [r13+D_MODE], SPARSE
        jne .bytes
        add rcx, rcx
.bytes: push rcx
        call take
        pop rcx
        mov rsi, [r13+D_PTR]
        mov [r13+D_PTR], rax
        mov rdi, rax
        shr rcx, 3
        rep movsq
.end:   mov rax, r13
        cmp qword [rax+D_VOL], WIDE
        jne .narrow
        call own_shape
.narrow:
        cmp qword [rax+D_BIGS], 0
        je .plain
        call own_bigs
.plain:
        cmp qword [rax+D_ROOT], 0
        je .last
        mov r13, rax
        mov rax, [r13+D_ROOT]
        test al, 1
        jz .short
        call big_clone
        mov [r13+D_ROOT], rax
.short: mov rax, [r13+D_NEXT]
        test rax, rax
        jz .linked
        call rt_copy
        mov [r13+D_NEXT], rax
.linked:
        mov rax, r13
.last:  pop r13
        pop rdi
        pop rsi
        ret

; rax = wide grid: gives back its sizes and keys. Keeps rax.
free_shape:
        push rsi
        push rdi
        push rax
        lea rsi, [rax+D_DIMS]
        mov rdi, [rax+D_NDIM]
.size:  mov rax, [rsi]
        add rsi, 8
        call .long
        dec rdi
        jnz .size
        mov rax, [rsp]
        mov rsi, [rax+D_PTR]
        mov rdi, [rax+D_CAP]
.key:   dec rdi
        js .end
        mov rax, [rsi]
        add rsi, 16
        call .long
        jmp .key
.end:   pop rax
        pop rdi
        pop rsi
        ret
.long:  test al, 1
        jz .small
        dec rax
        jmp free_text
.small: ret

; rax = wide grid just copied from another, r8d = line: it gets its own sizes and keys. Keeps rax.
own_shape:
        push rsi
        push rdi
        push r13
        mov r13, rax
        call own_sizes
        mov rsi, [r13+D_PTR]
        mov rdi, [r13+D_CAP]
.key:   dec rdi
        js .end
        call own_long
        add rsi, 16
        jmp .key
.end:   mov rax, r13
        pop r13
        pop rdi
        pop rsi
        ret
own_sizes:                              ; rax = the grid
        push rsi
        push rdi
        lea rsi, [rax+D_DIMS]
        mov rdi, [rax+D_NDIM]
.size:  call own_long
        add rsi, 8
        dec rdi
        jnz .size
        pop rdi
        pop rsi
        ret
own_long:                               ; rsi = where the integer is
        mov rax, [rsi]
        test al, 1
        jz .end
        call big_clone
        mov [rsi], rax
.end:   ret

; rdx = structure -> rax = its length (first dimension), an integer of the language
rt_size:
        mov rax, [rdx+D_USED]
        cmp qword [rdx+D_MODE], LIST    ; a map measures its relations, and a union its pieces
        jae rt_dim.plain
        xor eax, eax
; rdx = structure, rax = which dimension (from 0) -> rax = its size, an integer of the language
size_of:
        mov rax, [rdx+D_DIMS+rax*8]
        cmp qword [rdx+D_VOL], WIDE
        jne rt_dim.plain
        ret

; rdx = structure, rax = which dimension (from 1) -> rax = its size
rt_dim:
        test al, 1
        jnz no_place
        sar rax, 2
        dec rax
        jz rt_size
        cmp rax, [rdx+D_NDIM]
        jae no_place
        jmp size_of
.plain: shl rax, 2
        ret

; rax = structure, ecx = type of its values: shows them separated by a space, each row in its line and an empty line
; between matrices
rt_show:
        cmp qword [rax+D_MODE], MAP
        je map_show
        cmp qword [rax+D_MODE], STRIP
        je union_show
        push rsi
        push rdi
        push r13
        push r14
        mov rsi, rax
        mov r14d, ecx
        mov rdx, rax
        call volume
        mov rdi, rax
        xor r13d, r13d
        push qword [rbx+ATOP]
.next:  mov rcx, [rsp]                  ; what the one before needed
        mov [rbx+ATOP], rcx
        cmp r13, rdi
        jae .end
        test r13, r13
        jz .value
        mov rax, r13
        mov rcx, [rsi+D_NDIM]
.rows:  dec rcx
        jz .apart
        mov r9, [rsi+D_DIMS+rcx*8]
        cmp qword [rsi+D_VOL], WIDE
        jne .size
        test r9b, 1
        jnz .apart                      ; that row never ends
        shr r9, 2
.size:  xor edx, edx
        div r9
        test rdx, rdx
        jnz .apart
        push rax
        push rcx
        lea rdx, [m_newline]
        mov ecx, 1
        call rt_write
        pop rcx
        pop rax
        jmp .rows
.apart: inc rcx                         ; no row ended
        cmp rcx, [rsi+D_NDIM]
        jne .value
        call rt_space
.value: mov rdx, rsi
        mov rax, r13
        cmp qword [rsi+D_VOL], WIDE
        jne .place
        lea rax, [rax*4+3]              ; the key as an integer, less 1
.place: call rt_get_dec
        inc r13
        lea rcx, [.next]
        push rcx
        cmp r14d, 2
        jb rt_int
        je rt_text
        jmp rt_log
.end:   pop rcx
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret
