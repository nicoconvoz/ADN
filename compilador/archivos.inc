; Files: a label is a file, and it is read, written and waited for with the words of the structures. The label, reading a
; piece from any place and writing only what is new come from the files of Janax SO, also by Nicolas Astorga.
;
; What is written is what V would show, with the same end of line; reading takes that end away, so a text comes back as it was.
; Every file is opened letting the others read it, write it and delete it, and it is closed before the sentence ends.

; Of each file, when the program waits for some, there is a chain of:
N_NEXT  = 0
N_WHEN  = 8                     ; last time that it was written, 0 = it did not exist
N_BYTES = 16                    ; and then this is -1
N_PATH  = 24                    ; UTF-16, up to a zero
STILL_MS = 68                   ; how long a file has to be still to be taken as finished: the quarantine of Janax SO,
                                ; 67.803 ms measured there (percentile 99 of the pauses of who is writing)

; rax = label, r8d = line -> rax = its whole path, in the arena: UTF-16 up to a zero
file_path:
        push rsi
        push rdi
        push r13
        push r14
        mov r14d, r8d
        mov rsi, rax
        mov rcx, [rax]                  ; a byte gives one unit at most
        add rcx, 4
        shr rcx, 2
        call arena_take
        mov rdi, rax
        enter_api
        mov ecx, 65001
        xor edx, edx
        lea r8, [rsi+8]
        mov r9, [rsi]
        mov [rsp+32], rdi
        mov [rsp+40], r9
        call [MultiByteToWideChar]
        mov word [rdi+rax*2], 0
        mov rcx, rdi
        xor edx, edx
        xor r8d, r8d
        xor r9d, r9d
        call [GetFullPathNameW]
        leave
        mov r13d, eax
        mov rax, rdi
        test r13d, r13d
        jz .end                         ; no label: nothing is called that
        lea rcx, [r13+7]
        shr rcx, 2
        mov r8d, r14d
        call arena_take
        mov rsi, rax
        enter_api
        mov rcx, rdi
        mov edx, r13d
        lea r8, [rsi+8]
        xor r9d, r9d
        call [GetFullPathNameW]
        leave
        lea rdx, [rsi+8]
        cmp eax, 248                    ; what Windows takes without asking for it in another way
        jb .short
        cmp dword [rdx], 5C005Ch        ; already in another way
        je .short
        mov rax, 5C003F005C005Ch        ; \\?\
        mov [rsi], rax
        mov rdx, rsi
.short: mov rax, rdx
.end:   mov r8d, r14d
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rax = label, ecx = access, edx = what to do if it exists or not, r8d = line -> rax = the file, open. Keeps r8d.
file_open:
        push rsi
        push rdi
        push r13
        push r14
        mov esi, ecx
        mov edi, edx
        mov r13, rax
        mov r14d, r8d
        call file_path
        enter_api
        mov rcx, rax
        mov edx, esi
        mov r8d, 7                      ; the others can read it, write it and delete it
        xor r9d, r9d
        mov [rsp+32], rdi
        mov qword [rsp+40], 80h
        mov [rsp+48], r9
        call [CreateFileW]
        leave
        mov r8d, r14d
        cmp rax, -1
        je .bad
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret
.bad:   mov rax, r13
; rax = label, r8d = line: the program ends saying why Windows said no
file_fail:
        mov rsi, rax
        mov r14d, r8d
        enter_api
        call [GetLastError]
        leave
        lea r13, [m_file]
        mov edi, m_file_len
        lea rcx, [m_busy]
        mov edx, m_busy_len
        cmp eax, 32
        cmove r13, rcx
        cmove edi, edx
        cmp eax, 2
        je .none
        cmp eax, 3
        je .none
        cmp eax, 123
        jne .known
.none:  lea r13, [m_no_file]
        mov edi, m_no_file_len
.known: mov rcx, [rsi]
        add rcx, rdi
        mov r8d, r14d
        call aside_start
        push rcx
        mov rdx, r13
        mov ecx, edi
        call rt_write
        mov rax, rsi
        call rt_text
        pop rcx
        call aside_end
        lea rdx, [rax+8]
        mov rcx, [rax]
        mov r8d, r14d
        jmp rt_fail

; rax = label, rcx = first byte, from 0, rdx = how many at most, r8d = line -> rax = a text in the arena, with room for one
; more qword. The end of the file ends it too.
file_load:
        push rbp
        mov rbp, rsp
        push rsi
        push rdi
        push r13
        push r14
        push r15
        and rsp, -16
        sub rsp, 64
        mov r15d, r8d
        mov r14, rax
        mov [rsp+40], rcx
        mov [rsp+48], rdx
        mov ecx, 80000000h              ; GENERIC_READ
        mov edx, 3                      ; OPEN_EXISTING
        call file_open
        mov r13, rax
        mov rcx, rax
        lea rdx, [rsp+56]
        call [GetFileSizeEx]
        test eax, eax
        jz .bad
        mov rdi, [rsp+56]
        xor eax, eax
        sub rdi, [rsp+40]
        cmovb rdi, rax
        cmp rdi, [rsp+48]
        cmova rdi, [rsp+48]
        lea rcx, [rdi+15]
        shr rcx, 3
        mov r8d, r15d
        call arena_take
        mov rsi, rax
        mov qword [rsi], 0
        mov rdx, [rsp+40]
        test rdx, rdx
        jz .next
        mov rcx, r13
        xor r8d, r8d
        xor r9d, r9d
        call [SetFilePointerEx]
.next:  mov r8, rdi
        sub r8, [rsi]
        jz .done
        mov eax, 40000000h              ; it counts them with 32 bits
        cmp r8, rax
        cmova r8, rax
        mov rcx, r13
        mov rdx, [rsi]
        lea rdx, [rsi+rdx+8]
        lea r9, [rsp+56]
        mov qword [rsp+32], 0
        call [ReadFile]
        test eax, eax
        jz .bad
        mov eax, [rsp+56]
        add [rsi], rax
        test eax, eax
        jnz .next
.done:  mov rcx, r13
        call [CloseHandle]
        mov rax, rsi
        mov r8d, r15d
        lea rsp, [rbp-40]
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        pop rbp
        ret
.bad:   mov rax, r14
        mov r8d, r15d
        jmp file_fail

; The same with the whole file, without the mark that some editors write at its start
file_all:
        xor ecx, ecx
        or rdx, -1
        call file_load
        cmp qword [rax], 3
        jb .end
        mov ecx, [rax+8]
        shl ecx, 8
        cmp ecx, 0BFBBEF00h
        jne .end
        push rsi
        push rdi
        mov rcx, [rax]
        sub rcx, 3
        mov [rax], rcx
        lea rdi, [rax+8]
        lea rsi, [rax+11]
        rep movsb
        pop rdi
        pop rsi
.end:   ret

; rax = label, r8d = line -> rax = all that it says, in the arena, without its last end of line
rt_file_read:
        call file_known
        call file_all
        mov rcx, [rax]
        test rcx, rcx
        jz .end
        cmp byte [rax+rcx+7], 10
        jne .end
        dec rcx
        jz .cut
        cmp byte [rax+rcx+7], 13
        jne .cut
        dec rcx
.cut:   mov [rax], rcx
.end:   ret

; rcx = label, rdx = first byte, from 1, rax = how many, r8d = line -> rax = what there is of that, in the arena
rt_file_piece:
        test dl, 1
        jnz .far
        test rdx, rdx
        jle no_place
        test al, 1
        jz .count
        bt qword [rax-1], SIGN_BIT
        jc no_place
        mov rax, 7FFFFFFFFFFFFFFCh
.count: test rax, rax
        js no_place
        sar rax, 2
        sar rdx, 2
        dec rdx
.load:  push rax
        push rdx
        mov rax, rcx
        call file_known
        pop rcx
        pop rdx
        jmp file_load
.far:   bt qword [rdx-1], SIGN_BIT      ; no file gets there
        jc no_place
        xor eax, eax
        xor edx, edx
        jmp .load

; rax = label, ecx = type, r8d = line -> rax = a new list: its lines, or the numbers, or si and no, that there are between
; blanks
rt_file_list:
L_LIST = 48                     ; below rbp
L_MARK = 56
L_WORK = 64
        push rbp
        mov rbp, rsp
        push rsi
        push rdi
        push r13
        push r14
        push r15
        sub rsp, 40
        mov r15d, r8d
        mov r14d, ecx
        mov rcx, [rbx+ATOP]
        mov [rbp-L_MARK], rcx
        call file_known
        mov rsi, rax
        mov qword [rbp-L_LIST], 0
        lea rdx, [rbp-L_LIST]
        call rt_list
        mov rax, rsi
        mov r8d, r15d
        call file_all
        mov rcx, [rbx+ATOP]
        mov [rbp-L_WORK], rcx
        lea rsi, [rax+8]
        mov r13, rsi
        add r13, [rax]                  ; where it ends
.next:  mov rcx, [rbp-L_WORK]
        mov [rbx+ATOP], rcx
        mov r8d, r15d
        cmp r14d, 2
        jne .blank
        cmp rsi, r13
        jae .end
        mov rdi, rsi
.look:  cmp byte [rdi], 10
        je .line
        inc rdi
        cmp rdi, r13
        jb .look
.line:  mov rcx, rdi
        sub rcx, rsi
        jz .cut
        cmp byte [rdi-1], 13
        jne .cut
        dec rcx
.cut:   inc rdi
        push rdi
        push rdi
        sub rsi, 8                      ; its length goes over what was already read
        mov [rsi], rcx
        call text_new
        mov rcx, [rbp-L_LIST]
        bts qword [rcx+D_BIGS], TEXTS
        mov r8d, r15d
        call rt_append
        jmp .kept
.blank: cmp rsi, r13
        jae .end
        cmp byte [rsi], ' '
        ja .word
        inc rsi
        jmp .blank
.word:  mov rdi, rsi
.more:  inc rdi
        cmp rdi, r13
        jae .whole
        cmp byte [rdi], ' '
        ja .more
.whole: push rdi
        push rdi
        cmp r14d, 3
        je .yesno
        ja .number
        xor r9d, r9d
        cmp byte [rsi], '-'
        jne .signed
        inc r9d
        inc rsi
.signed:
        mov rax, rsi
        cmp rsi, rdi
        jae .bad
.digit: movzx ecx, byte [rax]
        sub ecx, '0'
        cmp ecx, 9
        ja .bad
        inc rax
        cmp rax, rdi
        jb .digit
        call big_read
        mov rcx, [rbp-L_LIST]
        mov r8d, r15d
        call rt_append_int
        jmp .kept
.number:
        call text_number
        mov r8d, r15d
        cmp rax, NOT_NUMBER
        je .not_number
        mov rcx, [rbp-L_LIST]
        call rt_append_dec
        jmp .kept
.yesno: sub rdi, rsi
        cmp rdi, 2
        jne .not_yes
        xor eax, eax
        cmp word [rsi], 'no'
        je .known
        inc eax
        cmp word [rsi], 'si'
        jne .not_yes
.known: mov rcx, [rbp-L_LIST]
        call rt_append
.kept:  pop rsi
        pop rsi
        jmp .next
.end:   mov rcx, [rbp-L_MARK]
        mov [rbx+ATOP], rcx
        mov rax, [rbp-L_LIST]
        lea rsp, [rbp-40]
        pop r15
        pop r14
        pop r13
        pop rdi
        pop rsi
        pop rbp
        ret
.bad:   fail m_not_int
.not_number:
        fail m_not_dec
.not_yes:
        fail m_not_log

; rax = path -> rax = when it was last written and rdx = its bytes; if there is no such file, 0 and -1
file_stamp:
        enter_api
        sub rsp, 48
        mov rcx, rax
        xor edx, edx
        lea r8, [rsp+48]
        call [GetFileAttributesExW]
        mov rdx, -1
        test eax, eax
        jz .none
        xor eax, eax
        test dword [rsp+48], 10h        ; a folder is not a file
        jnz .end
        mov rax, [rsp+48+20]
        mov rdx, [rsp+48+28]            ; the high half goes first
        rol rdx, 32
.none:
.end:   leave_api

; rax = label, r8d = line -> rax = its bytes, -1 if there is no such file
rt_file_size:
        push qword [rbx+ATOP]
        call file_path
        call file_look
        lea rax, [rdx*4]
        pop qword [rbx+ATOP]
        ret

; rax = label, r8d = line: it stops existing
rt_file_drop:
        push rsi
        push rdi
        push r13
        push r14
        mov rsi, rax
        mov r13d, r8d
        mov r14, [rbx+ATOP]
        call file_path
        mov rdi, rax
        enter_api
        mov rcx, rax
        call [DeleteFileW]
        leave
        test eax, eax
        mov rax, rsi
        mov r8d, r13d
        jz file_fail
        mov rax, rdi
        call path_known
        mov [rbx+ATOP], r14
        pop r14
        pop r13
        pop rdi
        pop rsi
        ret

; rcx = label, edx = 1 to add at the end, r8d = line: until rt_file_shut, what is shown goes there. Keeps rax.
rt_file_open:
        push rax
        push rsi
        push rdi
        push r13
        push r14
        mov rsi, rcx
        mov edi, edx
        mov r14d, r8d
        call rt_flush
        mov ecx, 40000000h              ; GENERIC_WRITE, and what was there goes away
        mov edx, 2
        test edi, edi
        jz .open
        mov ecx, 80000004h              ; GENERIC_READ + FILE_APPEND_DATA: always at the end, whoever else is writing
        mov edx, 4                      ; if it does not exist, it is made
.open:  mov rax, rsi
        mov r8d, r14d
        call file_open
        mov r13, rax
        mov rax, [rbx+HOUT]
        mov [rbx+FILEOUT], rax
        mov [rbx+HOUT], r13
        mov rax, [rbx+OUTCON]
        mov [rbx+FILECON], rax
        mov qword [rbx+OUTCON], 0
        mov [rbx+FILELINE], r14
        mov [rbx+FILENAME], rsi
        test edi, edi
        jz .end
        enter_api                       ; two lines are never glued, even if the last one was left open
        mov rcx, r13
        mov rdx, -1
        xor r8d, r8d
        mov r9d, 2                      ; from the end
        call [SetFilePointerEx]
        test eax, eax
        jz .ended                       ; empty
        mov byte [rsp+48], 10
        mov rcx, r13
        lea rdx, [rsp+48]
        mov r8d, 1
        lea r9, [rsp+40]
        mov qword [rsp+32], 0
        call [ReadFile]
        cmp byte [rsp+48], 10
        je .ended
        call rt_newline
.ended: leave
.end:   pop r14
        pop r13
        pop rdi
        pop rsi
        pop rax
        ret

rt_newline:
        lea rdx, [m_newline]
        mov ecx, 1
        jmp rt_write

file_back:                              ; what is shown goes again where it went -> rax = the file
        xor eax, eax
        mov [rbx+OUTLEN], rax
        xchg rax, [rbx+FILEOUT]
        xchg rax, [rbx+HOUT]
        mov rcx, [rbx+FILECON]
        mov [rbx+OUTCON], rcx
        ret
file_full:                              ; from rt_flush: it could not be written
        call file_back
        mov r8, [rbx+FILELINE]
        fail m_no_room

rt_file_shut:                           ; the file is finished
        call rt_flush
        call file_back
        enter_api
        mov rcx, rax
        call [CloseHandle]
        leave
        mov rax, [rbx+FILENAME]
        mov r8, [rbx+FILELINE]
        jmp file_known

; rax = list of texts: one in each line. Keeps nothing.
rt_lines:
        push rsi
        push rdi
        push r13
        mov rsi, rax
        mov rdx, rax
        call volume
        mov rdi, rax
        xor r13d, r13d
.next:  cmp r13, rdi
        jae .end
        mov rdx, rsi
        mov rax, r13
        call rt_get
        call rt_text
        call rt_newline
        inc r13
        jmp .next
.end:   pop r13
        pop rdi
        pop rsi
        ret

; ---------------------------------------------------------------- the sentinel

; The program knows a file as it was the last time that it read it, wrote it or waited for it. So a change that comes between
; that and the wait is not lost: the wait ends at once. Nothing of this is kept if the program has no wait.

; rax = label, r8d = line: from now on it is known as it is. Keeps rax, rcx, r8d.
file_known:
        cmp dword [waits], 0
        jne .kept
        ret
.kept:  push rax
        push rcx
        push r8
        push qword [rbx+ATOP]
        call file_path
        call path_known
        pop qword [rbx+ATOP]
        pop r8
        pop rcx
        pop rax
        ret

; rax = path, r8d = line. The same.
path_known:
        cmp dword [waits], 0
        je .end
        push rsi
        push rdi
        mov rsi, rax
        call file_stamp
        push rax
        push rdx
        mov rax, rsi
        call file_entry
        pop qword [rax+N_BYTES]
        pop qword [rax+N_WHEN]
        pop rdi
        pop rsi
.end:   ret

; rax = path, r8d = line -> rdx = its bytes. Asking for the size is not reading: what is known stays, unless it says that the
; file does not exist, or did not.
file_look:
        cmp dword [waits], 0
        je file_stamp
        push rsi
        push rdi
        push r13
        push r8
        mov rsi, rax
        call file_stamp
        pop r8
        mov rdi, rax
        mov r13, rdx
        mov rax, rsi
        call file_entry
        mov rcx, [rax+N_BYTES]
        or rcx, r13
        jns .end
        mov [rax+N_WHEN], rdi
        mov [rax+N_BYTES], r13
.end:   mov rdx, r13
        pop r13
        pop rdi
        pop rsi
        ret

; rax = path, r8d = line -> rax = what is known of it, edx = 1 if it was nothing: then it says that it does not exist
file_entry:
        push rsi
        push rdi
        mov r9, rax
        lea r10, [rbx+SEEN]
.next:  mov r10, [r10]                  ; N_NEXT
        test r10, r10
        jz .new
        mov rsi, r9
        lea rdi, [r10+N_PATH]
.letter:
        mov ax, [rsi]
        cmp ax, [rdi]
        jne .next
        add rsi, 2
        add rdi, 2
        test ax, ax
        jnz .letter
        mov rax, r10
        xor edx, edx
        jmp .end
.new:   mov rsi, r9
        xor ecx, ecx
.long:  inc rcx
        cmp word [rsi+rcx*2-2], 0
        jne .long
        push rcx
        lea rcx, [rcx*2+N_PATH]
        call take
        pop rcx
        lea rdi, [rax+N_PATH]
        rep movsw
        mov rcx, [rbx+SEEN]
        mov [rax+N_NEXT], rcx
        mov qword [rax+N_BYTES], -1
        mov [rbx+SEEN], rax
        mov edx, 1
.end:   pop rdi
        pop rsi
        ret

; rax = label, r8d = line: sleeps until the file is not as the program knows it, and then until it is still. Windows calls when
; something moves in its folder; in between nothing goes round.
rt_file_wait:
        push rbp
        mov rbp, rsp
        push rsi
        push rdi
        push r12
        push r13
        push r14
        push r15
        and rsp, -16
        sub rsp, 64
        mov r14, rax
        mov r15d, r8d
        mov rax, [rbx+ATOP]
        mov [rsp+56], rax
        call rt_flush
        mov rax, r14
        mov r8d, r15d
        call file_path
        mov rsi, rax
        mov r9, rax                     ; its folder: up to the last bar
        xor ecx, ecx
.bar:   mov ax, [r9]
        add r9, 2
        cmp ax, '\'
        cmove rcx, r9
        test ax, ax
        jnz .bar
        test rcx, rcx
        jz .bad
        mov di, [rcx]
        mov word [rcx], 0
        mov [rsp+48], rcx
        mov rcx, rsi
        xor edx, edx
        mov r8d, 1 + 8 + 10h            ; names, sizes and times
        call [FindFirstChangeNotificationW]
        mov rcx, [rsp+48]
        mov [rcx], di
        mov r13, rax
        cmp rax, -1
        je .bad
        mov rax, rsi
        mov r8d, r15d
        call file_entry
        mov rdi, rax
        mov r12d, edx
        mov rax, rsi
        call file_stamp
        test r12d, r12d                 ; nothing was known of it: a change is one from now on
        jz .look
        mov [rdi+N_WHEN], rax
        mov [rdi+N_BYTES], rdx
.look:  mov [rsp+40], rax
        mov [rsp+48], rdx
        call crew_out
        mov rax, [rsp+40]
        mov rdx, [rsp+48]
.asleep:
        cmp rax, [rdi+N_WHEN]
        jne .changed
        cmp rdx, [rdi+N_BYTES]
        jne .changed
        mov edx, -1
        call .sleep
        jmp .asleep
.changed:
        mov [rdi+N_WHEN], rax
        mov [rdi+N_BYTES], rdx
        call [GetTickCount64]
        lea r12, [rax+STILL_MS]
.still: call [GetTickCount64]
        mov rdx, r12
        sub rdx, rax
        jle .end
        call .sleep
        cmp rax, [rdi+N_WHEN]
        jne .changed
        cmp rdx, [rdi+N_BYTES]
        jne .changed
        jmp .still
.end:   mov rcx, r13
        call [FindCloseChangeNotification]
        call crew_back
        mov rax, [rsp+56]
        mov [rbx+ATOP], rax
        lea rsp, [rbp-48]
        pop r15
        pop r14
        pop r13
        pop r12
        pop rdi
        pop rsi
        pop rbp
        ret
.bad:   mov rax, r14
        mov r8d, r15d
        jmp file_fail
.sleep: sub rsp, 40                     ; edx = how long -> rax, rdx = how the file is after it
        mov rcx, r13
        call [WaitForSingleObject]
        test eax, eax
        jnz .late
        mov rcx, r13
        call [FindNextChangeNotification]
.late:  add rsp, 40
        mov rax, rsi
        jmp file_stamp
