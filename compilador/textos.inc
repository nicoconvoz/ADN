; Who owns a text, so that nothing has to be searched for and collected later. The rule is the one of the big numbers
; (grandes.inc), with one difference: a text that is kept twice is not copied, it counts its owners.
;   - the ones written in the source, and si and no, are part of the program: nobody owns them;
;   - what an operation makes lives in the arena, and leaves with it at the end of the turn or of the function;
;   - what a variable, a place of a structure or a word of a map keeps is a block of its own. Before the text go the bytes
;     that fit in it and how many keep it, and the last one that lets it go gives it back.
; Where a text is says which one of the three it is.
X_ROOM   = 16                   ; before the text
X_OWNERS = 8
TEXTS = 62                      ; bit of D_BIGS: the structure keeps texts that have to be let go
SMALL_ROOM = 64                 ; a block up to this size never shrinks. Criterion, not a measurement.

macro if_written to {           ; rax = text. Uses r9-r11.
  lea r9, [table]
  mov r10, rax
  sub r10, r9
  cmp r10, [image_len]          ; from the table to where the variables start
  jb to }
macro if_passing to {           ; the same, if it is in the arena
  mov r9, [rbx+ABASE]
  mov r10, rax
  sub r10, r9
  mov r11, [rbx+ALIMIT]
  sub r11, r9
  cmp r10, r11
  jb to }

; rax = text, r8d = line -> rax = the one to keep, with one more owner. Keeps rcx, rdx, r8d.
text_own:
        if_written .end
        if_passing .new
..owner_1: nop                          ; a lock, if there are rowers (remeros.inc)
        inc qword [rax-X_OWNERS]
.end:   ret
.new:   push rsi
        push rdi
        push rcx
        push rdx
        mov rsi, rax
        mov rcx, [rax]
        call text_new
        pop rdx
        pop rcx
        pop rdi
        pop rsi
        ret

text_new:                               ; rsi = text, rcx = bytes that have to fit -> rax = a block with it. Uses rdi.
        add rcx, 7
        and rcx, -8
        push rcx
        add rcx, X_ROOM + 8
        call take
        pop qword [rax]
        mov qword [rax+X_ROOM-X_OWNERS], 1
        lea rdi, [rax+X_ROOM]
        push rdi
        call text_fill
        pop rax
        ret

text_fill:                              ; rsi = text -> rdi, from the start: it may be moving down. rdi = where it ends
        mov rcx, [rsi]
        add rcx, 7
        shr rcx, 3
        inc rcx
        cmp rcx, 8                      ; criterion: starting a rep costs as much as several of these
        ja .long
.short: mov rax, [rsi]
        mov [rdi], rax
        add rsi, 8
        add rdi, 8
        dec rcx
        jnz .short
        ret
.long:  rep movsq
        ret

text_drop:                              ; rax = text that loses one owner
        if_written .end
..owner_2: nop
        dec qword [rax-X_OWNERS]
        jnz .end
        sub rax, X_ROOM
        jmp free_text
.end:   ret

; rax = text, rdx = address of the block of a variable, r8d = line -> rax = the text, kept there. What comes from the
; arena goes over what there was, if nobody else keeps it: it grows and shrinks like a number.
rt_hold_text:
        if_written .lent
        push rsi
        push rdi
        push r13
        mov r13, rdx
        mov rdi, [rdx]
        mov rsi, rax
        if_passing .copy
..owner_3: nop
        inc qword [rax-X_OWNERS]
        mov rcx, rax
        mov [r13], rcx
.old:   test rdi, rdi
        jz .end
        mov rax, rdi
        call text_drop
.end:   mov rax, rsi
.out:   pop r13
        pop rdi
        pop rsi
        ret
.lent:  mov rcx, [rdx]
        test rcx, rcx
        jz .same
        mov qword [rdx], 0
        push rax
        mov rax, rcx
        call text_drop
        pop rax
.same:  ret
.copy:  mov rcx, [rsi]
        test rdi, rdi
        jz .new
        cmp qword [rdi-X_OWNERS], 1
        jne .new
        mov rax, [rdi-X_ROOM]
        cmp rcx, rax
        ja .short
        cmp rax, SMALL_ROOM
        jbe .over
        shl rcx, 2
        cmp rcx, rax
        ja .over
        shr rcx, 1                      ; twice what is used
        jmp .new
.short: add rax, rax
        cmp rcx, rax
        cmovb rcx, rax
.new:   push rdi
        call text_new
        pop rdi
        mov [r13], rax
        mov rsi, rax
        jmp .old
.over:  push rdi
        call text_fill
        pop rax
        jmp .out

; rax = text that a function returns, rcx = where its part of the arena starts, r8d = line -> rax = a text that outlives
; its variables, and the rest is given back
rt_lower_text:
        if_written .stays
        if_passing .passing
        push rsi
        push rdi
        mov [rbx+ATOP], rcx
        mov rsi, rax
        mov rcx, [rax]
        add rcx, 7
        shr rcx, 3
        call arena_take
        mov rdi, rax
        push rax
        call text_fill
        pop rax
        jmp .out
.passing:
        cmp rax, rcx
        jb .stays                       ; it was there before the function
        push rsi
        push rdi
        mov rsi, rax
        mov rdi, rcx
        push rcx
        call text_fill
        mov [rbx+ATOP], rdi
        pop rax
.out:   pop rdi
        pop rsi
        ret
.stays: mov [rbx+ATOP], rcx
        ret

; Structures with texts. Same arguments as the routine without _text. A structure with only written ones costs nothing more.
rt_append_text:
        cmp qword [rcx+D_MODE], LIST
        jne rt_append
        if_written rt_append
        call text_own
        bts qword [rcx+D_BIGS], TEXTS
        jmp rt_append

rt_grid_text:
        mov qword [rbx+BIG_DEF], 0
        if_written rt_grid.go
        call text_own
        bts qword [rbx+BIG_DEF], TEXTS
        jmp rt_grid.go

rt_set_text:
        cmp qword [rdx+D_BIGS], 0
        jne .owned
        if_written rt_set
.owned: push rax
        push rcx
        push rdx
        mov rax, rcx
        call rt_get
        pop rdx
        pop rcx
        xchg rax, [rsp]                 ; the old one waits on the stack
        cmp rax, [rdx+D_DEF]            ; shared
        je .set
        call text_own
        bts qword [rdx+D_BIGS], TEXTS
.set:   push rdx
        call rt_set
        pop rdx
        pop rax
drop_text:                              ; rax = text that leaves a place of rdx
        test rax, rax                   ; an empty place
        jz .end
        cmp rax, [rdx+D_DEF]
        jne text_drop
.end:   ret

; rax = structure with texts, just copied from another: each one has one more owner. Keeps rax.
own_texts:
        push rsi
        push rdi
        push r13
        push r14
        push rax
        mov rdx, rax
        mov r14, [rdx+D_DEF]
        call each_place
        mov rax, r14
        test rax, rax
        jz .next
        call text_own
.next:  dec rdi
        js .end
        mov rax, [rsi]
        add rsi, r13
        test rax, rax
        jz .next
        cmp rax, r14
        je .next
        call text_own
        jmp .next
.end:   pop rax
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = text, r8d = line -> rax = a new list with its letters, each one a text
rt_letters:
        push rsi rdi r13 r14 r15
        sub rsp, 32                     ; a letter: its length and its bytes; then the list
        mov r15d, r8d
        lea r14, [rax+8]
        mov r13, r14
        add r13, [rax]                  ; where it ends
        mov qword [rsp+16], 0
        lea rdx, [rsp+16]
        call rt_list
.next:  cmp r14, r13
        jae .end
        xor eax, eax
        xor ecx, ecx
        mov rsi, r14
.byte:  movzx edx, byte [rsi]           ; its first byte, and the ones that go on with it: 10xxxxxx
        shl rdx, cl
        or rax, rdx
        add ecx, 8
        inc rsi
        cmp rsi, r13
        jae .whole
        mov dl, [rsi]
        and dl, 0C0h
        cmp dl, 80h
        jne .whole
        cmp ecx, 32
        jb .byte
.whole: mov [rsp+8], rax
        mov rcx, rsi
        sub rcx, r14
        mov [rsp], rcx
        mov r14, rsi
        mov rsi, rsp
        call text_new
        mov rcx, [rsp+16]
        bts qword [rcx+D_BIGS], TEXTS
        mov r8d, r15d
        call rt_append
        jmp .next
.end:   mov rax, [rsp+16]
        add rsp, 32
        pop r15 r14 r13 rdi rsi
        ret
