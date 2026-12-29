; ADN compiler for Windows x86-64, written by hand in FASM.
; Usage: adn <program.adn> [program.exe]
;
; One pass over the source, straight to machine code: no assembler or linker is involved. The program it
; writes is base.bin (runtime, copied as it is) + generated code + texts + zeroed variables.
;
; What keeps it simple and safe:
;  - A function can only call functions that are already finished, so there is no recursion. Hence each
;    function is active at most once, and every variable has one fixed slot: no stack frames.
;  - Each push in the generated code is pending at most once, so counting them bounds the stack exactly.
;  - Tables are sized from the length of the source (every entry needs some source bytes), not by hand.
;
; While compiling: rsi = next source byte, rdi = next byte of generated code.
; Expression parsers return the type of the value in eax; the generated code leaves the value in rax.

format PE64 console
entry start
stack 4000000h, 10000h

T_INT  = 1
T_TX   = 2
T_LOG  = 3
T_VOID = 4                      ; function that returns nothing; 0 = no TAG seen yet
T_DEC  = 5                      ; decimales_compilador.inc
FRACTION = 62                   ; as in grandes.inc

; Tokens
K_EOF = 0
K_NUM = 1
K_STR = 2
K_NAME = 3
K_OPEN = 4
K_CLOSE = 5
K_COMMA = 6
K_YESNO = 7
K_CMP = 8                       ; value = x86 condition code
K_DECIMAL = 9                   ; a number with a point
K_WORD = 16                     ; first word of the language

CC_E  = 4
CC_NE = 5

; Variable entry
V_NAME = 0
V_LEN  = 8
V_TYPE = 12
V_SLOT = 16                     ; offset from rbx
V_CONST = 20
V_REG = 24                      ; register it lives in, or 0
V_ORDER = 28                    ; order of birth in its function
V_VALUE = 32                    ; number of its value (see espejo.inc), good only in V_EPOCH
V_EPOCH = 40
V_MAG = 48                      ; largest size it can have (see puerta.inc)
V_ACC = 56
V_SIZE = 64
V_LENT = 2                      ; in V_CONST: a structure that belongs to the caller
; Function entry
F_NAME = 0
F_LEN  = 8
F_RET  = 12
F_CODE = 16                     ; offset in the generated code
F_ARGS = 20                     ; first entry in the argument table (type dword, slot dword)
F_NARGS = 24
F_NOISY = 28                    ; 1 = it shows, asks, greets... (cortes.inc)
F_SIZE = 32

include 'base.inc'

section '.text' code readable executable

; Fails with a message unless cond holds
macro require cond, text { local .ok
  j#cond .ok
  lea rdx, [text]
  jmp compile_error
  .ok: }
macro emit [b] { forward
  mov byte [rdi], b
  inc rdi }
macro emit_d value { mov dword [rdi], value
  add rdi, 4 }
macro put [b] { common local .text, .past
  jmp .past
.text db b, 0
.past:
  lea rdx, [.text]
  call put_z }
macro runtime name { mov ecx, name
  call emit_runtime }

start:
        sub rsp, 88
        lea rax, [rsp-4000000h+20000h]
        mov [stack_limit], rax
        call [GetConsoleOutputCP]
        mov [old_cp], eax
        mov ecx, 65001
        call [SetConsoleOutputCP]
        mov ecx, -11
        call [GetStdHandle]
        mov [out_handle], rax
        call [GetCommandLineW]
        mov rcx, rax
        lea rdx, [argc]
        call [CommandLineToArgvW]
        mov rbx, rax
        cmp [argc], 2
        jae .args
        lea rdx, [t_usage]
        jmp plain_error
.args:  mov rcx, [rbx+8]
        mov [in_name], rcx
        cmp [argc], 3
        jb .derive
        mov rax, [rbx+16]
        mov [out_name], rax
        jmp .names
.derive:                                ; program.adn -> program.exe
        mov rsi, rcx
        xor ecx, ecx
.len:   cmp word [rsi+rcx*2], 0
        je .has_len
        inc rcx
        jmp .len
.has_len:
        mov rbx, rcx
        lea rcx, [rcx*2+16]
        call reserve
        mov [out_name], rax
        mov rdi, rax
        mov rcx, rbx
        rep movsw
        cmp rbx, 4
        jb .append
        mov rax, 6E00640061002Eh        ; ".adn" in UTF-16
        cmp [rdi-8], rax
        jne .append
        sub rdi, 8
.append:
        mov rax, 6500780065002Eh        ; ".exe"
        mov [rdi], rax
.names: mov rcx, [in_name]
        mov edx, 80000000h
        mov r8d, 1
        xor r9d, r9d
        mov qword [rsp+32], 3
        mov qword [rsp+40], 0
        mov qword [rsp+48], 0
        call [CreateFileW]
        lea rdx, [t_no_file]
        cmp rax, -1
        je plain_error
        mov rbx, rax
        mov rcx, rax
        lea rdx, [src_len]
        call [GetFileSizeEx]
        mov rcx, [src_len]
        lea rdx, [t_too_big]
        cmp rcx, 800000h                ; 8 MB: generated code stays inside 32-bit displacements
        ja plain_error
        add rcx, 16                     ; trailing zeros mark the end
        call reserve
        mov [src], rax
        mov rcx, rbx
        mov rdx, rax
        mov r8, [src_len]
        lea r9, [moved]
        mov qword [rsp+32], 0
        call [ReadFile]
        mov eax, [moved]
        lea rdx, [t_no_file]
        cmp rax, [src_len]
        jne plain_error
        mov rcx, rbx
        call [CloseHandle]

        call conceive
        call expand_loops
        call card_prepare
        call cut_prepare
        push [src_len]
        mov rax, [cut_room]
        mov [src_len], rax

        ; Tables: a variable, function or call needs at least 4 source bytes
        mov rcx, [src_len]
        shl rcx, 4
        add rcx, V_SIZE*2
        call reserve
        mov [vars], rax
        mov rcx, [src_len]
        lea rcx, [rcx*8+F_SIZE*2]
        call reserve
        mov [funcs], rax
        mov rcx, [src_len]
        lea rcx, [rcx*8+64]
        call reserve
        mov [args], rax
        mov rcx, [src_len]
        lea rcx, [rcx*8+64]
        call reserve
        mov [refs], rax
        mov rcx, [src_len]
        lea rcx, [rcx*8+64]
        call reserve
        mov [writes], rax
        mov rcx, [src_len]
        shl rcx, 4
        add rcx, 64
        add rcx, [card_bytes]
        call reserve
        mov [texts], rax
        mov [texts_len], 8              ; the empty text is always at offset 0
        call card_store
        mov rcx, [src_len]
        shl rcx, 7
        add rcx, 1000h
        mov [code_cap], rcx
        call reserve
        mov [code], rax
        mov eax, dword [base+B_STATE]
        mov [next_slot], eax

        mov rcx, [src_len]
        lea rcx, [rcx*8+64]
        call reserve
        mov [counts], rax
        mov ecx, 64
        call reserve_table
        mov [entries], rax
        mov ecx, 16
        call reserve_table
        mov [journal], rax
        mov ecx, 64
        call reserve_table
        mov [sites], rax
        mov ecx, 8
        call reserve_table
        mov [records], rax
        mov ecx, 4
        call reserve_table
        mov [gates], rax
        mov ecx, 4
        call reserve_table
        mov [accs], rax
        mov ecx, 1
        call reserve_table
        mov [kinds], rax
        mov ecx, 32
        call reserve_table
        mov [walks], rax
        mov ecx, 8
        call reserve_table
        mov [wants], rax
        mov ecx, 4
        call reserve_table
        mov [regs], rax
        mov ecx, 32
        call reserve_table
        mov [uses], rax

        pop [src_len]

        ; First look: checks the words and counts the functions; the last one is the main program
        call rewind
.look:  cmp [tok], K_EOF
        je .looked
        cmp [tok], K_M
        jne .skip
        inc [total_funcs]
.skip:  call next_token
        jmp .look
.looked:
        lea rdx, [t_empty]
        cmp [total_funcs], 0
        je plain_error
        call rewind
        mov rdi, [code]
.func:  cmp [tok], K_M
        require e, t_need_m
        call function
        mov eax, [nfuncs]
        cmp eax, [total_funcs]
        jb .func
        cmp [tok], K_EOF
        require e, t_extra
        call write_program
        call tell_birth
        xor ecx, ecx
        jmp quit

rewind: mov rsi, [src]
        mov [line], 1
        mov eax, [rsi]
        and eax, 0FFFFFFh
        cmp eax, 0BFBBEFh               ; UTF-8 mark
        jne next_token
        add rsi, 3
        jmp next_token

; rcx = bytes -> rax = zeroed memory. Pages are only taken from the machine when touched.
reserve:
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 32
        mov rdx, rcx
        xor ecx, ecx
        mov r8d, 3000h
        mov r9d, 4
        call [VirtualAlloc]
        leave
        test rax, rax
        lea rdx, [t_memory]
        jz plain_error
        ret

quit:   and rsp, -16                    ; ecx = exit code
        sub rsp, 32
        mov ebx, ecx
        mov ecx, [old_cp]
        test ecx, ecx
        jz .out
        call [SetConsoleOutputCP]
.out:   mov ecx, ebx
        call [ExitProcess]

; ---------------------------------------------------------------- messages

print:                                  ; rdx = bytes, r8 = count
        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 48
        mov rcx, [out_handle]
        lea r9, [moved]
        mov qword [rsp+32], 0
        call [WriteFile]
        leave
        ret

print_z:                                ; rdx = zero-terminated text
        xor r8d, r8d
.len:   cmp byte [rdx+r8], 0
        je print
        inc r8
        jmp .len

print_num:                              ; eax
        lea r8, [digits_end]
        mov r9, r8
        mov ecx, 10
.next:  xor edx, edx
        div ecx
        add dl, '0'
        dec r9
        mov [r9], dl
        test eax, eax
        jnz .next
        mov rdx, r9
        sub r8, r9
        jmp print

plain_error:                            ; rdx = text
        and rsp, -16
        call print_z
        lea rdx, [t_newline]
        call print_z
        mov ecx, 1
        jmp quit

compile_error:                          ; rdx = text; points at the current token
        mov eax, [tok_line]
error_at:                               ; eax = line
        and rsp, -16
        mov rbx, rdx
        mov r12d, eax
        lea rdx, [t_line]
        call print_z
        mov eax, r12d
        call print_num
        lea rdx, [t_colon]
        call print_z
        mov rdx, rbx
        call print_z
        cmp [tok_len], 0
        je .end
        lea rdx, [t_near]
        call print_z
        mov rdx, [tok_ptr]
        mov r8d, [tok_len]
        call print
        lea rdx, [t_near_end]
        call print_z
.end:   lea rdx, [t_newline]
        call print_z
        mov ecx, 1
        jmp quit

; ---------------------------------------------------------------- words

; Reads the next token. Preserves eax.
next_token:
        push rax
        mov eax, [tok_line]
        mov [prev_line], eax
.space: movzx eax, byte [rsi]
        cmp al, ' '
        je .blank
        cmp al, 9
        je .blank
        cmp al, 13
        je .blank
        cmp al, 10
        je .newline
        cmp al, 2
        je .given
        cmp al, '#'
        jne .word
.comment:
        inc rsi
        mov al, [rsi]
        cmp al, 10
        je .space
        test al, al
        jnz .comment
        jmp .space
.given: cmp [nested], 0                 ; the line, see nidos.inc
        je .word
        xor ecx, ecx
.given_digit:
        inc rsi
        movzx eax, byte [rsi]
        sub eax, '0'
        jb .given_end
        imul ecx, ecx, 10
        add ecx, eax
        jmp .given_digit
.given_end:
        mov [line], ecx
        jmp .space
.newline:
        inc [line]
.blank: inc rsi
        jmp .space

.word:  mov [tok_ptr], rsi
        mov ecx, [line]
        mov [tok_line], ecx
        mov [tok_len], 1
        test al, al
        jz .zero
        cmp al, '('
        je .open
        cmp al, ')'
        je .close
        cmp al, ','
        je .comma
        cmp al, '"'
        je .string
        cmp al, '-'
        je .minus
        cmp al, '0'
        jb .strange
        cmp al, '9'
        jbe .number
        cmp al, 'A'
        jb .strange
        cmp al, 'Z'
        jbe .upper
        cmp al, '_'
        je .name
        cmp al, 'a'
        jb .strange
        cmp al, 'z'
        jbe .name
        cmp al, 128
        jae .name
.strange:
        cmp al, 1                       ; a name of nidos.inc
        jne .unknown_sign
        cmp [nested], 0
        jne .name
.unknown_sign:
        cmp al, 3                       ; atajos.inc: the zero of the variable that follows
        jne .not_ours
        cmp [nested], 0
        je .not_ours
        mov [tok], K_NOUGHT
        inc rsi
        pop rax
        ret
.not_ours:                              ; and two more: how many times, and whether what follows is an integer
        cmp [nested], 0
        je .not_known
        mov [tok], K_TIMES
        cmp al, 4
        je .one
        mov [tok], K_WHOLE
        cmp al, 5
        je .one
        mov [tok], K_TAKEN              ; cortes.inc: whether somebody took the last part, and whether there is nothing new
        cmp al, 6
        je .one
        mov [tok], K_CALM
        cmp al, 7
        je .one
.not_known:
        lea rdx, [t_strange]
        jmp compile_error
.zero:  mov [tok_len], 0
        mov rax, rsi
        sub rax, [src]
        cmp rax, [src_len]
        jb .strange
        mov [tok], K_EOF
        pop rax
        ret
.open:  mov [tok], K_OPEN
        jmp .one
.close: mov [tok], K_CLOSE
        jmp .one
.comma: mov [tok], K_COMMA
.one:   inc rsi
        pop rax
        ret

.minus: movzx eax, byte [rsi+1]
        sub eax, '0'
        cmp eax, 9
        ja .strange
        inc rsi
        mov r9d, 1
        jmp .digits
.number:
        xor r9d, r9d
.digits:
        xor eax, eax                    ; as negative, so the minimum fits
        xor r8d, r8d                    ; 1 = longer than the processor
.digit: movzx ecx, byte [rsi]
        sub ecx, '0'
        cmp ecx, 9
        ja .number_end
        inc rsi
        test r8d, r8d
        jnz .digit
        imul rax, rax, 10
        jo .huge
        sub rax, rcx
        jno .digit
.huge:  inc r8d
        jmp .digit
.number_end:
        cmp byte [rsi], '.'
        je .decimal
        test r8d, r8d
        jnz .number_ready
        test r9d, r9d
        jnz .number_fits
        neg rax
        jo .long_one
.number_fits:
        mov rcx, rax                    ; two bits say what kind of number it is
        shl rcx, 2
        sar rcx, 2
        cmp rcx, rax
        je .number_ready
.long_one:
        inc r8d
.number_ready:
        mov [tok_big], r8d
        mov [tok_val], rax
        mov [tok], K_NUM
        jmp .measure
.decimal:
        call lex_decimal
        lea rdx, [t_point]
        jnz .number_error
        mov [tok], K_DECIMAL
        jmp .measure
.number_error:
        mov rax, rsi
        sub rax, [tok_ptr]
        mov [tok_len], eax
        jmp compile_error

.string:
        inc rsi
.char:  mov al, [rsi]
        lea rdx, [t_open_text]
        cmp al, 10
        je compile_error
        test al, al
        jz compile_error
        inc rsi
        cmp al, '"'
        jne .char
        mov [tok], K_STR
        jmp .measure

.name:  inc rsi
        mov al, [rsi]
        cmp al, 128
        jae .name
        cmp al, '_'
        je .name
        cmp al, '0'
        jb .name_end
        cmp al, '9'
        jbe .name
        cmp al, 'a'
        jb .name_end
        cmp al, 'z'
        jbe .name
.name_end:
        mov [tok], K_NAME
        mov rax, rsi
        sub rax, [tok_ptr]
        cmp eax, 2
        jne .measure
        mov rax, [tok_ptr]
        movzx eax, word [rax]
        mov [tok_val], 0
        cmp eax, 'no'
        je .yesno
        inc [tok_val]
        cmp eax, 'si'
        jne .measure
.yesno: mov [tok], K_YESNO
.measure:
        mov rax, rsi
        sub rax, [tok_ptr]
        mov [tok_len], eax
        pop rax
        ret

.upper: xor r8d, r8d                    ; the word, packed in 8 bytes
        xor ecx, ecx
.letter:
        movzx eax, byte [rsi]
        cmp al, 'A'
        jb .upper_end
        cmp al, 'Z'
        ja .upper_end
        cmp ecx, 64
        jae .long
        shl rax, cl
        or r8, rax
.long:  add ecx, 8
        inc rsi
        jmp .letter
.upper_end:
        cmp ecx, 64
        ja .unknown
        cmp r8, 'F'
        je .roman
        cmp r8, 'H'
        je .compare
        lea r9, [words]
.find:  mov rax, [r9]
        test rax, rax
        jz .unknown
        cmp rax, r8
        je .found
        add r9, 16
        jmp .find
.found: mov eax, [r9+8]
        mov [tok], eax
        lea rdx, [t_pending]
        cmp eax, K_PENDING
        je .word_error
        lea rdx, [t_fin]
        cmp eax, K_FIN
        je .word_error
        cmp eax, K_FW
        jne .measure
        mov [tok], K_F
        mov [tok_val], MAP_DIMS
        jmp .measure
.unknown:
        lea rdx, [t_unknown]
        cmp r8b, 'F'
        je .roman
.word_error:
        mov rax, rsi
        sub rax, [tok_ptr]
        mov [tok_len], eax
        jmp compile_error
.roman: xor eax, eax                    ; F alone is one dimension
        mov rcx, [tok_ptr]
        inc rcx
        cmp rcx, rsi
        jne .numeral
        inc eax
        jmp .dimensions
.numeral:                               ; adds each letter, and takes it back twice if a larger one follows
        xor r10d, r10d                  ; previous letter
.roman_next:
        cmp rcx, rsi
        jae .written
        lea r9, [roman]
.roman_find:
        cmp byte [r9], 0
        je .word_error
        movzx r11d, byte [rcx]          ; alone: the pairs (IV, IX...) are only for writing
        cmp r11w, [r9]
        je .roman_found
        add r9, 8
        jmp .roman_find
.roman_found:
        mov r11d, [r9+4]
        add eax, r11d
        cmp r11d, r10d
        jbe .roman_kept
        sub eax, r10d
        sub eax, r10d
.roman_kept:
        mov r10d, r11d
        inc rcx
        jmp .roman_next
.written:                               ; written again properly, it has to come out the same
        cmp eax, 100000h                ; the dimensions share a dword with the type
        jae .word_error
        lea r9, [roman]
        mov rcx, [tok_ptr]
        inc rcx
        mov r10d, eax
.again: test r10d, r10d
        jz .compare_length
        cmp r10d, [r9+4]
        jae .symbol
        add r9, 8
        jmp .again
.symbol:
        sub r10d, [r9+4]
        mov r11b, [r9]
        cmp r11b, [rcx]
        jne .misspelled
        inc rcx
        mov r11b, [r9+1]
        test r11b, r11b
        jz .again
        cmp r11b, [rcx]
        jne .misspelled
        inc rcx
        jmp .again
.compare_length:
        cmp rcx, rsi
        jne .misspelled
.dimensions:
        mov [tok_val], rax
        mov [tok], K_F
        jmp .measure
.misspelled:                            ; the message says how it goes
        cmp eax, 4000
        lea rdx, [t_roman]
        jae .word_error
        lea rcx, [t_roman_right]
        lea r9, [roman]
.spell: test eax, eax
        jz .spelled
        cmp eax, [r9+4]
        jae .letters
        add r9, 8
        jmp .spell
.letters:
        sub eax, [r9+4]
        mov r11b, [r9]
        mov [rcx], r11b
        inc rcx
        mov r11b, [r9+1]
        test r11b, r11b
        jz .spell
        mov [rcx], r11b
        inc rcx
        jmp .spell
.spelled:
        mov byte [rcx], 0
        jmp .word_error
.compare:
        movzx eax, word [rsi]
        lea r9, [comparisons]
.cmp_find:
        cmp word [r9], 0
        je .cmp_one
        cmp [r9], ax
        je .cmp_two
        add r9, 4
        jmp .cmp_find
.cmp_two:
        movzx eax, word [r9+2]
        add rsi, 2
        jmp .cmp_done
.cmp_one:
        lea rdx, [t_unknown]
        cmp al, '<'
        mov ecx, 0Ch
        je .cmp_single
        cmp al, '>'
        mov ecx, 0Fh
        jne .word_error
.cmp_single:
        mov eax, ecx
        inc rsi
.cmp_done:
        mov [tok_val], rax
        mov [tok], K_CMP
        jmp .measure

; Requires the sentence end A. The mistake belongs to the line of the word before it.
sentence_end:
        cmp [tok], K_A
        je next_token
        mov eax, [prev_line]
        lea rdx, [t_need_a]
        jmp error_at

; ---------------------------------------------------------------- emission

; Fixes rel32 fields. ecx = head of a chain of fields; each holds the offset after the previous one.
patch:  push rax
        mov r8, [code]
.next:  test ecx, ecx
        jz .end
        lea rdx, [r8+rcx]
        mov ecx, [rdx-4]
        mov rax, rdi
        sub rax, rdx
        mov [rdx-4], eax
        jmp .next
.end:   mov [cmp_end], 0                ; someone can arrive here: the last comparison is not the only way in
        mov [flags_end], 0
        call forget
        pop rax
        ret

; Emits a rel32 field linked to chain ecx; ecx = new head
emit_link:
        mov [rdi], ecx
        add rdi, 4
        mov rcx, rdi
        sub rcx, [code]
        ret

emit_jump:                              ; ecx = chain
        emit 0E9h
        jmp emit_link

; Jump taken when the condition just computed is "no". ecx = chain. Uses the comparison directly if it can.
emit_jump_no:
        cmp [cmp_end], rdi
        jne .value
        sub rdi, 6
        mov al, [rdi+1]
        and al, 0Fh
        xor al, 1
        or al, 80h
        mov byte [rdi], 0Fh
        mov [rdi+1], al
        add rdi, 2
        mov [cmp_end], 0
        mov [load_end], 0
        jmp emit_link
.value: emit 85h, 0C0h, 0Fh, 84h        ; test eax,eax / jz
        jmp emit_link

emit_jump_yes:                          ; the opposite one, without chain
        xor ecx, ecx
        cmp [cmp_end], rdi
        jne .value
        call emit_jump_no
        xor byte [rdi-5], 1
        ret
.value: emit 85h, 0C0h, 0Fh, 85h        ; test eax,eax / jnz
        jmp emit_link

; ecx = routine: counts the ones that do something that others can see, or that depend on when they are called
is_noisy:
        lea rax, [noisy_routines-2]
.next:  add rax, 2
        cmp word [rax], 0
        je .end
        cmp cx, [rax]
        jne .next
        inc [noise]
.end:   ret

emit_runtime:                           ; ecx = position in the table of base.bin
        push rax
        call is_noisy
        cmp [bounding], 0
        je .known
        cmp ecx, B_DIV                  ; the rest may bring or take integers of any size
        je .known
        cmp ecx, B_REM
        je .known
        cmp ecx, B_TEXT_EQ
        je .known
        cmp ecx, B_EXIT
        je .known
        mov [never], 1
.known:
        lea rax, [base]
        mov eax, [rax+rcx]              ; address of the routine
        sub eax, 1000h + BASE_SIZE
        mov rcx, rdi                    ; minus the address after the call
        sub rcx, [code]
        add ecx, 5
        sub eax, ecx
        emit 0E8h
        emit_d eax
        pop rax
        ret

emit_line:                              ; mov r8d, line (ecx)
        emit 41h, 0B8h
        emit_d ecx
        ret

emit_push:
        emit 50h
        inc [pushes]
        ret

; Loads remember themselves so a simple right operand can go straight to rcx.
; load_kind: 0 = variable, 1 = number, 2 = text, 3 = variable in a register; load_val = offset, number or register
emit_load:                              ; ecx = kind, rdx = value
        mov [load_start], rdi
        mov [load_kind], ecx
        mov [load_val], rdx
        xor r8d, r8d
        call load_bytes
        mov [load_end], rdi
        ret

load_bytes:                             ; r8b = 0 for rax, 1 for rcx
        cmp ecx, 1
        je .number
        cmp ecx, 3
        je .register
        ja .none
        cmp ecx, 2
        je .text
        emit 48h, 8Bh                   ; mov reg,[rbx+d32]
        shl r8b, 3
        or r8b, 83h
        emit r8b
        emit_d edx
        ret
.none:  ret
.register:
        mov eax, edx                    ; mov rax or rcx, reg
        shr eax, 3
        shl eax, 2
        or al, 48h
        and dl, 7
        shl dl, 3
        or dl, r8b
        or dl, 0C0h
        emit al, 89h, dl
        ret
.text:  emit 49h, 8Dh                   ; lea reg,[r12+d32]
        shl r8b, 3
        or r8b, 84h
        emit r8b
        emit 24h
        emit_d edx
        ret
.number:
        movsxd rax, edx
        cmp rax, rdx
        jne .wide
        emit 48h, 0C7h                  ; mov reg, signed imm32
        or r8b, 0C0h
        emit r8b
        emit_d edx
        ret
.wide:  emit 48h                        ; mov reg, imm64
        or r8b, 0B8h
        emit r8b
        mov [rdi], rdx
        add rdi, 8
        ret

; After the right operand: left in rax, right wherever [right_kind] says. rcx = position after the push of the
; left one. Preserves eax.
join_operands:
        push rax
        cmp [load_start], rcx
        jne .stack
        cmp [load_end], rdi
        jne .stack
        lea rdi, [rcx-1]                ; the left operand never left rax
        dec [pushes]
        mov ecx, [load_kind]
        mov rdx, [load_val]
        mov [right_kind], ecx
        mov [right_val], rdx
        cmp ecx, 2
        je .far
        cmp ecx, 1
        jne .end
        movsxd rax, edx
        cmp rax, rdx
        je .end
.far:   call right_to_rcx
        jmp .end
.stack: emit 48h, 89h, 0C1h, 58h        ; mov rcx,rax / pop rax
        mov [right_kind], 4
.end:   mov [load_end], 0
        mov [cmp_end], 0
        pop rax
        ret

; Copies the text in rdx, r8d bytes, to the program -> edx = its offset
add_text:
        push rsi
        push rdi
        mov rsi, rdx
        mov ecx, r8d
        mov rdi, [texts]
        mov edx, [texts_len]
        add rdi, rdx
        mov [rdi], rcx
        add rdi, 8
        lea eax, [rdx+rcx+15]
        and eax, -8
        mov [texts_len], eax
        rep movsb
        pop rdi
        pop rsi
        ret

include 'decimales_compilador.inc'
include 'espejo.inc'
include 'enteros.inc'
include 'relacion.inc'
include 'puerta.inc'
include 'nidos.inc'
include 'atajos.inc'
include 'restos.inc'

; ---------------------------------------------------------------- expressions

; or < and < not < comparison < union < sum < product < sign < value

expression:
        cmp rsp, [stack_limit]
        require a, t_deep
        call and_level
.more:  cmp [tok], K_NQ
        jne .end
        call is_set
        je .sets
        cmp eax, T_LOG
        require e, t_need_log
        call next_token
        emit 85h, 0C0h, 0Fh, 85h        ; already "si": skip the rest
        xor ecx, ecx
        call emit_link
        push rcx
        call and_level
        cmp eax, T_LOG
        require e, t_need_log
        pop rcx
        call patch
        mov [value_now], 0
        jmp .more
.end:   ret
.sets:  call set_left
        call and_level
        mov ecx, 7                      ; all the regions
        call set_right
        jmp .more

and_level:
        call not_level
.more:  cmp [tok], K_C
        jne .last
        call is_set
        je .sets
        cmp eax, T_LOG
        require e, t_need_log
        call next_token
        emit 85h, 0C0h, 0Fh, 84h        ; already "no": skip the rest
        xor ecx, ecx
        call emit_link
        push rcx
        call not_level
        cmp eax, T_LOG
        require e, t_need_log
        pop rcx
        call patch
        mov [value_now], 0
        jmp .more
.sets:  call set_left
        call not_level
        xor ecx, ecx
        call set_right
        jmp .more
.last:  test eax, ALL_BUT
        jz .end
        call is_set
        require ne, t_rest
.end:   ret

not_level:
        cmp [tok], K_P
        jne comparison
        cmp rsp, [stack_limit]
        require a, t_deep
        call next_token
        call not_level
        call is_set
        je .set
        cmp eax, T_LOG
        require e, t_need_log
        cmp [cmp_end], rdi
        jne .value
        xor byte [rdi-5], 1             ; the opposite comparison
        ret
.value: mov [value_now], 0
        emit 83h, 0F0h, 01h             ; xor eax,1
        ret
.set:   xor eax, ALL_BUT
        ret

comparison:
        push rdi
        call union
        mov rcx, [tok_val]
        cmp [tok], K_CMP
        je .have
        mov ecx, CC_NE
        cmp [tok], K_P
        je .have
        add rsp, 8
        ret
.have:  cmp eax, T_UNION
        jne .noted
        movzx edx, [owned]
        shl edx, 16
        or ecx, edx
.noted: push rcx
        push rax
        call next_token
        call emit_push
        push rdi
        call union
        pop rcx
        call join_operands
        pop rdx
        pop r8
        cmp eax, T_UNION
        je .union
        cmp edx, T_UNION
        je .left_text
        cmp eax, 0FFh
        require be, t_single
        call base_type                  ; an integer and a decimal are compared as they are
        xchg eax, edx
        call base_type
        cmp eax, edx
        require e, t_type
        cmp eax, T_INT
        je .direct
        mov ecx, r8d                    ; texts and si/no only know equal and different
        and ecx, -2
        cmp ecx, CC_E
        require e, t_order
        cmp eax, T_TX
        je .text
.direct:
        pop [left_code]
        call emit_equal
        emit 0Fh                        ; setcc al / movzx eax,al
        or r8b, 90h
        emit r8b
        emit 0C0h, 0Fh, 0B6h, 0C0h
        mov [cmp_end], rdi
        mov [value_now], 0
        mov eax, T_LOG
        ret
.text:  add rsp, 8
        push r8
        call right_to_rcx
        mov [value_now], 0
        runtime B_TEXT_EQ
        pop r8
        mov eax, T_LOG
        cmp r8d, CC_NE
        jne .end
        emit 83h, 0F0h, 01h
.end:   ret

.left_text:                             ; a union and a text: what the union shows
        cmp eax, T_TX
        require e, t_type
        mov eax, r8d
        shr eax, 16
        xor edx, edx
        jmp .shown
.right_text:
        movzx eax, [owned]
        mov dl, 1
.shown: movzx ecx, r8w
        mov r9d, ecx
        and r9d, -2
        cmp r9d, CC_E
        require e, t_order
        add rsp, 8
        push rcx
        push rax
        push rdx
        call right_to_rcx
        pop rdx
        test dl, dl
        jz .placed
        emit 48h, 91h                   ; xchg rax, rcx: the union in rax
.placed:
        pop rax
        emit 0BAh                       ; mov edx, 1 if it has no owner
        emit_d eax
        mov ecx, [prev_line]
        call emit_line
        mov ecx, B_UNION_IS
        jmp .ask

.union: cmp edx, T_TX
        je .right_text
        cmp eax, edx
        require e, t_type
        movzx ecx, r8w
        mov edx, ecx
        and edx, -2
        cmp edx, CC_E
        require e, t_order
        movzx eax, [owned]
        shr r8d, 16
        lea eax, [r8+rax*2]             ; which ones have no owner
        add rsp, 8
        push rcx
        push rax
        call right_to_rcx
        pop rax
        emit 41h, 0B8h                  ; mov r8d, those
        emit_d eax
        mov ecx, B_UNION_EQ
.ask:   mov [value_now], 0
        call emit_runtime
        pop r8
        mov eax, T_LOG
        cmp r8d, CC_NE
        jne .end
        emit 83h, 0F0h, 01h
        ret

union:                                  ; sum OB sum ... : everything goes to one union, made here
        call sum
        cmp [tok], K_OB
        je .new
        ret
.new:   mov ecx, B_JOIN_NEW
.piece: push rcx
        call emit_kind
        mov ecx, [prev_line]
        call emit_line
        pop rcx
        call emit_runtime
        cmp [tok], K_OB
        jne .end
        call emit_push
        call next_token
        call sum
        emit 5Ah                        ; pop rdx
        mov ecx, B_JOIN
        jmp .piece
.end:   mov [value_now], 0
        mov [owned], 1
        mov eax, T_UNION
        ret

emit_kind:                              ; eax = type of a piece: mov ecx, its kind (uniones.inc)
        call base_type
        cmp eax, T_LOG
        jbe .known
        cmp eax, T_UNION
        require e, t_join
        movzx eax, [owned]
        shl eax, 8
        or eax, 4
.known: emit 0B9h
        emit_d eax
        ret

; eax = type, r8b = condition: compares rax with the right operand, leaving the flags. Keeps r8.
emit_equal:
        call base_type
        mov ecx, [prev_line]
        cmp eax, T_INT
        je emit_compare
        push r8
        mov r8b, 39h                    ; cmp rax, right
        call emit_alu
        pop r8
        ret

sum:    push rdi                        ; where its code starts, and what the mirror had noted by then
        mov ecx, [njournal]
        push rcx
        call term
.more:  mov ecx, [tok]
        cmp ecx, K_BJ
        je .have
        cmp ecx, K_JB
        je .have
        add rsp, 16
        ret
.whole: call whole_left
        call product
        call whole_right
        jmp .more
.have:  cmp eax, 0FFh
        ja .whole
        call left_operand
        cmp dword [rsp+40], K_BJ        ; the operator; after a JB the signs of a common factor would change
        jne .alone
        call term
        jmp .right
.alone: call product
.right: call right_operand
        push rdx
        mov ecx, r9d
        call emit_sum
        pop rdx
        call mirror_operation
        jmp .more

product:
        push rdi
        mov ecx, [njournal]
        push rcx
        call walked
        jnc .more
        call sign
.more:  mov r8, [tok_ptr]
        cmp r8, [stop_at]               ; the last factor is a relation, applied later (relacion.inc)
        je .end
        mov ecx, [tok]
        cmp ecx, K_BO
        je .have
        cmp ecx, K_JO
        je .have
        cmp ecx, K_OJ
        je .have
        cmp ecx, K_TIMES
        je .have
.end:   add rsp, 16
        ret
.whole: call whole_left
        call sign
        call whole_right
        jmp .more
.scale: call need_numbers               ; a number by a structure
        or eax, [rsp+44]                ; the type of the number, next to its operator
        add rsp, 32
        pop rcx
        pop rdx
        cmp edx, K_BO
        require e, t_need_int
        emit 59h                        ; pop rcx
        movzx r9d, [owned]
        shl r9d, 4
        or r9d, 2                       ; OP_TIMES
        call whole_operation
        jmp .more
.have:  cmp eax, 0FFh
        ja .whole
        call left_operand
        call sign
        cmp eax, 0FFh
        ja .scale
        call right_operand
        push rdx
        mov ecx, r9d
        cmp edx, K_BO
        jne .divide
        call emit_product
        jmp .done
.divide:
        cmp edx, K_EXACT
        je .exact
        cmp edx, K_TIMES
        je .exact
        call emit_division
        jmp .done
.exact: call emit_exact
.done:  pop rdx
        call mirror_operation
        jmp .more

; At an operator, the left value in rax: sets it aside with what is known about it. Leaves six words on the
; stack for right_operand and mirror_operation.
left_operand:
        pop r8
        require_number
        mov edx, eax                    ; its type goes with the operator
        shl rdx, 32
        or rcx, rdx
        push rcx                        ; operator
        mov ecx, [tok_line]
        push rcx
        push [value_now]
        push [mag_now]
        mov ecx, [cost_now]
        push rcx
        push r8
        call next_token
        call emit_push
        pop r8
        push rdi
        jmp r8

; -> edx = operator, r9d = line; the left value's number and cost stay in [left_value] and [left_cost], and the type of
; the result in [sum_type]
right_operand:
        require_number
        mov [sum_type], eax
        pop r8
        pop rcx
        push r8
        call join_operands
        pop r8
        pop rcx
        mov [left_cost], ecx
        pop [left_mag]
        pop [left_value]
        pop r9
        pop rdx
        push r8
        mov rax, rdx
        shr rax, 32
        mov edx, edx
        or eax, [sum_type]              ; T_INT is 1 and T_DEC 5: with one decimal the result is another one
        mov [sum_type], eax
        cmp eax, T_DEC
        je .decimal
        cmp edx, K_TIMES
        jne mag_operation
        mov edx, K_JO
        jmp mag_operation
.decimal:
        cmp edx, K_JO
        jne .times
        mov edx, K_EXACT                ; another operation: x JO 2 is not the same number in both
        ret
.times: cmp edx, K_TIMES
        jne .end
        mov [sum_type], T_INT
.end:   ret

; edx = operator; the start of the expression and its journal are on top of the caller's stack
mirror_operation:
        mov r9, [rsp+8]
        mov r8, [rsp+16]
        mov r11, [left_value]
        mov r10d, [left_cost]
        call mirror
        mov eax, [sum_type]
        ret

sign:   cmp [tok], K_JB
        jne value
        cmp rsp, [stack_limit]
        require a, t_deep
        mov ecx, [tok_line]
        push rcx
        call next_token
        call sign
        pop rcx
        cmp eax, 0FFh
        jbe .number
        call need_numbers
        emit 48h, 0C7h, 0C1h            ; mov rcx, -1 as a small number
        emit_d -4
        movzx r9d, [owned]
        shl r9d, 4
        or r9d, 2                       ; OP_TIMES
        jmp whole_operation
.number:
        require_number
        mov [value_now], 0
        push rax
        call emit_negate
        pop rax
        ret

value:  mov eax, [tok]
        cmp eax, K_NAME
        je .name
        cmp eax, K_NUM
        je .number
        cmp eax, K_DECIMAL
        je decimal_value
        cmp eax, K_STR
        je .text
        cmp eax, K_YESNO
        je .yesno
        cmp eax, K_OPEN
        je .group
        cmp eax, K_MI
        je .call
        cmp eax, K_LF
        je read_place
        cmp eax, K_FH
        je measure
        cmp eax, K_INT
        je to_whole
        cmp eax, K_DEC
        je to_decimal
        cmp eax, K_RZ
        je to_root
        cmp eax, K_NOUGHT
        je .nought
        cmp eax, K_CMP
        je in_order
        cmp eax, K_TAKEN
        je .taken
        cmp eax, K_CALM
        je .calm
        lea rdx, [t_need_value]
        jmp compile_error
.taken: runtime B_TAKEN
        jmp .look
.calm:  mov eax, dword [base+B_ROOM]
        sub eax, 1000h + BASE_SIZE + 8
        mov rcx, rdi
        sub rcx, [code]
        sub eax, ecx
        emit 48h, 83h, 3Dh              ; cmp qword [the sluice],0
        emit_d eax
        emit 0
        emit 7Fh, 17                    ; jg: there is room
        emit 48h, 83h, 0BBh             ; cmp qword [rbx+GAVE],0
        emit_d GAVE
        emit 0
        emit 75h, 7                     ; jne: somebody may have taken it
        emit 0B8h                       ; mov eax,1
        emit_d 1
        emit 0EBh, 5                    ; jmp
        runtime B_CALM
.look:  mov eax, T_LOG
        mov [value_now], 0
        mov [load_end], 0
        jmp next_token
.nought:                                ; name: 0, or a matrix like that one with 0 everywhere
        call next_token
        call find_var
        test rax, rax
        require nz, t_no_var
        cmp dword [rax+V_TYPE], 0FFh
        ja .whole_nought
        mov [tok_big], 0
        mov [tok_val], 0
        cmp dword [rax+V_TYPE], T_DEC
        jne .number
        call .number
        mov [never], 1
        mov eax, T_DEC
        ret
.whole_nought:
        call .name
        emit 31h, 0C9h                  ; xor ecx,ecx
        mov ecx, [prev_line]
        mov r9d, 2                      ; OP_TIMES, and the variable keeps its own
        jmp whole_operation
.name:  call find_var
        test rax, rax
        require nz, t_no_var
        call note_read
        mov ecx, [rax+V_TYPE]
        test ecx, T_ROW + T_BOX
        jz .own
        cmp ecx, [box_asked]            ; a box only goes to a function that asks for one
        require e, t_crew
.own:   mov [owned], 0
        mov [last_var], rax
        call count_use
        call variable_value
        call mag_variable
        push qword [rax+V_TYPE]
        mov edx, [rax+V_SLOT]
        mov eax, [rax+V_REG]
        call emit_load_from
        pop rax
        mov eax, eax
        cmp eax, T_DEC
        jne next_token
        mov [never], 1
        jmp next_token
.number:
        call mag_number
        cmp [tok_big], 0
        jne .big
        mov ecx, 1
        mov rdx, [tok_val]
        shl rdx, 2
        call emit_load
        call number_value
        mov eax, T_INT
        jmp next_token
.big:   mov [value_now], 0
        call add_big_number
        mov ecx, 2                      ; its address, like the one of a text
        call emit_load
        mov eax, T_INT
        jmp next_token
.yesno: mov [value_now], 0
        mov ecx, 1
        mov rdx, [tok_val]
        call emit_load
        mov eax, T_LOG
        jmp next_token
.text:  mov [value_now], 0
        mov rdx, [tok_ptr]
        inc rdx
        mov r8d, [tok_len]
        sub r8d, 2
        call add_text
        mov ecx, 2
        call emit_load
        mov eax, T_TX
        jmp next_token
.group: call next_token
        call expression
        cmp [tok], K_CLOSE
        require e, t_need_close
        jmp next_token
.call:  call call_function
        cmp eax, T_VOID
        require ne, t_no_value
        ret

; MI name (values). Returns the type of the result.
call_function:
        xor eax, eax
        call called_function
        mov eax, [rbx+F_RET]
        mov [owned], 1
        mov [value_now], 0
        pop r14
        pop r13
        pop rbx
        jmp next_token

; The same up to its arguments, that stay pushed as another cabin needs them. r8 = the function. Line in r13d.
hired_function:
        mov eax, 1
        call called_function
        mov r8, rbx
        pop r14
        pop r13
        pop rbx
        push r8
        call next_token
        pop r8
        ret

called_function:
        pop rcx
        push rbx
        push r13
        push r14
        push rcx
        mov r14d, eax
        mov [never], 1
        inc [file_writes]               ; it may write some
        call next_token
        cmp [tok], K_NAME
        require e, t_need_name
        call find_func
        test rax, rax
        jnz .known
        mov rax, [func]                 ; a part of a loop gives parts of itself (cortes.inc)
        mov rcx, [rax+F_NAME]
        cmp byte [rcx], 1
        require e, t_no_func
        mov edx, [tok_len]
        cmp edx, [rax+F_LEN]
        require e, t_no_func
        push rsi rdi
        mov rsi, rcx
        mov ecx, edx
        mov rdi, [tok_ptr]
        repe cmpsb
        pop rdi rsi
        require e, t_no_func
.known: mov rbx, rax
        mov eax, [rbx+F_NOISY]
        add [noise], eax
        call next_token
        cmp [tok], K_OPEN
        require e, t_need_open
        call next_token
        xor r13d, r13d
.arg:   cmp r13d, [rbx+F_NARGS]
        jae .args_done
        cmp [tok], K_CLOSE
        require ne, t_few_args
        test r13d, r13d
        jz .first
        cmp [tok], K_COMMA
        require e, t_need_comma
        call next_token
.first: mov ecx, [rbx+F_ARGS]
        add ecx, r13d
        mov rdx, [args]
        mov ecx, [rdx+rcx*8]
        mov [box_asked], ecx
        call expression
        mov [box_asked], 0
        mov ecx, [rbx+F_ARGS]
        add ecx, r13d
        mov rdx, [args]
        mov ecx, [rdx+rcx*8]
        call fit_type
        test eax, T_BOX
        jz .no_box
        push rax
        mov rax, [last_var]
        call note_write                 ; who gets it can greet and hear
        pop rax
.no_box:
        test r14d, r14d
        jz .lent
        cmp eax, 0FFh
        jbe .give
        cmp rbx, [func]                 ; its parts read the same lists
        je .pass
.give:  push r13
        mov r13d, [prev_line]
        call emit_give
        pop r13
        jmp .pass
.lent:  cmp eax, 0FFh
        jbe .pass
        cmp [owned], 0
        require e, t_keep
.pass:  call emit_push                  ; kept aside: another value may call the same function
        inc r13d
        jmp .arg
.args_done:
        cmp [tok], K_COMMA
        require ne, t_many_args
        cmp [tok], K_CLOSE
        require e, t_need_close
        test r14d, r14d
        jnz .hired
.store: dec r13d
        js .stored
        mov ecx, [rbx+F_ARGS]
        add ecx, r13d
        mov rdx, [args]
        mov eax, [rdx+rcx*8+4]
        emit 8Fh, 83h                   ; pop qword [rbx+slot]
        emit_d eax
        jmp .store
.stored:
        call emit_greet
        emit 0E8h
        mov rcx, rdi
        sub rcx, [code]
        mov eax, [rbx+F_CODE]
        sub eax, ecx
        sub eax, 4
        emit_d eax
.hired: ret

include 'estructuras_compilador.inc'
include 'archivos_compilador.inc'
include 'remeros_compilador.inc'
include 'placa_compilador.inc'
include 'venn_compilador.inc'
include 'totales.inc'
include 'cortes.inc'
include 'comas.inc'
include 'madre.inc'
include 'asocia.inc'
include 'genoma.inc'
include 'suerte.inc'

; ---------------------------------------------------------------- names

; rax = entry whose name is the current token, or 0
find_var:
        mov r8, [vars]
        mov ecx, [nvars]
        mov r9d, V_SIZE
        jmp find_name
find_func:
        mov r8, [funcs]
        mov ecx, [nfuncs]
        mov r9d, F_SIZE
find_name:
        push rsi
        push rdi
        mov edx, ecx
.next:  test edx, edx
        jz .none
        mov ecx, [tok_len]
        cmp ecx, [r8+8]
        jne .other
        mov rsi, [tok_ptr]
        mov rdi, [r8]
        repe cmpsb
        je .found
.other: add r8, r9
        dec edx
        jmp .next
.none:  xor r8d, r8d
.found: mov rax, r8
        pop rdi
        pop rsi
        ret

; New variable named by the current token, still without type -> rax = entry
new_var:
        cmp [tok], K_NAME
        require e, t_need_name
        call find_var
        test rax, rax
        require z, t_repeated
        jmp add_var
; Same, for a name kept in r8 (start) and r9d (length)
add_var:
        mov r8, [tok_ptr]
        mov r9d, [tok_len]
add_named_var:
        mov eax, [nvars]
        inc [nvars]
        shl rax, 6                      ; V_SIZE
        add rax, [vars]
        mov [rax+V_NAME], r8
        mov [rax+V_LEN], r9d
        mov ecx, [next_slot]
        add [next_slot], 16             ; its value, and the buffer it uses if it grows (enteros.inc)
        mov [rax+V_SLOT], ecx
        mov dword [rax+V_CONST], 0
        mov dword [rax+V_TYPE], 0
        mov qword [rax+V_EPOCH], 0      ; epochs start at 1
        mov qword [rax+V_MAG], 0
        mov ecx, [nborn]
        inc [nborn]
        mov [rax+V_ORDER], ecx
        mov r8, [regs]
        movzx ecx, byte [r8+rcx*2]
        mov [rax+V_REG], ecx
        ret

type_name:                              ; reads INT, DEC, TX or LOG -> eax
        call written_type
        require nc, t_need_type
        jmp next_token

; ---------------------------------------------------------------- functions

function:
        call cut_ask
        push rsi
        push rdi
        mov eax, [noise]
        mov [noise_before], eax
        mov [learning], 1
        push rsi
        lea rsi, [state]
        lea rdi, [state_kept]
        mov ecx, state_end - state
        rep movsb
        pop rsi
        mov rdi, [rsp]
        mov [naccs], 0
        mov [nwalks], 0
        call clear_gates                ; those of the function before
        mov [finding], 1
        call function_pass
        mov [finding], 0
        cmp [ncuts], 0
        je .whole
        call count_places               ; nothing that was learned there is worth for what will be written
        call clear_learned
        call clear_gates
        push rsi
        push rdi
        lea rsi, [state_kept]
        lea rdi, [state]
        mov ecx, state_end - state
        rep movsb
        pop rdi
        pop rsi
        call cut_apply
        jc .whole
        pop rdi
        pop rax
        jmp function
.whole: mov [cut_able], 0
        mov eax, [records_seen]
        mov [nrecords], eax
        call count_places
        call clear_learned
        call .again
        call function_pass
        call choose_registers
        mov [learning], 0
        call .again
        pop rdi
        pop rsi
        call function_pass
        call clear_learned
        mov eax, [noise]
        cmp eax, [noise_before]
        setne al
        movzx eax, al
        mov rcx, [func]
        mov [rcx+F_NOISY], eax
        inc [nfuncs]
        ret
clear_gates:
        push rdi
        mov rdi, [gates]
        mov ecx, [nloops]
        lea ecx, [rcx*2+2]
        xor eax, eax
        rep stosq
        pop rdi
        ret
function.again:
        lea rsi, [state_kept]
        lea rdi, [state]
        mov ecx, state_end - state
        rep movsb
        mov rdi, [rsp+8]
        mov rsi, [rsp+16]
        ret

function_pass:
        push rbx
        push r13
        mov [nborn], 0
        mov [walk_known], 0
        mov [nentries], 0
        mov [njournal], 0
        mov [nsites], 0
        mov [loops], 0
        mov [loop_id], 0
        mov [nloops], 0
        mov [records_seen], 0
        call forget
        call next_token
        cmp [tok], K_NAME
        require e, t_need_name
        call find_func
        test rax, rax
        require z, t_repeated
        mov ebx, [nfuncs]
        shl rbx, 5                      ; F_SIZE
        add rbx, [funcs]
        mov [func], rbx
        mov rax, [tok_ptr]
        mov [rbx+F_NAME], rax
        mov eax, [tok_len]
        mov [rbx+F_LEN], eax
        mov rax, rdi
        sub rax, [code]
        mov [rbx+F_CODE], eax
        mov eax, [nargs]
        mov [rbx+F_ARGS], eax
        mov dword [rbx+F_NARGS], 0
        mov dword [rbx+F_RET], 0
        mov [nvars], 0
        mov [depth], 0
        mov [closed], 0
        mov eax, [nfuncs]
        inc eax
        cmp eax, [total_funcs]
        sete [is_main]
        call next_token
        cmp [learning], 0
        jne .mark
        cmp [is_main], 0
        jne .mark
        call emit_keep_registers
.mark:  call emit_mark

.inputs:                                ; L name TYPE, ... A
        cmp [tok], K_L
        jne .body
.input: call next_token
        mov r13d, [tok_line]
        call new_var
        push rax
        call next_token
        xor ecx, ecx
        cmp [tok], K_OB
        je .union
        cmp [tok], K_FS
        je .box
        cmp [tok], K_F
        jne .plain
        cmp [is_main], 0
        require e, t_pending
        mov ecx, dword [tok_val]
        shl ecx, 8
        push rcx
        call next_token
        pop rcx
        xor eax, eax
        cmp ecx, T_MAP
        je .typed
.plain: push rcx
        call type_name
        pop rcx
.typed:
        or eax, ecx
        jmp .noted
.box:   cmp [is_main], 0
        require e, t_pending
        call next_token
        call whole_type
        or eax, T_BOX
        mov ecx, eax
        jmp .noted
.union: cmp [is_main], 0
        require e, t_pending
        call next_token
        mov ecx, T_UNION
        mov eax, ecx
.noted: pop rdx
        mov [rdx+V_TYPE], eax
        test ecx, ecx
        jz .lent
        mov dword [rdx+V_CONST], V_LENT
.lent:  cmp [is_main], 0
        jne .read
        mov ecx, [nargs]
        inc [nargs]
        inc dword [rbx+F_NARGS]
        mov r8, [args]
        mov [r8+rcx*8], eax
        mov eax, [rdx+V_SLOT]
        mov [r8+rcx*8+4], eax
        mov ecx, [rdx+V_REG]
        test ecx, ecx
        jz .input_end
        mov r8d, ecx                    ; mov reg,[rbx+slot]
        shr r8d, 3
        shl r8d, 2
        or r8b, 48h
        and cl, 7
        shl cl, 3
        or cl, 83h
        emit r8b, 8Bh, cl
        emit_d eax
        jmp .input_end
.read:  push rdx                        ; the main program asks the outside world
        push rax
        mov r8d, [rdx+V_LEN]
        mov rdx, [rdx+V_NAME]
        call add_text
        mov ecx, 2
        call emit_load
        mov ecx, r13d
        call emit_line
        pop rax
        lea ecx, [B_READ_INT+(rax-T_INT)*4]
        mov edx, B_READ_DEC
        cmp eax, T_DEC
        cmove ecx, edx
        call emit_runtime
        pop rax
        mov [value_now], 0
        call store_variable
.input_end:
        cmp [tok], K_COMMA
        je .input
        call sentence_end
        jmp .inputs

.body:  call sentences
        cmp [closed], 0
        jne .closed
        cmp [tok], K_TAA
        require ne, t_extra_taa
        cmp [tok], K_L
        require ne, t_late_input
        cmp [tok], K_EOF
        je .open
        cmp [tok], K_M
        require e, t_need_sentence
.open:  lea rdx, [t_need_tag]
        cmp [is_main], 0
        je compile_error
        lea rdx, [t_need_tga]
        jmp compile_error
.closed:
        call emit_detours
        pop r13
        pop rbx
        ret

; ---------------------------------------------------------------- sentences

; Compiles sentences until a word that does not start one, or until the function is closed.
sentences:
        cmp rsp, [stack_limit]
        require a, t_deep
.next:  mov rax, [code]                 ; the reservation covers it; this only guards against a wrong bound
        add rax, [code_cap]
        sub rax, 400h
        cmp rdi, rax
        require b, t_memory
        mov eax, [tok]
        sub eax, K_FIRST
        cmp eax, K_LAST - K_FIRST
        ja .other
        lea rcx, [handlers]
        movsxd rax, dword [rcx+rax*4]
        add rax, rcx
.do:    call rax
        cmp [closed], 0
        je .next
.end:   ret
.other: mov eax, UNION_DIMS
        cmp [tok], K_OB
        je .shape
        mov eax, ROW_DIMS
        mov [card_mark], 0
        cmp [tok], K_FR
        je .shape
        mov [card_mark], CARD_MARK
        cmp [tok], K_FP
        je .shape
        mov eax, BOX_DIMS
        cmp [tok], K_FS
        jne .end
.shape: mov [tok_val], rax
        lea rax, [s_struct]
        jmp .do

s_let:                                  ; Z name value A
        push rbx
        push r13
        push r14
        call next_token
        cmp [tok], K_NAME
        require e, t_need_name
        call find_var
        mov rbx, rax
        test rax, rax
        jz .value
        call writable
.value: mov r13, [tok_ptr]
        mov r14d, [tok_len]
        call next_token
        mov [let_code], rdi
        cmp [bounding], 0
        je .asked
        test rbx, rbx
        jz .bound
        call accumulation
        test rax, rax
        jz .bound
        cmp dword [rax+R_PICK], 0
        je .bound
        call s_held
        jmp .stored
.bound: call bound_let
        jmp .normal
.asked: test rbx, rbx
        jz .normal
        call accumulation
        test rax, rax
        jz .normal
        cmp dword [rax+R_PICK], 0
        je .normal
        cmp [finding], 0
        jne .normal
        call s_held
        jmp .stored
.normal:
        test rbx, rbx
        jz .plain
        call split_let                  ; it only adds to a decimal, and the loop carries it (totales.inc)
        jnc .stored
.plain: call expression
        test rbx, rbx
        jz .typed
        mov ecx, [rbx+V_TYPE]
        call fit_type
.typed: cmp eax, 0FFh
        jbe .ready
        cmp [owned], 0
        jne .ready
        mov ecx, [prev_line]            ; two variables never share one structure
        call emit_line
        runtime B_COPY
.ready: test rbx, rbx
        jz .create
        push rax
        mov rax, rbx
        call note_write
        pop rax
        jmp .store
.create:
        push rax
        mov r8, r13
        mov r9d, r14d
        call add_named_var
        mov rbx, rax
        pop rax
        mov [rbx+V_TYPE], eax
.store: mov ecx, [rbx+V_SLOT]
        cmp eax, 0FFh
        ja .structure
        mov rax, rbx
        call store_variable
        jmp .stored
.structure:
        emit 48h, 8Dh, 8Bh              ; lea rcx,[rbx+slot]
        emit_d ecx
        runtime B_KEEP
.stored:
        cmp [trusted], 0
        je .moved
        test rbx, rbx
        jz .moved
        cmp rbx, [walk_counter]
        jne .moved
        call walks_step
.moved: pop r14
        pop r13
        pop rbx
        jmp sentence_end

s_const:                                ; W name value A
        push r13
        push r14
        call next_token
        cmp [tok], K_NAME
        require e, t_need_name
        call find_var
        test rax, rax
        require z, t_repeated
        mov r13, [tok_ptr]
        mov r14d, [tok_len]
        call next_token
        call expression
        call single_value
        push rax
        mov r8, r13
        mov r9d, r14d
        call add_named_var
        pop rcx
        mov [rax+V_TYPE], ecx
        mov dword [rax+V_CONST], 1
        call store_variable
        pop r14
        pop r13
        jmp sentence_end

s_inner:                                ; I name TYPE, ... A : starts at 0, "" or no
        call next_token
        call new_var
        push rax
        call next_token
        call type_name
        pop rdx
        mov [rdx+V_TYPE], eax
        push rdx
        mov ecx, 1
        cmp eax, T_TX
        jne .zero
        inc ecx
.zero:  xor edx, edx
        call emit_load
        mov [value_now], 0
        mov rax, [one]
        mov [mag_now], rax
        pop rax
        call store_variable
        cmp [tok], K_COMMA
        je s_inner
        jmp sentence_end

s_show:                                 ; V value, ... A
        mov [space_at], 0
        call next_token
        cmp [tok], K_A
        je .end
.value: call expression
        call show_value
.next:  cmp [tok], K_COMMA
        jne .end
        mov [space_at], rdi
        mov ecx, B_SPACE
        mov edx, B_LINE
        cmp [shown_rows], 0
        cmovne ecx, edx
        call emit_runtime
        call next_token
        jmp .value
.end:   runtime B_LINE
        jmp sentence_end

show_value:                             ; eax = type of the value in rax
        cmp eax, 0FFh
        ja .list
        mov [shown_rows], 0
        call base_type
        lea ecx, [B_INT+(rax-T_INT)*4]
        jmp emit_runtime
.list:  mov [shown_rows], 0
        cmp eax, 200h
        jb .row
        cmp eax, T_UNION
        je .row
        mov [shown_rows], 1             ; its rows go in their own lines
        cmp [space_at], 0
        je .row
        push rdi
        mov rdi, [space_at]
        mov ecx, B_LINE
        call emit_runtime
        pop rdi
.row:   cmp [owned], 0
        je .kept
        call emit_push
.kept:  movzx eax, al
        call base_type
        mov ecx, eax
        emit 0B9h                       ; mov ecx, type
        emit_d ecx
        runtime B_SHOW
free_shown:
        cmp [owned], 0
        je .end
        emit 58h                        ; pop rax: nobody keeps it
        runtime B_FREE
.end:   ret

s_call: call call_function              ; MI name (values) A
        cmp eax, 0FFh
        jbe sentence_end
        runtime B_FREE                  ; nobody kept the structure it returned
        jmp sentence_end

; After G: a condition, or a number, which means until it is zero. Leaves it ready for emit_jump_no or _yes
loop_condition:
        call next_token
        push rdi
        call expression
        pop rcx
        cmp eax, T_INT
        je .number
        cmp eax, T_DEC
        je .value
        cmp eax, T_LOG
        require e, t_need_log
        ret
.number:
        call bare_register
        test eax, eax
        jz .value
        mov rdi, rcx
        mov [load_end], 0
        cmp [flags_end], rcx            ; the step just done already says it
        jne .test
        cmp [flags_of], eax
        je .flags
.test:  mov edx, eax                    ; test reg,reg
        shr edx, 3
        imul edx, edx, 5
        or dl, 48h
        and al, 7
        mov cl, al
        shl cl, 3
        or cl, al
        or cl, 0C0h
        emit dl, 85h, cl
        jmp .flags
.value: emit 48h, 85h, 0C0h             ; test rax,rax : a big number is never zero either
.flags: emit 0Fh, 95h, 0C0h, 0Fh, 0B6h, 0C0h ; setnz al / movzx eax,al
        mov [cmp_end], rdi
        ret

condition:                              ; after S or KR -> ecx = chain of the jump taken on "no"
        push 0                          ; 1 = a shortcut asked for integers, and there is a decimal (atajos.inc)
        call next_token
.whole: cmp [tok], K_WHOLE
        jne .ask
        call next_token
        cmp [tok], K_NAME
        jne .number
        call find_var
        test rax, rax
        jz .next
        cmp dword [rax+V_TYPE], T_DEC
        jne .next
        mov dword [rsp], 1
        jmp .next
.number:
        cmp [tok], K_JB
        jne .next
        call next_token
.next:  call next_token
        jmp .whole
.ask:   call expression
        cmp eax, T_LOG
        require e, t_need_log
        pop rcx
        test ecx, ecx
        jz .jump
        emit 31h, 0C0h                  ; xor eax,eax : the loop as it was written
        mov [cmp_end], 0
.jump:
        xor ecx, ecx
        jmp emit_jump_no

inner_block:                            ; variables born inside do not live outside
        push qword [nvars]
        inc [depth]
        call sentences
        dec [depth]
        pop rax
        mov [nvars], eax
        ret

s_if:                                   ; S cond T ... [KR cond T ...]* [Y ... | DE ...] TAA
        push rbx                        ; chain of jumps to the end
        push r13                        ; 1 = a KR was seen
        xor ebx, ebx
        xor r13d, r13d
.branch:
        call condition
        push rcx
        cmp [tok], K_T
        require e, t_need_t
        call next_token
        call inner_block
        pop rdx
        mov eax, [tok]
        cmp eax, K_KR
        je .again
        cmp eax, K_Y
        je .else
        cmp eax, K_DE
        je .last
        cmp eax, K_TAA
        require e, t_need_taa
        test r13d, r13d
        require z, t_need_de
        mov ecx, edx
        call patch
.close: mov ecx, ebx
        call patch
        pop r13
        pop rbx
        jmp next_token
.again: mov r13d, 1
        call .leave
        jmp .branch
.else:  test r13d, r13d
        require z, t_need_de
        jmp .final
.last:  test r13d, r13d
        require nz, t_need_y
.final: call .leave
        call next_token
        call inner_block
        cmp [tok], K_TAA
        require e, t_need_taa
        jmp .close
.leave: push rdx                        ; end of a branch; the next one starts here
        mov ecx, ebx
        call emit_jump
        mov ebx, ecx
        pop rcx
        jmp patch

s_while:                                ; G cond ... TAA
        push r12
        sub rsp, 64
        mov r12, rsp
        mov rdx, rsp
        call save_place
        mov eax, [records_seen]
        mov [r12+56], eax               ; for the trials of the gate
        call emit_greet
        mov eax, [turn_depth]
        push rax
        mov eax, [depth]
        inc eax
        mov [turn_depth], eax
        mov eax, [loop_id]
        push rax
        call split_start
        mov [r12+60], eax
        push qword [nvars]
        mov eax, [nrefs]
        push rax
        push qword [nwrites]
        inc [nloops]
        mov eax, [nloops]
        mov [loop_id], eax
        push rax
        call loop_start
        cmp [finding], 0
        jne .first
        mov eax, [loop_id]
        shl rax, 4
        add rax, [gates]
        cmp dword [rax+G_POWER], 0
        je .usual
        call gated_loop
        jmp .done
.usual: call while_loop
        jmp .done
.first: call while_loop
        mov r8, [rsp+24]
        mov r9, [rsp+16]
        mov r10, [rsp+8]
        call loop_end
        call find_cut
        mov r8, [rsp+24]
        mov r9, [rsp+16]
        mov r10, [rsp+8]
        call find_gate
.done:  pop rax
        mov [r12+52], eax
        mov [loop_id], eax
        pop r10
        pop r9
        pop r8
        push r8
        cmp [finding], 0
        jne .ended                      ; already done
        call loop_end
.ended: pop r8
        mov [nvars], r8d
        mov ecx, [r12+60]
        call split_end
        mov ecx, [r12+52]
        call emit_greet_of
        pop rax
        mov [loop_id], eax
        pop rax
        mov [turn_depth], eax
        add rsp, 64
        pop r12
        ret

while_loop:
        push rbx
        push r13
        push r14
        push r15
        mov ebx, [tok_line]
        mov r13d, [nrefs]
        call forget                     ; it is also reached from the end of the loop
        mov eax, 1
        call comma_start
        inc [loops]
        mov r14, rdi
        mov eax, [file_reads]
        push rax
        call loop_condition
        pop rax
        sub eax, [file_reads]           ; not 0 = the condition looks at some file
        push rax
        xor ecx, ecx
        call emit_jump_no
        mov [comma_end], ecx
        call comma_loop
        mov ecx, [comma_turn]
        test ecx, ecx
        jz .no_commas
        call patch
.no_commas:
        mov ecx, [comma_end]
        pop rax
        push rcx
        push rax
        mov eax, [file_writes]
        push rax
        mov eax, [nrefs]
        push rax
        push qword [nwrites]
        mov r15d, [exits]
        call inner_block
        cmp [tok], K_TAA
        require e, t_need_taa
        pop r8                          ; writes made inside start here
        pop r9                          ; reads of the condition: r13d to r9d
        pop rax
        pop rcx
        cmp r15d, [exits]
        jne .can_end
        test ecx, ecx
        jz .names
        cmp eax, [file_writes]          ; something here may change a file, or waits for it
        jne .can_end
.names:
        mov r10, [refs]
        mov r11, [writes]
        mov r8d, r8d
.read:  cmp r13d, r9d
        jae .fixed
        mov eax, [r10+r13*4]
        inc r13d
        mov ecx, r8d
.write: cmp ecx, [nwrites]
        jae .read
        cmp eax, [r11+rcx*4]
        je .can_end
        inc ecx
        jmp .write
.fixed: mov [tok_len], 0
        mov eax, ebx
        lea rdx, [t_fixed]
        jmp error_at
.can_end:
        dec [loops]
        call emit_release
        emit 0E9h                       ; back to the condition
        mov rax, r14
        sub rax, rdi
        sub rax, 4
        emit_d eax
        pop rcx
        call patch
        pop r15
        pop r14
        pop r13
        pop rbx
        jmp next_token

s_select:                               ; U value [X value, ... sentences]* [DE sentences] TAA
        push rbx
        push r13
        push r14
        push r15
        call next_token
        call expression
        call single_value
        mov r13d, eax                   ; type
        push rax
        xor r8d, r8d                    ; nameless variable with the value
        xor r9d, r9d
        call add_named_var
        pop rcx
        mov [rax+V_TYPE], ecx
        mov r14, rax
        call store_variable
        xor ebx, ebx                    ; chain to the end
        cmp [tok], K_X
        require e, t_need_x
.case:  xor r15d, r15d                  ; chain to the sentences of this case
.value: call next_token
        call expression
        mov ecx, r13d
        call fit_type
        cmp eax, T_TX
        je .text
        push rax
        call .held
        pop rax
        mov [left_code], 0
        mov r8b, CC_E
        call emit_equal
        emit 0Fh, 84h                   ; je
        jmp .link
.text:  call .held
        call right_to_rcx
        runtime B_TEXT_EQ
        emit 85h, 0C0h, 0Fh, 85h        ; test eax,eax / jnz
.link:  mov ecx, r15d
        call emit_link
        mov r15d, ecx
        cmp [tok], K_COMMA
        je .value
        xor ecx, ecx
        call emit_jump
        push rcx
        mov ecx, r15d
        call patch
        call inner_block
        mov ecx, ebx
        call emit_jump
        mov ebx, ecx
        pop rcx
        call patch
        cmp [tok], K_X
        je .case
        cmp [tok], K_DE
        jne .end
        call next_token
        call inner_block
.end:   cmp [tok], K_TAA
        require e, t_need_taa
        mov ecx, ebx
        call patch
        pop r15
        pop r14
        pop r13
        pop rbx
        jmp next_token

.held:  mov rax, r14                    ; the held value as right operand
        call count_use
        mov ecx, [rax+V_SLOT]
        mov [right_kind], 0
        mov edx, [rax+V_REG]
        test edx, edx
        jz .memory
        mov [right_kind], 3
        mov ecx, edx
.memory:
        mov [right_val], rcx
        ret

s_return:                               ; TAG [value] A
        cmp [is_main], 0
        require e, t_need_tga
        call next_token
        mov eax, T_VOID
        cmp [tok], K_A
        je .type
        call expression
        mov rdx, [func]
        cmp dword [rdx+F_RET], T_TX
        jne .typed
        mov ecx, T_TX
        call fit_type
        mov rdx, [func]
.typed: mov ecx, [rdx+F_RET]
        test ecx, ecx
        jz .kept
        call join_numbers               ; if another TAG gave integers, they were decimals
        mov [rdx+F_RET], ecx
.kept:  cmp eax, 0FFh
        jbe .type
        cmp [owned], 0
        jne .type
        mov rdx, [last_var]
        cmp dword [rdx+V_CONST], 0
        jne .copy
        mov edx, [rdx+V_SLOT]           ; it leaves the function: the variable lets it go
        emit 48h, 0C7h, 83h             ; mov qword [rbx+slot],0
        emit_d edx
        emit_d 0
        jmp .type
.copy:  mov ecx, [prev_line]
        call emit_line
        runtime B_COPY
.type:  mov rdx, [func]
        mov ecx, [rdx+F_RET]
        test ecx, ecx
        jz .first
        cmp eax, ecx
        require e, t_type
.first: mov [rdx+F_RET], eax
        call base_type
        cmp eax, T_TX
        je .text
        cmp eax, T_INT
        jne .release
        mov edx, SITE_RETURN
        call emit_small
        call emit_release
        call emit_site_end
        jmp .registers
.text:  mov ecx, [prev_line]
        call emit_line
        mov edx, [mark_slot]
        emit 48h, 8Bh, 8Bh              ; mov rcx,[rbx+slot]
        emit_d edx
        runtime B_LOWER_TEXT
        jmp .registers
.release:
        call emit_release
.registers:
        call emit_greet
        call emit_return_registers
        emit 0C3h
        call sentence_end
        jmp leaves

s_finish:                               ; TGA
        cmp [depth], 0
        jne .emit
        cmp [is_main], 0
        require ne, t_need_tag
.emit:  emit 31h, 0C9h                  ; xor ecx,ecx
        runtime B_EXIT
        call next_token
leaves: inc [exits]
        cmp [depth], 0
        jne .end
        mov [closed], 1
.end:   ret

; ---------------------------------------------------------------- the .exe

SECTION_ALIGN = 1000h
FILE_ALIGN = 200h
HEADERS = 400h

macro round reg, to { add reg, to - 1
  and reg, -(to) }

write_program:
        ; Where each part goes
        mov eax, dword [base+B_CODE]
        mov [data_end], eax
        mov r13, rdi
        sub r13, [code]                 ; entry point, inside the generated code
        lea rax, [rdi+34]               ; size of the start-up code below
        sub rax, [code]
        add eax, BASE_SIZE
        add eax, 1000h
        sub eax, [data_end]
        mov [text_size], eax
        add eax, [data_end]
        round eax, SECTION_ALIGN
        mov [texts_rva], eax
        add eax, [texts_len]
        round eax, SECTION_ALIGN
        mov [vars_rva], eax

        ; Start-up: bases, runtime, main program
        lea ebx, [r13+1000h+BASE_SIZE]  ; address of the start-up code
        mov eax, [texts_rva]
        sub eax, ebx
        sub eax, 7
        emit 4Ch, 8Dh, 25h              ; lea r12,[texts]
        emit_d eax
        mov eax, [vars_rva]
        sub eax, ebx
        sub eax, 14
        emit 48h, 8Dh, 1Dh              ; lea rbx,[variables]
        emit_d eax
        runtime B_INIT
        mov rcx, [func]                 ; the last function is the main program
        mov eax, [rcx+F_CODE]
        mov rcx, rdi
        sub rcx, [code]
        sub eax, ecx
        sub eax, 5
        emit 0E8h
        emit_d eax
.pad:   mov rax, rdi
        sub rax, [code]
        sub rax, r13
        cmp rax, 34
        jae .padded
        emit 0CCh
        jmp .pad
.padded:
        ; Headers
        mov ecx, dword [base+B_WAITS]
        mov eax, [file_waits]
        lea rdx, [base]
        mov [rdx+rcx-1000h], eax
        cmp [has_crew], 0
        je .alone
        mov ecx, dword [base+B_CREW]
        lea rcx, [rdx+rcx-1000h]
        mov qword [rcx], 1
        mov eax, [next_slot]
        mov [rcx+8], rax
.owner: add rcx, 8                      ; each place where owners are counted, with the lock
        mov rax, [rcx+8]
        test rax, rax
        jz .alone
        mov byte [rdx+rax-1000h], 0F0h
        jmp .owner
.alone:
        lea rbx, [exe_headers]
        lea eax, [r13+1000h+BASE_SIZE]
        mov [rbx+h_entry-exe_headers], eax
        mov eax, dword [base+B_IMPORTS]
        mov [rbx+h_imports-exe_headers], eax
        mov eax, dword [base+B_IMPORTS+4]
        mov [rbx+h_imports-exe_headers+4], eax
        mov eax, dword [base+B_IAT]
        mov [rbx+h_iat-exe_headers], eax
        mov eax, dword [base+B_IAT+4]
        mov [rbx+h_iat-exe_headers+4], eax
        ; .data
        mov eax, [data_end]
        sub eax, 1000h
        mov [s_data+8], eax
        mov [s_data+16], eax
        ; .text
        mov eax, [data_end]
        mov [s_text+12], eax
        mov eax, [text_size]
        mov [s_text+8], eax
        round eax, FILE_ALIGN
        mov [s_text+16], eax
        mov [h_code_size], eax
        mov ecx, [s_data+16]
        add ecx, HEADERS
        mov [s_text+20], ecx
        mov edx, [data_end]
        mov [h_code_base], edx
        ; .rdata
        add ecx, eax
        mov [s_texts+20], ecx
        mov eax, [texts_rva]
        mov [s_texts+12], eax
        mov eax, [texts_len]
        mov [s_texts+8], eax
        round eax, FILE_ALIGN
        mov [s_texts+16], eax
        add ecx, eax
        mov [file_size], ecx
        ; .bss
        mov eax, [vars_rva]
        mov [s_vars+12], eax
        mov ecx, [next_slot]
        mov [s_vars+8], ecx
        add eax, ecx
        round eax, SECTION_ALIGN
        mov [h_image_size], eax
        ; Stack: every pending push at once, plus room for Windows (64 KB, criterion)
        mov eax, [pushes]
        shl rax, 3
        add rax, 10000h
        round rax, 1000h
        mov [h_stack_commit], rax
        mov ecx, 100000h
        cmp rax, rcx
        cmovb rax, rcx
        mov [h_stack_reserve], rax

        ; Put the file together
        mov ecx, [file_size]
        call reserve
        mov r14, rax
        lea rsi, [exe_headers]
        mov rdi, r14
        mov ecx, exe_headers_end - exe_headers
        rep movsb
        lea rsi, [base]
        lea rdi, [r14+HEADERS]
        mov ecx, BASE_SIZE
        rep movsb
        mov rsi, [code]
        lea rcx, [r13+34]
        rep movsb
        mov rsi, [texts]
        mov edi, [s_texts+20]
        add rdi, r14
        mov ecx, [texts_len]
        rep movsb

        push rbp
        mov rbp, rsp
        and rsp, -16
        sub rsp, 64
        mov rcx, [out_name]
        mov edx, 40000000h
        xor r8d, r8d
        xor r9d, r9d
        mov qword [rsp+32], 2
        mov qword [rsp+40], 80h
        mov qword [rsp+48], 0
        call [CreateFileW]
        lea rdx, [t_no_write]
        cmp rax, -1
        je plain_error
        mov rbx, rax
        mov rcx, rax
        mov rdx, r14
        mov r8d, [file_size]
        lea r9, [moved]
        mov qword [rsp+32], 0
        call [WriteFile]
        lea rdx, [t_no_write]
        mov eax, [moved]
        cmp eax, [file_size]
        jne plain_error
        mov rcx, rbx
        call [CloseHandle]
        leave
        lea rdx, [t_done]
        call print_z
        mov eax, [file_size]
        call print_num
        lea rdx, [t_bytes]
        jmp print_z

; ---------------------------------------------------------------- data

section '.data' data readable writeable

macro word_list [text, id] {
  forward
    local .s
    .s: db text
    rb 8 - ($ - .s)
    dq id }

; Words that start a sentence go first and together; their order is the order of "handlers"
K_FIRST = K_WORD
K_Z = K_WORD
K_W = K_WORD+1
K_I = K_WORD+2
K_V = K_WORD+3
K_MI = K_WORD+4
K_S = K_WORD+5
K_G = K_WORD+6
K_U = K_WORD+7
K_TAG = K_WORD+8
K_TGA = K_WORD+9
K_F = K_WORD+10                  ; F and its Roman numeral; the value is the number of dimensions
K_FZ = K_WORD+11
K_FB = K_WORD+12
K_FJ = K_WORD+13
K_LAST = K_FJ
K_M = K_WORD+14
K_L = K_WORD+15
K_T = K_WORD+16
K_Y = K_WORD+17
K_X = K_WORD+18
K_A = K_WORD+19
K_C = K_WORD+20
K_P = K_WORD+21
K_KR = K_WORD+22
K_DE = K_WORD+23
K_NQ = K_WORD+24
K_BJ = K_WORD+25
K_JB = K_WORD+26
K_BO = K_WORD+27
K_JO = K_WORD+28
K_OJ = K_WORD+29
K_TAA = K_WORD+30
K_INT = K_WORD+31               ; INT, TX, LOG in the order of the types
K_TX = K_WORD+32
K_LOG = K_WORD+33
K_LF = K_WORD+34
K_FH = K_WORD+35
K_PENDING = K_WORD+36
K_FIN = K_WORD+37
K_FW = K_WORD+39                 ; a K_F with MAP_DIMS
MAP_DIMS = 800000h
T_MAP = MAP_DIMS shl 8          ; type of a map
K_OB = K_WORD+40                 ; joins bits (uniones.inc); at the start of a sentence, an empty union
UNION_DIMS = 400000h
T_UNION = UNION_DIMS shl 8
K_NOUGHT = K_WORD+38            ; only written by atajos.inc: the zero of a variable,
K_TIMES = K_WORD+43             ; how many whole times, always an integer,
K_WHOLE = K_WORD+44             ; and, after S, that a name has to be an integer
K_DEC = K_WORD+41
K_RZ = K_WORD+45
K_FR = K_WORD+46                 ; a row of rowers, and a box of greetings (remeros_compilador.inc)
K_FS = K_WORD+47
ROW_DIMS = 200000h
BOX_DIMS = 100000h
T_ROW = ROW_DIMS shl 8
T_BOX = BOX_DIMS shl 8
K_TAKEN = K_WORD+48              ; both only written by cortes.inc
K_CALM = K_WORD+49
K_FP = K_WORD+50                 ; a row for the card (placa_compilador.inc),
CARD_MARK = 80000000h            ; and how rt_row is told
K_EXACT = K_WORD+42             ; the JO of the decimals, inside the compiler

align 8
words:
        word_list 'Z',K_Z, 'W',K_W, 'I',K_I, 'V',K_V, 'MI',K_MI, 'S',K_S, 'G',K_G, 'U',K_U
        word_list 'TAG',K_TAG, 'TGA',K_TGA, 'M',K_M, 'L',K_L, 'T',K_T, 'Y',K_Y, 'X',K_X, 'A',K_A
        word_list 'C',K_C, 'P',K_P, 'KR',K_KR, 'DE',K_DE, 'NQ',K_NQ, 'BJ',K_BJ, 'JB',K_JB
        word_list 'BO',K_BO, 'JO',K_JO, 'OJ',K_OJ, 'OB',K_OB, 'TAA',K_TAA, 'INT',K_INT, 'TX',K_TX, 'LOG',K_LOG
        word_list 'DEC',K_DEC, 'RZ',K_RZ, 'FW',K_FW, 'FZ',K_FZ, 'FB',K_FB, 'FJ',K_FJ, 'FH',K_FH, 'LF',K_LF, 'FR',K_FR, 'FS',K_FS, 'FP',K_FP, 'LOGAR',K_PENDING, 'FIN',K_FIN
        dq 0
noisy_routines:
        dw B_EXIT, B_INT, B_TEXT, B_LOG, B_SPACE, B_LINE, B_READ_INT, B_READ_TEXT, B_READ_LOG, B_SHOW, B_READ_DEC, B_TEXT_DEC
        dw B_DIGITS, B_IMAGE, B_LISTEN, B_FILE_READ, B_FILE_PIECE, B_FILE_LIST, B_FILE_SIZE, B_FILE_DROP, B_FILE_OPEN
        dw B_FILE_SHUT, B_LINES, B_FILE_WAIT, B_GIVE, B_ROW, B_HIRE, B_HIRE_MORE, B_HIRE_PART, B_ANSWER, B_ROW_COUNT, B_ROW_WAIT, B_BOX, B_SAY
        dw B_HEARD, B_GREETING, B_HIRE_CARD, 0
handlers:
        dd s_let - handlers, s_const - handlers, s_inner - handlers, s_show - handlers
        dd s_call - handlers, s_if - handlers, s_while - handlers, s_select - handlers
        dd s_return - handlers, s_finish - handlers
        dd s_struct - handlers, s_put - handlers, s_append - handlers, s_drop - handlers
roman:                                  ; one or two letters, value; from largest to smallest
        db 'M', 0, 0, 0
        dd 1000
        db 'CM', 0, 0
        dd 900
        db 'D', 0, 0, 0
        dd 500
        db 'CD', 0, 0
        dd 400
        db 'C', 0, 0, 0
        dd 100
        db 'XC', 0, 0
        dd 90
        db 'L', 0, 0, 0
        dd 50
        db 'XL', 0, 0
        dd 40
        db 'X', 0, 0, 0
        dd 10
        db 'IX', 0, 0
        dd 9
        db 'V', 0, 0, 0
        dd 5
        db 'IV', 0, 0
        dd 4
        db 'I', 0, 0, 0
        dd 1
        dq 0
align 16
without_sign    dq 7FFFFFFFFFFFFFFFh, 0
align 16
comma_four      dd 4.0, 4.0, 4.0, 4.0   ; see comas.inc
comma_back4     dd -4.0, -3.0, -2.0, -1.0
comma_back2     dq -2.0, -1.0
comma_round     dq 4503599627370496.0, 4503599627370496.0
one             dq 1.0
small_top       dq 2305843009213693952.0  ; 2^61
growth          dq 1729382256910270464.0  ; what an accumulator that starts at 2^59 can still grow
registers       db 6, 7, 5, 13, 14, 15
comparisons:
        dw '==', CC_E, '<=', 0Eh, '=<', 0Eh, '>=', 0Dh, '=>', 0Dh, 0

t_cut_int       db 'INT', 0
t_cut_tx        db 'TX', 0
t_cut_log       db 'LOG', 0
t_cut_dec       db 'DEC', 0
t_usage         db 'Uso: adn programa.adn [programa.exe]', 0
t_no_file       db 'No se puede leer el programa', 0
t_no_write      db 'No se puede escribir el .exe (¿está abierto?)', 0
t_too_big       db 'El programa pasa de 8 MB', 0
t_memory        db 'no alcanza la memoria', 0
t_empty         db 'no hay ningún programa: falta un M', 0
t_done          db 'Listo: ', 0
t_bytes         db ' bytes', 10, 0
t_newline       db 10, 0
t_line          db 'Error en la línea ', 0
t_colon         db ': ', 0
t_near          db ' (en: ', 0
t_near_end      db ')', 0
t_strange       db 'no conozco ese signo', 0
t_unknown       db 'no conozco esa palabra', 0
t_pending       db 'eso todavía no está en esta versión', 0
t_fin           db 'el FIN se escribe TAA (cierra), TAG (devuelve) o TGA (termina)', 0
t_open_text     db 'el texto no se cierra', 0
t_need_a        db 'falta la A que termina la sentencia', 0
t_need_m        db 'se esperaba M', 0
t_need_t        db 'falta la T después de la condición', 0
t_need_x        db 'después de U va una X', 0
t_need_taa      db 'falta TAA para cerrar el bloque', 0
t_need_de       db 'KR obliga a cerrar con DE', 0
t_need_y        db 'sin KR, el "si no" se escribe Y', 0
t_need_tag      db 'la función tiene que terminar con TAG', 0
t_need_tga      db 'el programa principal tiene que terminar con TGA', 0
t_extra_taa     db 'este TAA no cierra nada', 0
t_late_input    db 'L va al principio, antes de las sentencias', 0
t_need_sentence db 'se esperaba una sentencia', 0
t_extra         db 'sobra texto después del final', 0
t_need_name     db 'se esperaba un nombre en minúscula', 0
t_need_type     db 'falta el tipo: INT, DEC, TX o LOG', 0
t_need_value    db 'se esperaba un valor', 0
t_need_open     db 'falta el paréntesis (', 0
t_need_close    db 'falta el paréntesis )', 0
t_need_comma    db 'falta una coma', 0
t_few_args      db 'falta un argumento', 0
t_many_args     db 'sobra un argumento', 0
t_need_int      db 'se esperaba un número', 0
t_need_whole    db 'se esperaba un número entero', 0
t_point         db 'después del punto va una cifra', 0
t_join          db 'OB une números, textos, si o no, y otras uniones', 0
t_piece         db 'un pedazo se lee con su lugar y su tipo: LF tira (2 INT)', 0
t_only_more     db 'a una unión sólo se le agrega: ni se cambia ni se saca', 0
t_map_word      db 'ahí va una palabra, un texto, un número o un valor entre paréntesis', 0
t_map_put       db 'un dato lleva dos palabras y su valor: FZ casa (ana edad) 52 A', 0
t_map_type      db 'el tipo va sólo al final de una pregunta', 0
t_map_var       db 'esa palabra es una variable: para usar su valor va entre paréntesis', 0
t_map_three     db 'una relación lleva tres palabras: objeto, relación y objeto', 0
t_map_ask       db 'la pregunta lleva por lo menos dos palabras', 0
t_map_cut       db 'para cortar van de una a tres palabras', 0
t_map_comma     db 'la coma va sola entre dos objetos', 0
t_dims          db 'tienen que tener las mismas dimensiones', 0
t_two_dims      db 'el producto es entre matrices de dos dimensiones, o por un número', 0
t_need_log      db 'se esperaba si o no', 0
t_type          db 'el tipo no coincide', 0
t_order         db 'eso sólo se compara con H== o P', 0
t_const         db 'una constante no se puede cambiar', 0
t_repeated      db 'ese nombre ya está usado', 0
t_no_var        db 'esa variable no existe', 0
t_no_func       db 'esa función no está definida antes', 0
t_no_value      db 'esa función no devuelve un valor', 0
t_roman         db 'ese número romano está mal escrito: va F'
t_roman_right   rb 32
t_struct        db 'eso no es una lista ni una matriz', 0
t_image         db 'la ventana muestra una matriz de INT, FII', 0
t_events        db 'los sucesos se anotan en una lista de INT, FI', 0
t_single        db 'ahí va un valor suelto, no una lista ni una matriz', 0
t_one_dim       db 'eso es sólo para listas de una dimensión', 0
t_read_only     db 'lo que entra por L no se cambia: copialo con Z', 0
t_keep          db 'esa lista es nueva: guardala antes con Z', 0
t_rows          db 'las filas no miden lo mismo', 0
t_sizes         db 'cada dimensión lleva un tamaño', 0
t_crew          db 'los remeros y los saludos sólo se usan con FB, LF, FH y FL; los saludos van también a una función que los pida', 0
t_need_call     db 'a una fila de remeros se le agrega un llamado: MI nombre (valores)', 0
t_set           db 'C, NQ y P van entre condiciones, o entre listas de una dimensión; H< y H> ordenan una lista', 0
t_rest          db 'P y una lista es todo lo que no está en ella: va al lado de C y de otra lista, a C P b', 0
t_need_z        db 'falta Z y el valor inicial', 0
t_fixed         db 'nada adentro del G cambia su condición: no terminaría nunca', 0
t_way           db 'el que se mueve solo sube con H< o H<=, o baja con H> o H>=', 0
t_moved         db 'ese número lo maneja el G: adentro no se cambia', 0
t_zero_end      db '0'
t_and_not       db 'C P ', 0
t_if_not        db 'S P ', 0
t_step_up       db 'BJ 1 A ', 0
t_step_down     db 'JB 1 A ', 0
ways            db 'H<  H>= H<= H>  '
t_shape         db 'la forma lleva sólo letras de cuentas, FV o V, y termina en A', 0
t_alone         db 'esta letra no encontró pareja: falta una lista con dos números o más', 0
t_tumor         db 'Error: el cuerpo pasa de 8 MB: con menos letras en la forma crece menos', 0
t_cells         db ' células', 0
t_from          db ', de ', 0
t_learned       db 'Aprendió: ', 0
number_one      dq 1, 1
number_two      dq 2, 1
number_hundred  dq 100, 1
number_rows     dq 0, 1
sure            dq 7.0                  ; SURE, see asocia.inc
t_other_rows    db 'esa lista no mide lo mismo que la de los textos', 0
t_mixed         db 'una lista lleva todo del mismo tipo', 0
t_empty_list    db 'esa lista está vacía', 0
t_capitals      db 'un texto todo en MAYÚSCULA va entre comillas', 0
t_item          db 'ahí va un número, un texto o una cuenta entre paréntesis', 0
t_sum           db 'en una cuenta de la semilla van sólo números, BJ JB BO JO OJ, RZ y DEC', 0
t_no_child      db 'No se puede escribir el programa que nació', 0
t_luck          db 'Suerte: ', 0
t_turns         db ' vueltas entre ', 0
t_racers        db ' remeros', 10, 0
t_born          db 'Nació ', 0
t_again         db 'No apareció nadie nuevo.', 10
t_comes_back    db 'Vuelve ', 0
t_mute          db 'este gen no dice nada: las tres primeras letras ya son su final', 0
t_amino         db 'aminoácido'
T_AMINO_LEN = $ - t_amino
; in the order of their first codon, with T C A G as 0 1 2 3
amino_names     db 'fenilalanina', 0, 'leucina', 0, 'serina', 0, 'tirosina', 0, 'cisteína', 0, 'triptófano', 0, 'prolina', 0
                db 'histidina', 0, 'glutamina', 0, 'arginina', 0, 'isoleucina', 0, 'metionina', 0, 'treonina', 0
                db 'asparagina', 0, 'lisina', 0, 'valina', 0, 'alanina', 0, 'aspartato', 0, 'glutamato', 0, 'glicina', 0
AMINO_S = 2
AMINO_W = 5
AMINO_M = 11
CODON_TGA = 14
CODON_ATA = 34
CODON_ATG = 35
CODON_AGA = 46
common_code     db 0, 0, 1, 1,  2, 2, 2, 2,  3, 3, -1, -1,  4, 4, -1, 5         ; TTT TTC TTA TTG, TCT...
                db 1, 1, 1, 1,  6, 6, 6, 6,  7, 7, 8, 8,  9, 9, 9, 9
                db 10, 10, 10, 11,  12, 12, 12, 12,  13, 13, 14, 14,  2, 2, 9, 9
                db 15, 15, 15, 15,  16, 16, 16, 16,  17, 17, 18, 18,  19, 19, 19, 19
t_deep          db 'demasiados bloques o paréntesis uno adentro de otro', 0

align 8
exe_headers:
        dw 'MZ'
        rb 58
        dd h_pe - exe_headers
        align 8
h_pe:   dd 'PE'
        dw 8664h, 4                     ; x86-64, four sections
        dd 0, 0, 0
        dw 240, 23h                     ; no relocations, executable, large addresses
        dw 20Bh, 0
h_code_size dd 0
        dd 0, 0
h_entry dd 0
h_code_base dd 0
        dq 140000000h
        dd SECTION_ALIGN, FILE_ALIGN
        dw 6, 0, 0, 0, 6, 0
        dd 0
h_image_size dd 0
        dd HEADERS, 0
        dw 3, 8100h                     ; console; no execution in data
h_stack_reserve dq 0
h_stack_commit dq 0
        dq 100000h, 1000h
        dd 0, 16
        dq 0
h_imports dd 0, 0
        dq 10 dup 0
h_iat   dd 0, 0
        dq 3 dup 0
s_data: db '.data', 0, 0, 0
        dd 0, 1000h, 0, HEADERS, 0, 0, 0, 0C0000040h
s_text: db '.text', 0, 0, 0
        dd 0, 0, 0, 0, 0, 0, 0, 60000020h
s_texts: db '.rdata', 0, 0
        dd 0, 0, 0, 0, 0, 0, 0, 40000040h
s_vars: db '.bss', 0, 0, 0, 0
        dd 0, 0, 0, 0, 0, 0, 0, 0C0000080h
exe_headers_end:

align 8
base:   file 'base.bin'
BASE_SIZE = $ - base                    ; up to here, it goes in every program
mother_text: file 'madre.adn'
MOTHER_SIZE = $ - mother_text
        db 0

align 8
state:                          ; what the first pass of a function moves and the second starts from again
token_state:
tok_ptr     dq ?
tok_val     dq ?
tok_big     dd ?, ?             ; 1 = K_NUM does not fit in tok_val
line        dd ?
tok         dd ?
tok_len     dd ?
tok_line    dd ?
prev_line   dd ?
token_end:
nvars       dd ?, ?
nwrites     dd ?, ?
texts_len   dd ?
next_slot   dd ?
nargs       dd ?
nrefs       dd ?
exits       dd ?                ; TAG and TGA seen
pushes      dd ?
nentries    dd ?
known_from  dd ?
njournal    dd ?
nborn       dd ?
loops       dd ?
nsites      dd ?
records_seen dd ?
nloops      dd ?
file_reads  dd ?                ; how many times some file is looked at, and changed or waited for
file_writes dd ?
state_end:
state_kept rb state_end - state
state_trial rb state_end - state
token_peek rb token_end - token_state
token_label rb token_end - token_state
align 8
records     dq ?                ; see relacion.inc
peek_source dq ?
gates       dq ?                ; see puerta.inc
accs        dq ?
kinds       dq ?
walks       dq ?                ; see restos.inc
walk_counter dq ?
comma_head  dq ?                ; see comas.inc
comma_data  dq ?
comma_num   dq ?
comma_top   dq ?
comma_limit dq ?
comma_limit_val dq ?
comma_turn  dd ?
comma_end   dd ?
comma_step  dd ?
comma_way   dd ?
comma_square dd ?
comma_slot  dd ?
comma_never dd ?
comma_reg   dd ?
comma_d_slot dd ?
comma_parts dd ?
comma_first dd ?                ; the first word of the turn
comma_asks  dd ?                ; 1 = the question is in the condition
comma_open  dd ?                ; 1 = the condition does not say where d ends
comma_denied dd ?
mag_now     dq ?                ; largest size of the value just computed
left_mag    dq ?
granted     dq ?
step        dq ?
counter_at  dq ?
counter_end dq ?
gate_mark   dq ?
trial_code  dq ?
trial_source dq ?
let_code    dq ?                ; where the code of a Z starts
left_code   dq ?                ; where the code of a comparison starts
alu_start   dq ?                ; last addition, subtraction or comparison
alu_end     dq ?
alu_val     dq ?
flags_end   dq ?                ; the flags there are those of register flags_of
first_at    dq ?
last_at     dq ?
last_bo     dq ?
try_first   dq ?
try_last    dq ?
factor_at   dq ?
stop_at     dq ?
entries     dq ?                ; see espejo.inc
journal     dq ?                ; operations brought back while learning: order, weight
wants       dq ?                ; times each operation is brought back
uses        dq ?                ; weight of each variable (even) and operation (odd)
sites       dq ?                ; see enteros.inc
site        dq ?                ; the last one
regs        dq ?                ; register of each one
epoch       dq ?
last_value  dq ?
value_now   dq ?                ; number of the value just computed
left_value  dq ?
right_val   dq ?
cost_now    dd ?
left_cost   dd ?
sum_type    dd ?                ; of the operation being compiled
right_kind  dd ?
first_len   dd ?
last_len    dd ?
try_first_len dd ?
try_last_len dd ?
factor_len  dd ?
run_first   dd ?
run_last    dd ?
terms_seen  dd ?
operands    dd ?
composed    dd ?
peek_left   dd ?
finding     dd ?                ; 1 = first pass
nrecords    dd ?
nsplits     dd ?                ; see totales.inc
splits      dd MAX_SPLITS * 2 dup ?
bounding    dd ?                ; 1 = following sizes, see puerta.inc
unsafe      dd ?                ; something may pass the small numbers with the size granted...
never       dd ?                ; ... or with any
trusted     dd ?                ; 1 = writing the copy that does not look
write_kind  dd ?
let_refs    dd ?
outer_limit dd ?
counter_way dd ?
loop_depth  dd ?
naccs       dd ?
nwalks      dd ?
walk_setup  dd ?
rest_prev   dd ?
rest_prev2  dd ?
rest_after  dd ?
walk_nth    dd ?
walk_known  dd ?
walk_places rq WALK_PLACES
flags_of    dd ?
alu_op      dd ?
alu_kind    dd ?
loop_id     dd ?                ; loop being compiled; 0 = none
turn_depth  dd ?                ; and depth of its sentences
mark_slot   dd ?
nplaces     dd ?
regs_taken  dd ?
learning    dd ?
align 8
stack_limit dq ?
nest_out    dq ?                ; see nidos.inc
skipped_end dq ?
key_link    dq ?
nested      dd ?
race_gate   dd ?                ; see suerte.inc
racers      dd ?
ngenes      dd ?                ; from here on, see madre.inc
npool       dd ?
letters     dd ?
ndna        dd ?
ncells      dd ?
family      dd ?
told        dd ?
drawings    dd ?                ; how many the child shows
nfacts      dd ?                ; from here on, see asocia.inc
tried       dd ?
old_tried   dd ?
kept        dd ?
old_kept    dd ?
kept_room   dd ?
new_from    dd ?
assoc_depth dd ?
pass        dd ?
walk_last   dd ?
walk_loop   dd ?
walk_free   dd ?
walk_deep   dd ?
walk_fix    dd ?
shape_line  dd ?
ndata       dd ?
nable       dd ?
genome      dd ?                        ; 1 = the data are the genes of a living being (genoma.inc)
ring        dd ?                        ; 1 = with the code of the mitochondria
amino_count dd AMINOS dup ?
asks        dd 64 dup ?
says        db 64 dup ?
again       dd ?
child_type  dd ?
name_len    dd ?
align 8
luck        dq ?
turns       dq ?
genes       dq ?
dna         dq ?
cells       dq ?
knows       dq ?
seen        dq ?
facts       dq ?
held        dq ?
held_end    dq ?
hold_base   dq ?
new_val     dq ?
new_kind    dq ?
whole       rq 2
two_rows    rq 4
share_start dq ?
walk_bits   dq ?
vary        dq ?
digit       db ?
            rb 7
body_at     dq ?
parent_size dq ?
parent_name dq ?
family_name dq ?
parent_1    rq 3
parent_2    rq 3
found_file  rb 600
pool        dq ?
shape_ptr   dq ?
strand      dq ?
items       dq ?
able        dq ?
child       dq ?
proteins    dq ?
numbers     dq ?
child_len   dq ?
child_room  dq ?
plain       dq ?
plain_len   dq ?
child_name  dq ?
nests       dd ?
nest_ids    dd ?
zero_word   dd ?                ; always 0
noise       dd ?                ; see is_noisy
noise_before dd ?
ncard_rows  dd ?                ; from here on, see placa_compilador.inc
ncard_funcs dd ?
ncard_calls dd ?
ncard_vars  dd ?
card_which  dd ?
card_loops  dd ?
card_tags   dd ?
card_mark   dd ?
card_kind   dd ?
card_rank   dd ?
whole_kind  dd ?                ; placa_matrices.inc
whole_temps dd ?
whole_pins  dd ?
whole_last  dd ?
whole_op    dd ?
whole_left_one dd ?
whole_right_one dd ?
whole_len   dd ?
whole_gate  dd ?
whole_counts rd 16
card_own    dd ?
card_sites  dd ?
card_id     dd ?
card_inner  dd ?
card_calling dd ?
card_since  dd ?
card_price  dd ?
card_nargs  dd ?
ncard_table dd ?
align 8
card_rows   dq ?
card_funcs  dq ?
card_calls  dq ?
card_vars   dq ?
card_aside  dq ?
card_start  dq ?
whole_name  dq ?
card_heads  dq ?
card_table  dq ?
card_heads_end dq ?
card_stack  dq ?
card_bytes  dq ?
nhired      dd ?                ; from here on, see cortes.inc
ncuts       dd ?
ncut_uses   dd ?
cut_able    dd ?
cut_skip    dd ?
cut_heavy   dd ?                ; 1 = there are loops or calls inside
cut_step    dd ?
cut_way     dd ?
cut_line    dd ?
cut_body_line dd ?
cut_after   dd ?
cut_limit_len dd ?
cut_id      dd ?
cut_totals  dd ?
align 8
hired_names dq ?
cut_room    dq ?
nest_types  dq ?
cut_uses    dq ?
cut_list    dq ?
cut_from    dq ?
cut_to      dq ?
cut_body    dq ?
cut_counter dq ?
cut_limit   dq ?
cut_end     dq ?
cut_total   dq ?
cut_helpers dq ?
cut_helpers_len dq ?
cut_places  dq ?
cut_places_len dq ?
in_struct   dd ?
skipped_len dd ?
nest_digits rb 16
nest_name   rb 2
shown_rows  dd ?
map_words   dd ?
map_comma   dd ?
map_type    dd ?
file_waits  dd ?                ; 1 = the program waits for some file
has_crew    dd ?                ; 1 = the program has rowers or greetings
box_asked   dd ?                ; type of the argument that is being read
any_structs dd ?                ; 1 = there are lists or matrices in the source
name_count  dd ?                ; see atajos.inc
names_done  dd ?
turn_way    dd ?
turn_len    dd ?
turn_blen   dd ?
turn_slen   dd ?
half_line   dd ?
half_blen   dd ?
sym_bad     dd ?
sym_count   dd ?
align 8
sym_nodes   rb 24*SYM_CAP
turn_name   dq ?
space_at    dq ?                ; the last space written by V
turn_bound  dq ?
turn_step   dq ?
half_inner  dq ?
half_outer  dq ?
half_body   dq ?
name_list   rb 16*MAX_NAMES
out_handle  dq ?
in_name     dq ?
out_name    dq ?
src         dq ?
src_len     dq ?
code        dq ?
code_cap    dq ?
texts       dq ?
vars        dq ?
funcs       dq ?
args        dq ?
refs        dq ?                ; variables read, in order
writes      dq ?                ; variables written, in order
func        dq ?                ; function being compiled
load_start  dq ?
load_end    dq ?
load_val    dq ?
cmp_end     dq ?                ; end of the last comparison emitted
moved       dd ?, ?
argc        dd ?
old_cp      dd ?
load_kind   dd ?
nfuncs      dd ?
total_funcs dd ?
depth       dd ?
data_end    dd ?
text_size   dd ?
texts_rva   dd ?
vars_rva    dd ?
file_size   dd ?
counts      dq ?                ; sizes of the rows of a literal, by depth
last_var    dq ?                ; last variable loaded
s_slot      dd ?                ; structure being declared
s_type      dd ?
s_dims      dd ?
owned       db ?                ; the last structure came from a call: nobody else has it
is_main     db ?
closed      db ?
digits      rb 16
digits_end:

section '.idata' import data readable writeable
        dd 0, 0, 0, rva kernel_name, rva kernel_table
        dd 0, 0, 0, rva shell_name, rva shell_table
        dd 0, 0, 0, 0, 0
macro imports_of table, [name] {
  common
    table:
  forward
    name dq rva n_#name
  common
    dq 0
  forward
    align 2
    n_#name dw 0
    db `name, 0 }
align 8
imports_of kernel_table, GetStdHandle, WriteFile, ReadFile, CreateFileW, CloseHandle, GetFileSizeEx, \
           VirtualAlloc, GetConsoleOutputCP, SetConsoleOutputCP, GetCommandLineW, ExitProcess, \
           CreateThread, WaitForSingleObject, GetActiveProcessorCount, GetFileAttributesW, WideCharToMultiByte, \
           FindFirstFileW, FindNextFileW, FindClose
align 8
imports_of shell_table, CommandLineToArgvW
kernel_name db 'KERNEL32.DLL', 0
shell_name  db 'SHELL32.DLL', 0
