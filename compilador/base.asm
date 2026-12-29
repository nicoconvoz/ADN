; ADN runtime base. Assembled as a raw image and copied by the compiler into every program it writes.
;
; Layout: one data part (table, imports, messages; read/write) and one code part (read/execute). Both keep
; the addresses they have here, so the compiler only reads the table to know where each routine is.
;
; Register contract with the generated code:
;   rbx = start of the zeroed area (runtime state first, then one slot per variable)
;   r12 = start of the program's texts
;   rax = value being computed (integers as grandes.inc says); rcx, rdx, r8-r11 are scratch
; Texts are a pointer to: qword length, bytes (UTF-8).
; Generated code pushes freely, so every routine that calls Windows aligns the stack itself.

format binary
use64
org 1000h

; Runtime state, relative to rbx
OUTLEN  = 0
HOUT    = 8
HIN     = 16
HERR    = 24
OUTCON  = 32
INCON   = 40
OLDCP   = 48
HHEAP    = 56
INPOS   = 64
INEND   = 72
MOVED   = 80
LINE    = 88
ATOP    = 96                    ; arena of big numbers (grandes.inc): first free byte
AEND    = 104                   ; end of the usable part
ABASE   = 112
ALIMIT  = 120
; 136 = what the processor has (matrices.inc)
BIG_DEF = 128                   ; 1 = the grid being made starts with a big number
NUMEND  = 160                   ; digits are written backwards from here (a 64-bit value needs 20)
TEXTTO  = 168                   ; not 0 = what is shown does not go out: it is written there, and this moves on
FILEOUT = 176                   ; not 0 = what is shown goes to a file (archivos.inc), and this is where it went before,
FILECON = 192                   ; if that was a console,
FILELINE = 200                  ; the line
FILENAME = 208                  ; and the label
SEEN    = 216                   ; what is known of each file, for who waits for one
CABIN   = 224                   ; the work that is being done here, and the boxes of greetings that it made (remeros.inc)
MADE    = 232
HAND    = 240                   ; the works that a rower took and did not start,
DONE    = 248                   ; the ones that it finished and did not hand in,
OWES    = 256                   ; 1 = it hired in a loop and owes a greeting
MATE    = 264                   ; another cabin that took several in this trip
RESTING = 184                   ; unions that were given back and wait for the next one (uniones.inc)
TALLY   = 272                   ; how many works it did
GAVE    = 280                   ; the last part of a loop that it gave, until somebody takes it (cortes.inc)
OUTBUF  = 288
OUTCAP  = 65536                 ; criterion, not a measurement
INBUF   = OUTBUF + OUTCAP
INCAP   = 4096
WIDEBUF = INBUF + INCAP
WIDECAP = 1024                  ; UTF-16 units; at most 3 UTF-8 bytes each, so they fit in INCAP
STATE   = WIDEBUF + WIDECAP*2

; Table read by the compiler (dwords, same order as base.inc)
table:
        dd code_start
        dd image_end
        dd STATE
        dd imports, imports_end - imports
        dd iat, iat_end - iat
        dd rt_init, rt_exit
        dd rt_int, rt_text, rt_log, rt_space, rt_line
        dd rt_read_int, rt_read_text, rt_read_log
        dd rt_div, rt_rem, rt_compare, rt_text_eq
        dd rt_free, rt_keep, rt_list, rt_append, rt_drop, rt_shape, rt_grid
        dd rt_key, rt_key1, rt_get, rt_get1, rt_set, rt_copy, rt_size, rt_dim, rt_show
        dd rt_hold, rt_lower, rt_big_add, rt_big_sub, rt_big_mul, rt_append_int, rt_set_int, rt_grid_int, rt_math
        dd rt_map, rt_map_add, rt_map_drop, rt_map_ask, rt_map_put
        dd rt_union, rt_join_new, rt_join, rt_piece, rt_union_eq, rt_union_text, rt_union_is
        dd rt_read_dec, rt_dec_div, rt_times, rt_whole, rt_text_dec
        dd rt_root, rt_digits, rt_get_dec, rt_set_dec, rt_append_dec, rt_split_add, rt_split_end
        dd rt_root_of
        dd rt_image, rt_listen
        dd rt_hold_text, rt_lower_text, rt_append_text, rt_set_text, rt_grid_text
        dd waits, rt_file_read, rt_file_piece, rt_file_list, rt_file_size, rt_file_drop, rt_file_open, rt_file_shut, rt_lines
        dd rt_file_wait
        dd crew_on, rt_give, rt_row, rt_hire, rt_answer, rt_row_count, rt_row_wait, rt_box, rt_say, rt_heard, rt_greeting
        dd rt_venn, rt_order, rt_some
        dd rt_hire_more, rt_greet, rt_calm, rt_taken, rt_hire_part, crew_room, rt_letters
        dd rt_hire_card

align 8
imports:
        dd names_list, 0, 0, kernel_name, iat
        dd 0, 0, 0, 0, 0
imports_end:

macro api_list [name] {
  common
    names_list:
  forward
    dq n_#name
  common
    dq 0
    iat:
  forward
    name dq n_#name
  common
    dq 0
    iat_end:
  forward
    align 2
    n_#name dw 0
    db `name, 0
}
align 8
api_list GetStdHandle, GetFileType, WriteFile, ReadFile, ReadConsoleW, WideCharToMultiByte, \
         GetConsoleOutputCP, SetConsoleOutputCP, GetProcessHeap, HeapAlloc, HeapReAlloc, HeapFree, ExitProcess, \
         VirtualAlloc, GlobalMemoryStatusEx, LoadLibraryA, GetProcAddress, GetLastError, CreateFileW, CloseHandle, \
         GetFileSizeEx, SetFilePointerEx, GetFileAttributesExW, DeleteFileW, MultiByteToWideChar, GetFullPathNameW, \
         FindFirstChangeNotificationW, FindNextChangeNotification, FindCloseChangeNotification, WaitForSingleObject, \
         GetTickCount64, CreateThread, AcquireSRWLockExclusive, ReleaseSRWLockExclusive, SleepConditionVariableSRW, \
         WakeConditionVariable, GetActiveProcessorCount, GetEnvironmentVariableA, \
         GetModuleFileNameW, MoveFileExW
kernel_name db 'KERNEL32.DLL', 0

macro message name, text {
  local .e
  name db text
  .e:
  name#_len = .e - name
}
message m_line,     'Error en la línea '
message m_zero,     'división por cero'
message m_not_int,  'se esperaba un entero'
message m_not_dec,  'se esperaba un número'
message m_not_log,  'se esperaba si o no'
message m_no_input, 'se terminó la entrada'
message m_memory,   'no alcanza la memoria'
message m_place,    'no existe ese lugar'
message m_fixed,    'esa lista tiene tamaño fijo'
message m_empty,    'la lista está vacía'
message m_size,     'el tamaño tiene que ser mayor que cero'
message m_match,    'las formas no coinciden'
message m_none,     'esa pregunta no tiene respuesta'
message m_many,     'esa pregunta tiene más de una respuesta'
message m_other,    'la respuesta es de otro tipo'
message m_piece,    'ese pedazo es de otro tipo'
message m_negative, 'no hay raíz par de un número negativo'
message m_nested,   'la raíz de una suma de raíces todavía no está'
message m_index,    'el índice de una raíz tiene que ser un entero o una fracción, mayor que cero'
message m_digits,   'la cantidad de cifras no puede ser negativa'
message m_window,   'Windows no deja abrir la ventana'
message m_past,     'el tiempo no puede ser negativo'
message m_no_file,  'no existe el archivo '
message m_busy,     'otro programa está usando el archivo '
message m_file,     'Windows no deja usar el archivo '
message m_no_room,  'no se pudo escribir en el archivo'
message m_silent,   'no hay saludos, y ya nadie puede mandar uno'
message m_minus,    '-'
message m_point,    '.'
message m_open,     '('
message m_close,    ')'
message m_over,     '/'
message m_plus,     '+'
message m_root,     '√'
message m_times,    '*'
message m_raised,   '^('
message m_colon,    ': '
message m_prompt,   '? '
message m_yes,      'si'
message m_no,       'no'
message m_space,    ' '
message m_newline,  10
align 8
win dq 0                        ; all that belongs to the window (ventana.inc), 0 = none was needed
win_told dq 0                   ; 1 = the program knows that it was closed
waits   dq 0                    ; 1 = the program waits for some file: the compiler writes it here
image_len dq 0                  ; from the table, bytes of the program before its variables
; The crew (remeros.inc). The compiler writes the first two, and a lock in each place of owner_counts
crew_on dq 0                    ; 1 = the program has rowers or greetings
crew_area dq 0                  ; bytes of a cabin
        dq ..owner_1, ..owner_2, ..owner_3, 0
crew_gate dq 0                  ; the lock of all that follows
crew_first dq 0                 ; works in line
crew_last dq 0
crew_queued dq 0
crew_room dq 0                  ; the sluice: how many processors, less who computes and less the works in line. It goes up when
                                ; one of those leaves and down when it comes, always; the loops that can be cut read it in each turn.
                                ; It is next to what changes with it
crew_awake dq 0                 ; who is computing, counting the ones called that did not arrive yet
crew_called dq 0
crew_owed dq 0                  ; how many cabins owe a greeting
crew_seen dq 0                  ; the cabin that started the last trip and still computes
door_bell dq 0                  ; a door that is opening, for who sleeps by this bell: meanwhile,
door_who dq 0                   ; this cabin works,
door_from dq 0                  ; and it had done these works
        rb 64                   ; the rowers read these after each work: nothing that changes often is next to them
crew_code dq 0                  ; the function of the last works that were taken,
crew_load dq 0                  ; how many of them go in a trip,
crew_fit dq 0                   ; and how many were done while a door opened
        rb 64
crew_mates dq 0                 ; the cabins in a trip with several works
crew_rung dq 0                  ; of the called ones, those that sleep
crew_idle dq 0                  ; rowers without work
crew_most dq 0                  ; how many can be awake
crew_outside dq 0               ; who waits for something that does not depend on the others
crew_captain rb 104             ; the main program, as a work: J_VALUES bytes
crew_mute dq 0                  ; who sleeps until somebody greets
crew_bell dq 0
crew_main dq 0
crew_texts dq 0
crew_name db 'ADN_REMEROS', 0
align 8
card_gate dq 0                  ; the card (placa.inc): who uses it,
card dq 0                       ; what belongs to it, 0 = nobody asked for it yet,
card_held dq 0                  ; and the rows with works that wait for it
align 8
t_yes:  dq 2
        db 'si'
align 8
t_no:   dq 2
        db 'no'

align 1000h
code_start:

macro enter_api { push rbp
  mov rbp, rsp
  and rsp, -16
  sub rsp, 64 }
macro leave_api { leave
  ret }

rt_init:
        enter_api
        mov ecx, -11
        call [GetStdHandle]
        mov [rbx+HOUT], rax
        mov rcx, rax
        call [GetFileType]
        cmp eax, 2                      ; FILE_TYPE_CHAR
        sete byte [rbx+OUTCON]
        mov ecx, -10
        call [GetStdHandle]
        mov [rbx+HIN], rax
        mov rcx, rax
        call [GetFileType]
        cmp eax, 2
        sete byte [rbx+INCON]
        mov ecx, -12
        call [GetStdHandle]
        mov [rbx+HERR], rax
        call [GetProcessHeap]
        mov [rbx+HHEAP], rax
        call [GetConsoleOutputCP]
        mov [rbx+OLDCP], rax
        mov ecx, 65001
        call [SetConsoleOutputCP]
        leave
        lea rcx, [table]
        mov rax, rbx
        sub rax, rcx
        mov [image_len], rax
        cmp [crew_on], 0
        je arena_init
        call crew_init
        jmp arena_init

; ecx = exit code
rt_exit:
        enter_api
        mov [rsp+40], rcx
        call rt_flush
        cmp dword [rsp+40], 0
        jne .leave
        call crew_finish
        call win_end
.leave: mov ecx, [rbx+OLDCP]            ; leave the console as it was
        test ecx, ecx
        jz .out
        call [SetConsoleOutputCP]
.out:   mov ecx, [rsp+40]
        call [ExitProcess]

rt_flush:
        enter_api
        mov r8, [rbx+OUTLEN]
        test r8, r8
        jz .end
        mov rcx, [rbx+HOUT]
        lea rdx, [rbx+OUTBUF]
        lea r9, [rbx+MOVED]
        mov qword [rsp+32], 0
        call [WriteFile]
        mov qword [rbx+OUTLEN], 0
        cmp qword [rbx+FILEOUT], 0
        je .end
        test eax, eax
        jz file_full
.end:   leave_api

; Whole lines go out, so the ones of other cabins do not get in the middle; a longer one than all the room, as it is.
flush_lines:
        cmp [crew_on], 0
        je rt_flush
        mov rcx, [rbx+OUTLEN]
        cmp qword [rbx+FILEOUT], 0
        jne rt_flush
.back:  dec rcx
        js .none
        cmp byte [rbx+rcx+OUTBUF], 10
        jne .back
        inc rcx
        push rsi
        push rdi
        mov rsi, [rbx+OUTLEN]
        sub rsi, rcx                    ; what stays
        mov [rbx+OUTLEN], rcx
        push rcx
        call rt_flush
        pop rcx
        mov [rbx+OUTLEN], rsi
        xchg rcx, rsi
        lea rsi, [rbx+rsi+OUTBUF]
        lea rdi, [rbx+OUTBUF]
        rep movsb
        pop rdi
        pop rsi
        ret
.none:  cmp qword [rbx+OUTLEN], OUTCAP
        je rt_flush
        ret

; rdx = bytes, rcx = count
rt_write:
        push rsi
        push rdi
        mov rsi, rdx
        mov rdi, [rbx+TEXTTO]
        test rdi, rdi
        jnz .aside
.more:  test rcx, rcx
        jz .end
        mov eax, OUTCAP
        sub rax, [rbx+OUTLEN]
        jnz .room
        push rcx
        call flush_lines
        pop rcx
        jmp .more
.room:  cmp rax, rcx
        cmova rax, rcx
        lea rdi, [rbx+OUTBUF]
        add rdi, [rbx+OUTLEN]
        add [rbx+OUTLEN], rax
        sub rcx, rax
        xchg rcx, rax
        rep movsb
        mov rcx, rax
        jmp .more
.aside: add [rbx+TEXTTO], rcx           ; in whole qwords: there is room for them, and they can be read
        add rcx, 7
        shr rcx, 3
        cmp rcx, 8                      ; criterion: starting a rep costs as much as several of these
        ja .long
.short: dec rcx
        js .end
        mov rax, [rsi+rcx*8]
        mov [rdi+rcx*8], rax
        jmp .short
.long:  rep movsq
.end:   pop rdi
        pop rsi
        ret

TENTH = 0CCCCCCCCCCCCCCCDh       ; 2^67 / 10, rounded up
rt_int:
        test al, 1
        jnz show_big
        sar rax, 2
show_small:                             ; rax = plain number
        push rdi
        lea rdi, [rbx+NUMEND]
        mov r8, rax
        test rax, rax
        jns .digits
        neg rax                         ; the minimum stays the same and is right as unsigned
.digits:
        mov r9, TENTH
.next:  mov rcx, rax                    ; a tenth of any 64 bits: multiplying is much faster than dividing
        mul r9
        shr rdx, 3
        mov rax, rdx
        lea rdx, [rdx+rdx*4]
        add rdx, rdx
        sub ecx, edx                    ; the last digit
        add cl, '0'
        dec rdi
        mov [rdi], cl
        test rax, rax
        jnz .next
        test r8, r8
        jns .write
        dec rdi
        mov byte [rdi], '-'
.write: mov rdx, rdi
        lea rcx, [rbx+NUMEND]
        sub rcx, rdi
        pop rdi
        jmp rt_write

rt_text:
        mov rcx, [rax]
        lea rdx, [rax+8]
        jmp rt_write

rt_log:
        test eax, eax
        lea rdx, [m_yes]
        lea rax, [m_no]
        cmovz rdx, rax
        mov ecx, 2
        jmp rt_write

rt_space:
        lea rdx, [m_space]
        mov ecx, 1
        jmp rt_write

; End of a V sentence. A console sees each line at once; files and pipes are written in blocks.
rt_line:
        lea rdx, [m_newline]
        mov ecx, 1
        call rt_write
        cmp byte [rbx+OUTCON], 0
        jne rt_flush
        ret

; r8d = source line, rdx = message, ecx = its length. Does not return.
rt_fail:
        push rcx
        push rdx
        push r8
        mov qword [rbx+TEXTTO], 0
        call rt_flush
        mov rax, [rbx+HERR]
        mov [rbx+HOUT], rax
        lea rdx, [m_line]
        mov ecx, m_line_len
        call rt_write
        pop rax
        call show_small
        lea rdx, [m_colon]
        mov ecx, m_colon_len
        call rt_write
        pop rdx
        pop rcx
        call rt_write
        lea rdx, [m_newline]
        mov ecx, 1
        call rt_write
        mov ecx, 1
        jmp rt_exit

macro fail text { lea rdx, [text]
  mov ecx, text#_len
  jmp rt_fail }

; rax, rcx = texts -> rax = 1 if equal. By whole qwords, which can always be read; of the last one, only what is text.
rt_text_eq:
        mov r8, [rax]
        cmp r8, [rcx]
        jne .no
.next:  add rax, 8
        add rcx, 8
        sub r8, 8
        jb .last
        mov rdx, [rax]
        cmp rdx, [rcx]
        je .next
.no:    xor eax, eax
        ret
.last:  add r8, 8
        jz .yes
        mov rdx, [rax]
        xor rdx, [rcx]
        mov ecx, r8d
        neg ecx
        shl ecx, 3
        shl rdx, cl                     ; by 64 less its bits
        test rdx, rdx
        jnz .no
.yes:   mov eax, 1
        ret

; Refills the input buffer. rax = bytes available, 0 at the end of the input.
rt_fill:
        enter_api
        mov qword [rbx+MOVED], 0
        mov rcx, [rbx+HIN]
        lea r9, [rbx+MOVED]
        mov qword [rsp+32], 0
        cmp byte [rbx+INCON], 0
        jne .console
        lea rdx, [rbx+INBUF]
        mov r8d, INCAP
        call [ReadFile]
        mov eax, [rbx+MOVED]
        jmp .got
.console:                               ; ReadFile loses accents on a console
        lea rdx, [rbx+WIDEBUF]
        mov r8d, WIDECAP
        call [ReadConsoleW]
        mov r9d, [rbx+MOVED]
        xor eax, eax
        test r9d, r9d
        jz .got
        cmp word [rbx+WIDEBUF], 1Ah     ; Ctrl+Z
        je .got
        mov ecx, 65001
        xor edx, edx
        lea r8, [rbx+WIDEBUF]
        lea rax, [rbx+INBUF]
        mov [rsp+32], rax
        mov qword [rsp+40], INCAP
        mov qword [rsp+48], 0
        mov qword [rsp+56], 0
        call [WideCharToMultiByte]
.got:   mov eax, eax
        mov qword [rbx+INPOS], 0
        mov [rbx+INEND], rax
        leave_api

; rax = name of what is being read, r8d = line -> rax = the whole line, in the arena
rt_read_text:
        push rsi
        push rdi
        call read_line
        push rax
        mov rsi, rax
        mov rcx, [rax]
        add rcx, 7
        shr rcx, 3
        call arena_take
        mov rdi, rax
        xchg rax, [rsp]
        push rax
        call text_fill
        pop rax
        call free_text
        pop rax
        pop rdi
        pop rsi
        ret

; The same in a block of the system, which has to be given back. Keeps r8d.
read_line:
        push rsi
        push rdi
        push r13
        push r14
        mov r14d, r8d
        cmp byte [rbx+INCON], 0
        je .start
        call rt_text
        lea rdx, [m_prompt]
        mov ecx, m_prompt_len
        call rt_write
.start: call rt_flush
        mov r13d, 64                    ; first capacity; doubles when full
        call .alloc
        xor edi, edi
.next:  mov rax, [rbx+INPOS]
        cmp rax, [rbx+INEND]
        jb .take
        call rt_fill
        test rax, rax
        jz .eof
        xor eax, eax
.take:  mov cl, [rbx+rax+INBUF]
        inc qword [rbx+INPOS]
        cmp cl, 10
        je .line
        cmp rdi, r13
        jb .store
        push rcx
        add r13, r13
        call .grow
        pop rcx
.store: mov [rsi+rdi+8], cl
        inc rdi
        jmp .next
.eof:   test rdi, rdi
        jz .none
.line:  test rdi, rdi
        jz .done
        cmp byte [rsi+rdi+7], 13
        jne .done
        dec rdi
.done:  mov [rsi], rdi
        mov rax, rsi
        mov r8d, r14d
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret
.none:  mov r8d, r14d
        fail m_no_input
.alloc: enter_api
        mov rcx, [rbx+HHEAP]
        xor edx, edx
        lea r8, [r13+8]
        call [HeapAlloc]
        jmp .check
.grow:  enter_api
        mov rcx, [rbx+HHEAP]
        xor edx, edx
        mov r8, rsi
        lea r9, [r13+8]
        call [HeapReAlloc]
.check: mov rsi, rax
        leave
        test rax, rax
        jz .full
        ret
.full:  mov r8d, r14d
        fail m_memory

; Reads a line and returns it without surrounding blanks: rsi = first byte, rdi = end, rax = the text
read_trimmed:
        call read_line
        lea rsi, [rax+8]
        mov rdi, rsi
        add rdi, [rax]
.left:  cmp rsi, rdi
        jae .end
        cmp byte [rsi], ' '
        ja .right
        inc rsi
        jmp .left
.right: cmp byte [rdi-1], ' '
        ja .end
        dec rdi
        jmp .right
.end:   ret

free_text:                              ; rax = text
        enter_api
        mov rcx, [rbx+HHEAP]
        xor edx, edx
        mov r8, rax
        call [HeapFree]
        leave_api

rt_read_int:
        push rsi
        push rdi
        push r13
        push r14
        mov r14d, r8d
        call read_trimmed
        mov r13, rax
        mov r8d, r14d
        xor r9d, r9d                    ; 1 = negative
        cmp rsi, rdi
        jae .bad
        cmp byte [rsi], '-'
        jne .digits
        inc r9d
        inc rsi
        cmp rsi, rdi
        jae .bad
.digits:
        mov rax, rsi
.next:  movzx ecx, byte [rax]
        sub ecx, '0'
        cmp ecx, 9
        ja .bad
        inc rax
        cmp rax, rdi
        jb .next
        call big_read
.ready: xchg rax, r13
        call free_text
        mov rax, r13
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret
.bad:   fail m_not_int

rt_read_log:
        push rsi
        push rdi
        push r13
        push r14
        mov r14d, r8d
        call read_trimmed
        mov r8d, r14d
        sub rdi, rsi
        cmp rdi, 2
        jne .bad
        xor r13d, r13d
        cmp word [rsi], 'no'
        je .ready
        inc r13d
        cmp word [rsi], 'si'
        jne .bad
.ready: call free_text
        mov eax, r13d
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret
.bad:   fail m_not_log

include 'estructuras.inc'
include 'grandes.inc'
include 'textos.inc'
include 'matrices.inc'
include 'calibre.inc'
include 'mapa.inc'
include 'uniones.inc'
include 'decimales.inc'
include 'raices.inc'
include 'capas.inc'
include 'ventana.inc'
include 'archivos.inc'
VOID_TYPE = 4
BOX_TYPE = 10000000h             ; in a type of adn.asm: how a cabin holds a box
include 'remeros.inc'
include 'placa.inc'
include 'venn.inc'

align 16
image_end:
