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
D_DIMS = 64                     ; size of each dimension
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
        jz .end
        cmp qword [rax+D_BIGS], 0
        je .plain
        call free_bigs
.plain:
        push rax
        mov rax, [rax+D_PTR]
        test rax, rax
        jz .own
        call free_text
.own:   pop rax
        call free_text
.end:   ret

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
        mov rcx, [rdi+D_USED]           ; exactly its places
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
        mov eax, 1
        lea rcx, [rsp+32]
.dim:   dec r13
        js .end
        mov r9, [rcx]
        add rcx, 8
        test r9b, 1                     ; a big size is too many places or a negative number
        jnz .big
        sar r9, 2
        test r9, r9
        jle .size
        mov [rdi+D_DIMS+r13*8], r9
        imul rax, r9
        jno .dim
.wide:  fail m_shape
.big:   bt qword [r9-1], 63
        jnc .wide
.size:  fail m_size
.end:   mov [rdi+D_VOL], rax
        pop r13
        pop rdi
        pop rsi
        ret

; rdx = structure, coordinates pushed in order (from 1) -> rax = position (from 0)
rt_key:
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

; rdx = structure of one dimension, rax = place (from 1) -> rax = position (from 0)
rt_key1:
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
        mov [r9], r10
        mov [r9+8], rax
        inc qword [rdx+D_USED]
.end:   ret
.grow:  mov rcx, [rdx+D_CAP]
        add rcx, rcx
        jnz .size
        mov ecx, 2
.size:  push rax
        push r10
        lea rax, [rcx+rcx]
        cmp rax, [rdx+D_VOL]
        jae .dense
        call rehash
        pop r10
        pop rax
        call find_place
        jmp .insert
.dense: call make_dense
        pop r10
        pop rax
        mov r9, [rdx+D_PTR]
        mov [r9+r10*8-8], rax
        ret

.remove:                                ; r9 = its place; the ones behind move up so none is lost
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
        mov rcx, GOLD                   ; r11 = where it wanted to be
        imul r11, rcx
        lea rcx, [rdi+1]
        bsf rcx, rcx
        neg ecx
        shr r11, cl
        mov rcx, r10                    ; its distance from home against its distance from the hole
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
        cmp qword [rax+D_BIGS], 0
        je .plain
        call own_bigs
.plain:
        pop r13
        pop rdi
        pop rsi
        ret

; rdx = structure -> rax = its length (first dimension)
rt_len:
        mov rax, [rdx+D_USED]
        cmp qword [rdx+D_MODE], LIST
        je .end
        mov rax, [rdx+D_DIMS]
.end:   ret

; rdx = structure, rax = which dimension (from 1) -> rax = its size
rt_dim:
        test al, 1
        jnz no_place
        sar rax, 2
        dec rax
        jz rt_len
        cmp rax, [rdx+D_NDIM]
        jae no_place
        mov rax, [rdx+D_DIMS+rax*8]
        ret

; rax = structure of one dimension, ecx = type of its values: shows them separated by a space
rt_show:
        push rsi
        push rdi
        push r13
        push r14
        mov rsi, rax
        mov r14d, ecx
        mov rdx, rax
        call rt_len
        mov rdi, rax
        xor r13d, r13d
.next:  cmp r13, rdi
        jae .end
        test r13, r13
        jz .value
        call rt_space
.value: mov rdx, rsi
        mov rax, r13
        call rt_get
        inc r13
        lea rcx, [.next]
        push rcx
        cmp r14d, 2
        jb rt_int
        je rt_text
        jmp rt_log
.end:   pop r14
        pop r13
        pop rdi
        pop rsi
        ret
