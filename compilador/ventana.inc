; The window: a matrix of integers is a picture, and what happens on it wakes the program. From the screen of Janax SO
; (so/pantalla.inc), an idea of Nicolas Astorga as that one: each place is a cell, the window draws them as big as it can
; without changing their proportions, and the pointer is told in cells.
;
; The window lives in a thread of its own, so it answers while the program computes. Both share the pixels and the ring of
; events under a lock. The program sleeps until the bell rings, or until the time it asked for: nothing goes round in
; between. All that is needed is taken at the first window, libraries included: who does not open one pays nothing.
;
; Nothing flashes, whatever the program shows. What it shows is a goal, and the window goes towards it at its own pace:
;   - a trail, the one of the looms of Hiperespacio: at each step a cell goes a quarter of the way to its new color;
;   - and a limit for each cell. A change of its brightness one way and back is a flash if it is a tenth of the scale or
;     more, or a sixteenth of the pure red. It has credit for three changes, and gets one back every third of a second: never
;     more than six in a second, that are three flashes, the most that WCAG 2.3.1 lets. Without credit it waits as it is.
; When every cell has arrived, the window sleeps too. It looks after people; it is not a certificate.
;
; ADN_SIN_VENTANA (any value): everything is done, but no window opens; for the tests.
; ADN_VENTANA_FONDO (any value): it opens behind the others and does not take the keyboard.

RING_MOST = 256                 ; events kept until they are taken (criterion): moves in a row are one, so only clicks and keys
                                ; that nobody takes fill it, and then the oldest goes
; What happened
EV_TIME = 0
EV_MOVE = 1
EV_DOWN = 2
EV_UP   = 3
EV_KEY  = 4
EV_GONE = 5
EV_SIZE = 6
EV_CHAR = 7
EV_USE  = 8

WM_GOAL = 8001h                 ; to the window: there is something new to show
STEP_MS = 33                    ; between two steps of the picture, at least
BRIGHT  = 32768/10              ; relative luminance goes from 0 to 32768
RED     = 32768/16
CREDIT  = 11                    ; steps that give back a change: a third of a second and a bit
RESHAPE_MS = 500                ; between two changes of the size of the matrix, that move all the picture (criterion)

virtual at 0
  WN_LOCK: rb 40
  WN_GOAL  rq 1                  ; what the program shows: 32 bits each cell, by rows from the top
  WN_CAP   rq 1                  ; its bytes
  WN_GOAL_COLS rq 1
  WN_GOAL_ROWS rq 1
  WN_PIX   rq 1                  ; what is seen, on its way there, and its size
  WN_CARE  rq 1                  ; for each cell: the last extreme of its brightness and of its red, 16 bits each, and 32 with when
                                ; its credit is whole again, in steps, times 16, plus which way each one was going (0, 1 up, 2 down)
  WN_COLS  rq 1
  WN_ROWS  rq 1
  WN_SHAPED rq 1                 ; when it took that size
  WN_STEPS rq 1                  ; 1 = there is a timer: not all the cells have arrived
  WN_ASKED rq 1                  ; 1 = the window has a message to look at the goal
  WN_LINEAR: rw 256              ; light of each value of a color, from 0 to 32768
  WN_HWND  rq 1                  ; the window, while it lives
  WN_THREAD rq 1                 ; 0 = never opened
  WN_BELL  rq 1                  ; rings at each event
  WN_HEAD  rq 1                  ; the oldest event, and how many there are
  WN_COUNT rq 1
  WN_ROW   rq 1                  ; the last place of the pointer, from 1; 0 = outside
  WN_COL   rq 1
  WN_HELD  rq 1                  ; and the buttons that were held there
  WN_HALF  rq 1                  ; first half of a letter that takes two
  WN_BEAT  rq 1                  ; when the last wait with time ended, in ms; 0 = there was none
  WN_TURN  rq 1                  ; 1 = the last thing told was the time: now an event goes first
  WN_HEARD rq 1                  ; 1 = the program listens, so it knows when to end
  WN_LIVE  rq 1                  ; 1 = it can still tell something
  WN_QUIET rq 1
  WN_BACK  rq 1
  WN_BMI: rb 40
  WN_CLASS: rb 80
  WN_RECT: rb 16
  WN_FREE: rb 16
  WN_AREA: rb 16                 ; inside of the window, when it paints
  WN_SPOT: rb 16                 ; and when an event arrives
  WN_MSG: rb 48
  WN_PAINT: rb 80
  WN_PATH: rw 1024
  WN_RING: rb RING_MOST*32       ; what, row, column, detail
  WN_API   rq 64
  WN_SIZE:
end virtual

win_names:
win_count = 0
macro library file, [name] {
  common
    db file, 0
  forward
    db `name, 0
    api_#name = WN_API + win_count*8
    win_count = win_count + 1
  common
    db 0 }
library 'KERNEL32.DLL', InitializeCriticalSection, EnterCriticalSection, LeaveCriticalSection, CreateEventA, SetEvent, \
        WaitForSingleObject, CreateThread, GetEnvironmentVariableA, GetModuleFileNameW, GetModuleHandleW, VirtualFree, \
        QueryPerformanceCounter, QueryPerformanceFrequency
library 'USER32.DLL', SetProcessDPIAware, RegisterClassExW, CreateWindowExW, ShowWindow, UpdateWindow, SetWindowPos, \
        GetMessageW, TranslateMessage, DispatchMessageW, DefWindowProcW, PostQuitMessage, InvalidateRect, BeginPaint, \
        EndPaint, GetClientRect, AdjustWindowRectEx, SystemParametersInfoW, LoadCursorW, SetCapture, ReleaseCapture, PostMessageW, \
        SetTimer, KillTimer
library 'GDI32.DLL', PatBlt, SetStretchBltMode, StretchDIBits
        db 0
win_quiet_name db 'ADN_SIN_VENTANA', 0
win_back_name  db 'ADN_VENTANA_FONDO', 0
align 2
win_class_name du 'ADN', 0
align 8
win_curve dq 255.0, 0.305306011, 0.682171111, 0.012522878, 32768.0

macro win_call name { call qword [rbx+api_#name] }
macro win_lock { lea rcx, [rbx+WN_LOCK]
  win_call EnterCriticalSection }
macro win_unlock { lea rcx, [rbx+WN_LOCK]
  win_call LeaveCriticalSection }
; rbp - 56 and up are the registers kept; from rsp there are 128 bytes for arguments
macro win_enter { push rbp
  mov rbp, rsp
  push rbx rsi rdi r12 r13 r14 r15
  and rsp, -16
  sub rsp, 128 }
macro win_leave { lea rsp, [rbp-56]
  pop r15 r14 r13 r12 rdi rsi rbx rbp
  ret }

; rbx = the runtime, r8d = line: [win] = all that a window needs
win_born:
        win_enter
        mov r12d, r8d
        xor ecx, ecx
        mov edx, WN_SIZE
        mov r8d, 3000h                  ; MEM_COMMIT + MEM_RESERVE
        mov r9d, 4                      ; PAGE_READWRITE
        call [VirtualAlloc]
        mov r8d, r12d
        test rax, rax
        jz .full
        mov [win], rax
        mov rdi, rax
        lea r14, [rax+WN_API]
        lea rsi, [win_names]
.library:
        cmp byte [rsi], 0
        je .loaded
        mov rcx, rsi
        call [LoadLibraryA]
        mov r13, rax
        call .past
.name:  cmp byte [rsi], 0
        je .next
        mov rcx, r13
        mov rdx, rsi
        call [GetProcAddress]
        mov r8d, r12d
        test rax, rax
        jz .missing
        mov [r14], rax
        add r14, 8
        call .past
        jmp .name
.next:  inc rsi
        jmp .library
.past:  inc rsi
        cmp byte [rsi-1], 0
        jne .past
        ret
.full:  fail m_memory
.missing:
        fail m_window

.loaded:
        mov rbx, rdi
        lea rcx, [rbx+WN_LOCK]
        win_call InitializeCriticalSection
        xor ecx, ecx
        xor edx, edx
        xor r8d, r8d
        xor r9d, r9d
        win_call CreateEventA
        mov [rbx+WN_BELL], rax
        lea rcx, [win_quiet_name]
        call .asked
        mov [rbx+WN_QUIET], rax
        lea rcx, [win_back_name]
        call .asked
        mov [rbx+WN_BACK], rax
        mov dword [rbx+WN_BMI], 40       ; BITMAPINFOHEADER: 32 bits a pixel
        mov dword [rbx+WN_BMI+12], 200001h
        mov ecx, 255                    ; light = x (x (0.305306 x + 0.682171) + 0.012523), as near as 0.002 to the curve of
.light: cvtsi2sd xmm0, ecx              ; the screens (sRGB), and without its powers
        divsd xmm0, [win_curve]
        movsd xmm1, [win_curve+8]
        mulsd xmm1, xmm0
        addsd xmm1, [win_curve+16]
        mulsd xmm1, xmm0
        addsd xmm1, [win_curve+24]
        mulsd xmm1, xmm0
        mulsd xmm1, [win_curve+32]
        cvtsd2si eax, xmm1
        mov [rbx+rcx*2+WN_LINEAR], ax
        dec ecx
        jns .light
        win_leave
.asked: sub rsp, 40
        lea rdx, [rbx+WN_PATH]
        mov r8d, 1024
        win_call GetEnvironmentVariableA
        add rsp, 40
        test eax, eax
        setnz al
        movzx eax, al
        ret

; rax = integer of the language -> eax = its color: what is left after dividing it by 2^24. The rest is for the program,
; which can use it to know what goes in front.
color_of:
        test al, 1
        jnz .big
        shr rax, 2
        and eax, 0FFFFFFh
        ret
.big:   mov rcx, [rax-1]
        mov rax, [rax+7]
        test rcx, rcx
        jns .positive
        neg rax
.positive:
        and eax, 0FFFFFFh
        ret

; rdx = matrix of integers, r8d = line: it is what the window shows
rt_image:
        win_enter
        mov r12d, r8d
        mov rsi, rdx
        mov r13, rbx
        cmp [win], 0
        jne .born
        call win_born
.born:  mov rbx, [win]
        cmp qword [rbx+WN_THREAD], 0
        je .copy
        cmp qword [rbx+WN_LIVE], 0
        jne .copy
        cmp qword [rbx+WN_HEARD], 0
        jne .end                        ; closed: who listens is going to find out
        mov rbx, r13                    ; and for the rest there is nobody to show anything to
        xor ecx, ecx
        jmp rt_exit
.copy:  mov r15, [rsi+D_VOL]
        mov eax, 80000000h
        cmp r15, rax                    ; without a limit too: Windows counts them with 32 bits
        jae .full
        win_lock
        xor r14d, r14d                  ; 1 = it is not the same picture
        lea rdx, [r15*4]
        cmp rdx, [rbx+WN_CAP]
        jbe .room
        mov rcx, [rbx+WN_GOAL]
        test rcx, rcx
        jz .take
        xor edx, edx
        mov r8d, 8000h                  ; MEM_RELEASE
        win_call VirtualFree
        mov qword [rbx+WN_GOAL], 0
.take:  xor ecx, ecx
        lea rdx, [r15*4]
        mov r8d, 3000h
        mov r9d, 4
        call [VirtualAlloc]
        test rax, rax
        jz .full
        mov [rbx+WN_GOAL], rax
        lea rdx, [r15*4]
        mov [rbx+WN_CAP], rdx
        inc r14d
.room:  mov rax, [rsi+D_DIMS]
        mov rdx, [rsi+D_DIMS+8]
        cmp rax, [rbx+WN_GOAL_ROWS]
        jne .shape
        cmp rdx, [rbx+WN_GOAL_COLS]
        je .shaped
.shape: inc r14d
        mov [rbx+WN_GOAL_ROWS], rax
        mov [rbx+WN_GOAL_COLS], rdx
.shaped:
        mov rdi, [rbx+WN_GOAL]
        cmp qword [rsi+D_MODE], SPARSE
        je .sparse
        cmp qword [rsi+D_BIGS], 0
        mov rsi, [rsi+D_PTR]
        jne .each
        mov eax, 0FFFFFFh
        movd xmm5, eax
        pshufd xmm5, xmm5, 0
        pxor xmm4, xmm4                 ; what changes
        sub r15, 4
        jb .rest
.four:  movups xmm0, [rsi]
        movups xmm1, [rsi+16]
        shufps xmm0, xmm1, 88h          ; the low half of each one has the color
        psrld xmm0, 2
        pand xmm0, xmm5
        movups xmm2, [rdi]
        movups [rdi], xmm0
        pxor xmm2, xmm0
        por xmm4, xmm2
        add rsi, 32
        add rdi, 16
        sub r15, 4
        jae .four
.rest:  add r15, 4
        packssdw xmm4, xmm4             ; no difference is lost: it saturates
        movq rax, xmm4
        test rax, rax
        jz .each
        inc r14d
.each:  dec r15
        js .copied
        mov rax, [rsi]
        call color_of
        cmp eax, [rdi]
        je .same
        mov [rdi], eax
        inc r14d
.same:  add rsi, 8
        add rdi, 4
        jmp .each
.sparse:
        inc r14d
        mov rax, [rsi+D_DEF]
        call color_of
        mov rcx, r15
        mov r8, rdi
        rep stosd
        mov rdi, r8
        mov r15, [rsi+D_CAP]
        mov rsi, [rsi+D_PTR]
        test rsi, rsi
        jz .copied
.entry: dec r15
        js .copied
        mov r8, [rsi]
        test r8, r8
        jz .empty
        mov rax, [rsi+8]
        call color_of
        mov [rdi+r8*4-4], eax
.empty: add rsi, 16
        jmp .entry
.copied:
        win_unlock
        cmp qword [rbx+WN_QUIET], 0
        jne .end
        cmp qword [rbx+WN_THREAD], 0
        jne .again
        mov qword [rbx+WN_LIVE], 1
        mov [win_told], 0
        xor ecx, ecx
        xor edx, edx
        lea r8, [win_thread]
        xor r9d, r9d
        mov [rsp+32], r9
        mov [rsp+40], r9
        win_call CreateThread
        mov [rbx+WN_THREAD], rax
        test rax, rax
        jnz .end
        mov rbx, r13
        mov r8d, r12d
        fail m_window
.again: test r14d, r14d                 ; the same picture is not drawn again
        jz .end
        mov rcx, [rbx+WN_HWND]
        test rcx, rcx
        jz .end                         ; not there yet: it will look when it is
        mov eax, 1
        xchg [rbx+WN_ASKED], rax
        test eax, eax
        jnz .end
        mov edx, WM_GOAL
        xor r8d, r8d
        xor r9d, r9d
        win_call PostMessageW
.end:   win_leave
.full:  mov rbx, r13
        mov r8d, r12d
        fail m_memory

; rdx = address of the list for the event, ecx = 1 if there is a longest wait, in rax, and r8d = line.
; The list has what happened, row, column and detail. The time goes by beats: each one is counted from the one before, so what
; the program takes to draw is not added, and the events in between do not move it.
rt_listen:
        win_enter
        mov r12d, r8d
        mov rsi, rdx
        mov r13, rbx
        mov r14, -1                     ; for ever
        test ecx, ecx
        jz .timed
        test al, 1
        jz .small
        cmp qword [rax-1], 0
        jge .timed                      ; more than anyone can wait
        fail m_past
.small: sar rax, 2
        jns .time
        fail m_past
.time:  mov r14, rax
.timed: call rt_flush
        mov rbx, [win]
        test rbx, rbx
        jz .closed
        mov qword [rbx+WN_HEARD], 1
        cmp r14, -1
        jne .again
        mov qword [rbx+WN_BEAT], 0
.again: win_lock
        xor edi, edi                    ; 1 = there is something to tell
        cmp qword [rbx+WN_COUNT], 0
        jne .has
        cmp qword [rbx+WN_LIVE], 0
        jne .clock
.has:   inc edi
.clock: mov r15, r14                    ; what is left to wait
        cmp r14, -1
        je .event
        call win_now
        mov rcx, [rbx+WN_BEAT]
        test rcx, rcx
        jnz .counted
        mov rcx, rax
.counted:
        mov [rbx+WN_BEAT], rcx
        add rcx, r14
        mov r15, rcx
        sub r15, rax
        jg .event
        test edi, edi                   ; both: in turns, so none keeps the other waiting
        jz .beat
        cmp qword [rbx+WN_TURN], 0
        jne .event
.beat:  mov qword [rbx+WN_TURN], 1
        neg r15
        cmp r15, r14                    ; a whole beat late: it starts again from here
        cmovae rcx, rax
        mov [rbx+WN_BEAT], rcx
        win_unlock
        pxor xmm0, xmm0
        movups [rsp+64], xmm0           ; EV_TIME
        movups [rsp+80], xmm0
        jmp .tell
.event: test edi, edi
        jz .wait
        mov qword [rbx+WN_TURN], 0
        cmp qword [rbx+WN_COUNT], 0
        jne .oldest
        win_unlock
.closed:                                ; told once. Nothing can happen after, so who waits again has ended.
        cmp [win_told], 0
        jne .over
        mov [win_told], 1
        pxor xmm0, xmm0
        movups [rsp+64], xmm0
        movups [rsp+80], xmm0
        mov qword [rsp+64], EV_GONE
        jmp .tell
.over:  mov rbx, r13
        xor ecx, ecx
        jmp rt_exit
.oldest:
        dec qword [rbx+WN_COUNT]
        mov rax, [rbx+WN_HEAD]
        lea ecx, [rax+1]
        and ecx, RING_MOST - 1
        mov [rbx+WN_HEAD], rcx
        shl eax, 5
        movups xmm0, [rbx+rax+WN_RING]
        movups xmm1, [rbx+rax+WN_RING+16]
        movups [rsp+64], xmm0
        movups [rsp+80], xmm1
        win_unlock
.tell:  mov rbx, r13
        mov rdx, rsi
        mov r8d, r12d
        call rt_list
        xor edi, edi
.value: mov rax, [rsp+64+rdi*8]
        shl rax, 2
        mov rcx, [rsi]
        mov r8d, r12d
        call rt_append
        inc edi
        cmp edi, 4
        jb .value
        win_leave
.wait:  win_unlock
        mov rcx, [rbx+WN_BELL]
        mov edx, 7FFFFFFFh
        cmp r15, rdx
        cmovb rdx, r15
        cmp r14, -1
        jne .sleep
        mov edx, -1
.sleep: push rcx
        push rdx
        xchg rbx, r13
        call crew_out
        xchg rbx, r13
        pop rdx
        pop rcx
        win_call WaitForSingleObject
        xchg rbx, r13
        call crew_back
        xchg rbx, r13
        jmp .again

; rbx = [win] -> rax = ms that only go forward. Keeps all but rcx, rdx, r8-r11.
win_now:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        and rsp, -16
        lea rcx, [rsp+32]
        win_call QueryPerformanceFrequency
        lea rcx, [rsp+40]
        win_call QueryPerformanceCounter
        mov rax, [rsp+40]
        mov ecx, 1000
        mul rcx
        div qword [rsp+32]
        leave
        ret

; The program ends. If it never listened, its window stays until it is closed.
win_end:
        win_enter
        mov rbx, [win]
        test rbx, rbx
        jz .end
        cmp qword [rbx+WN_HEARD], 0
        jne .end
        mov rcx, [rbx+WN_THREAD]
        test rcx, rcx
        jz .end
        mov edx, -1
        win_call WaitForSingleObject
.end:   win_leave

; ---------------------------------------------------------------- the thread of the window

win_thread:
        win_enter
        mov rbx, [win]
        win_call SetProcessDPIAware
        call win_title
        mov r12, rax
        xor ecx, ecx
        win_call GetModuleHandleW
        mov r13, rax
        mov dword [rbx+WN_CLASS], 80     ; WNDCLASSEXW
        mov dword [rbx+WN_CLASS+4], 3    ; CS_VREDRAW + CS_HREDRAW
        lea rax, [win_proc]
        mov [rbx+WN_CLASS+8], rax
        mov [rbx+WN_CLASS+24], r13
        xor ecx, ecx
        mov edx, 32512                  ; IDC_ARROW
        win_call LoadCursorW
        mov [rbx+WN_CLASS+40], rax
        lea rax, [win_class_name]
        mov [rbx+WN_CLASS+64], rax
        lea rcx, [rbx+WN_CLASS]
        win_call RegisterClassExW
        ; The inside is the largest whole number of pixels for each cell that leaves the window in the free part of the
        ; desktop. If not even one fits, all the free part.
        mov ecx, 30h                    ; SPI_GETWORKAREA
        xor edx, edx
        lea r8, [rbx+WN_FREE]
        xor r9d, r9d
        win_call SystemParametersInfoW
        xor esi, esi                    ; the frame alone
        xor edi, edi
        call .frame
        mov r14d, [rbx+WN_FREE+8]
        sub r14d, [rbx+WN_FREE]
        sub r14d, esi                   ; free width
        mov r15d, [rbx+WN_FREE+12]
        sub r15d, [rbx+WN_FREE+4]
        sub r15d, edi                   ; and height
        mov eax, 1
        cmp r14d, eax
        cmovl r14d, eax
        cmp r15d, eax
        cmovl r15d, eax
        win_lock
        call win_shape                  ; all black: the first picture comes in like any other
        mov rsi, [rbx+WN_COLS]
        mov rdi, [rbx+WN_ROWS]
        win_unlock
        test esi, esi
        jz .gone
        mov eax, r14d
        xor edx, edx
        div esi
        mov ecx, eax
        mov eax, r15d
        xor edx, edx
        div edi
        cmp eax, ecx
        cmova eax, ecx
        test eax, eax
        jz .whole
        imul esi, eax
        imul edi, eax
        jmp .sized
.whole: mov esi, r14d
        mov edi, r15d
.sized: call .frame
        xor ecx, ecx
        lea rdx, [win_class_name]
        mov r8, r12
        mov r9d, 0CF0000h               ; WS_OVERLAPPEDWINDOW
        mov eax, 80000000h              ; CW_USEDEFAULT
        mov [rsp+32], rax
        mov [rsp+40], rax
        mov [rsp+48], rsi
        mov [rsp+56], rdi
        xor eax, eax
        mov [rsp+64], rax
        mov [rsp+72], rax
        mov [rsp+80], r13
        mov [rsp+88], rax
        win_call CreateWindowExW
        test rax, rax
        jz .gone
        mov r12, rax
        mov rcx, rax
        cmp qword [rbx+WN_BACK], 0
        je .front
        mov edx, 1                      ; HWND_BOTTOM
        xor r8d, r8d
        xor r9d, r9d
        mov [rsp+32], r8
        mov [rsp+40], r8
        mov qword [rsp+48], 53h         ; without moving, resizing or taking the keyboard; shown
        win_call SetWindowPos
        jmp .shown
.front: mov edx, 5                      ; SW_SHOW
        win_call ShowWindow
.shown: mov rcx, r12
        win_call UpdateWindow
        call win_step
.message:
        lea rcx, [rbx+WN_MSG]
        xor edx, edx
        xor r8d, r8d
        xor r9d, r9d
        win_call GetMessageW
        test eax, eax
        jle .gone
        lea rcx, [rbx+WN_MSG]
        win_call TranslateMessage
        lea rcx, [rbx+WN_MSG]
        win_call DispatchMessageW
        jmp .message
.gone:  mov qword [rbx+WN_LIVE], 0
        mov rcx, [rbx+WN_BELL]
        win_call SetEvent
        xor eax, eax
        win_leave
.frame: mov dword [rbx+WN_RECT], 0       ; esi, edi = an inside -> the size of the whole window
        mov dword [rbx+WN_RECT+4], 0
        mov [rbx+WN_RECT+8], esi
        mov [rbx+WN_RECT+12], edi
        sub rsp, 40
        lea rcx, [rbx+WN_RECT]
        mov edx, 0CF0000h
        xor r8d, r8d
        xor r9d, r9d
        win_call AdjustWindowRectEx
        add rsp, 40
        mov esi, [rbx+WN_RECT+8]
        sub esi, [rbx+WN_RECT]
        mov edi, [rbx+WN_RECT+12]
        sub edi, [rbx+WN_RECT+4]
        ret

; rax = the title: the name of the program, without its folder or its .exe
win_title:
        sub rsp, 40
        xor ecx, ecx
        lea rdx, [rbx+WN_PATH]
        mov r8d, 1023
        win_call GetModuleFileNameW
        add rsp, 40
        lea rdx, [rbx+WN_PATH]
        lea rcx, [rdx+rax*2]
        mov word [rcx], 0
        cmp eax, 4
        jb .back
        cmp word [rcx-8], '.'
        jne .back
        mov word [rcx-8], 0
.back:  cmp rcx, rdx
        jbe .end
        cmp word [rcx-2], '\'
        je .end
        sub rcx, 2
        jmp .back
.end:   mov rax, rcx
        ret

; rcx = window, edx = message, r8, r9 = its data
win_proc:
        win_enter
        mov rbx, [win]
        mov r12, rcx
        mov r13d, edx
        mov r14, r8
        mov r15, r9
        cmp edx, 81h                    ; WM_NCCREATE
        jne .old
        mov [rbx+WN_HWND], rcx
.old:   cmp edx, 82h                    ; WM_NCDESTROY
        jne .alive
        mov qword [rbx+WN_HWND], 0
.alive: cmp edx, WM_GOAL
        je .goal
        cmp edx, 113h                   ; WM_TIMER
        je .step
        cmp edx, 0Fh                    ; WM_PAINT
        je win_paint
        cmp edx, 2                      ; WM_DESTROY
        jne .other
        xor ecx, ecx
        win_call PostQuitMessage
        xor eax, eax
        win_leave
.goal:  cmp qword [rbx+WN_STEPS], 0     ; if there is a timer, its next step sees it
        jne .seen
.step:  call win_step
.seen:  xor eax, eax
        win_leave
.other: call win_note
        mov rcx, r12
        mov edx, r13d
        mov r8, r14
        mov r9, r15
        win_call DefWindowProcW
        win_leave

; With the lock: what is seen takes the size of the goal. Each cell starts as the one that was there, with its credit.
; If there is no memory for it, it stays as it was.
win_shape:
        win_enter
        mov rsi, [rbx+WN_GOAL_COLS]
        mov rdi, [rbx+WN_GOAL_ROWS]
        mov r14, rsi
        imul r14, rdi                   ; cells
        xor ecx, ecx
        lea rdx, [r14*4]
        mov r8d, 3000h
        mov r9d, 4
        call [VirtualAlloc]
        test rax, rax
        jz .end
        mov r12, rax
        xor ecx, ecx
        lea rdx, [r14*8]
        mov r8d, 3000h
        mov r9d, 4
        call [VirtualAlloc]
        test rax, rax
        jz .short
        mov r13, rax
        cmp qword [rbx+WN_PIX], 0
        je .new
        xor r10d, r10d                  ; row
        xor r11d, r11d                  ; place
.row:   mov rax, r10
        mul qword [rbx+WN_ROWS]
        div rdi
        mul qword [rbx+WN_COLS]
        mov r9, rax                     ; where the same row starts in the old one
        xor ecx, ecx
.cell:  mov rax, rcx
        mul qword [rbx+WN_COLS]
        div rsi
        add rax, r9
        mov rdx, [rbx+WN_PIX]
        mov edx, [rdx+rax*4]
        mov [r12+r11*4], edx
        mov rdx, [rbx+WN_CARE]
        mov rdx, [rdx+rax*8]
        mov [r13+r11*8], rdx
        inc r11
        inc rcx
        cmp rcx, rsi
        jb .cell
        inc r10
        cmp r10, rdi
        jb .row
        mov rcx, [rbx+WN_PIX]
        xor edx, edx
        mov r8d, 8000h
        win_call VirtualFree
        mov rcx, [rbx+WN_CARE]
        xor edx, edx
        mov r8d, 8000h
        win_call VirtualFree
.new:   mov [rbx+WN_PIX], r12
        mov [rbx+WN_CARE], r13
        mov [rbx+WN_COLS], rsi
        mov [rbx+WN_ROWS], rdi
        mov [rbx+WN_BMI+4], esi
        neg edi                         ; from the top
        mov [rbx+WN_BMI+8], edi
        call win_now
        mov [rbx+WN_SHAPED], rax
        jmp .end
.short: mov rcx, r12
        xor edx, edx
        mov r8d, 8000h
        win_call VirtualFree
.end:   win_leave

; r12 = window: the picture goes one step towards the goal. While there is any left there is a timer, and then none.
MOVED = 1
LEFT  = 2
; value = register with the light of a cell, which becomes its new extreme; the one before is at [r12+off]. In r11d, from
; the bit given, which way it was going. If it turns, [rsp+40] = 1
macro follow value, off, bit, least { local .falls, .turn, .way, .end
  movzx edx, word [r12+off]
  mov ecx, value
  sub ecx, edx
  mov eax, r11d
  shr eax, bit
  and eax, 3
  cmp ecx, least
  jl .falls
  cmp eax, 1
  je .end
  mov eax, 1 shl bit
  jmp .turn
.falls:
  cmp ecx, -(least)
  jg .way
  cmp eax, 2
  je .end
  mov eax, 2 shl bit
.turn:
  and r11d, not (3 shl bit)
  or r11d, eax
  mov dword [rsp+40], 1
  jmp .end
.way:                                   ; a bit more the same way moves the extreme; anything else leaves it
  dec eax
  js .stay_#bit
  jz .up_#bit
  neg ecx
.up_#bit:
  test ecx, ecx
  jg .end
.stay_#bit:
  mov value, edx
.end: }

win_step:
        win_enter
        mov qword [rbx+WN_ASKED], 0
        win_lock
        call win_now
        mov rsi, rax
        xor r15d, r15d
        mov rax, [rbx+WN_GOAL_COLS]
        mov rcx, [rbx+WN_GOAL_ROWS]
        cmp rax, [rbx+WN_COLS]
        jne .shape
        cmp rcx, [rbx+WN_ROWS]
        je .cells
.shape: mov rax, rsi
        sub rax, [rbx+WN_SHAPED]
        cmp rax, RESHAPE_MS
        jb .wait
        call win_shape
        or r15d, MOVED
        mov rax, [rbx+WN_GOAL_COLS]
        mov rcx, [rbx+WN_GOAL_ROWS]
        cmp rax, [rbx+WN_COLS]
        jne .done                       ; there was no memory
        cmp rcx, [rbx+WN_ROWS]
        jne .done
.cells: mov rax, rsi
        xor edx, edx
        mov ecx, STEP_MS
        div rcx
        mov r13d, eax                   ; now, in steps
        mov r14, [rbx+WN_COLS]
        imul r14, [rbx+WN_ROWS]
        mov rsi, [rbx+WN_GOAL]
        mov rdi, [rbx+WN_PIX]
        mov r12, [rbx+WN_CARE]
        pxor xmm5, xmm5
        mov eax, 30003h
        movd xmm4, eax
        pshufd xmm4, xmm4, 0
.group: cmp r14, 4
        jb .one
        movups xmm0, [rsi]
        movups xmm1, [rdi]
        pcmpeqd xmm0, xmm1
        pmovmskb eax, xmm0
        cmp eax, 0FFFFh
        jne .one
        add rsi, 16
        add rdi, 16
        add r12, 32
        sub r14, 4
        jmp .group
.wait:  or r15d, LEFT
        jmp .done
.one:   dec r14
        js .done
        mov eax, [rsi]
        cmp eax, [rdi]
        je .next
        movd xmm0, eax
        movd xmm1, dword [rdi]
        punpcklbw xmm0, xmm5
        punpcklbw xmm1, xmm5
        psubw xmm0, xmm1                ; a quarter of what is left, and one at least
        movdqa xmm2, xmm0
        pcmpgtw xmm2, xmm5
        pand xmm2, xmm4
        paddw xmm0, xmm2
        psraw xmm0, 2
        paddw xmm0, xmm1
        packuswb xmm0, xmm0
        movd r8d, xmm0
        movzx eax, r8b
        movzx edx, word [rbx+rax*2+WN_LINEAR]
        mov eax, r8d
        shr eax, 8
        movzx eax, al
        movzx ecx, word [rbx+rax*2+WN_LINEAR]
        mov eax, r8d
        shr eax, 16
        movzx eax, al
        movzx eax, word [rbx+rax*2+WN_LINEAR]
        mov r10d, eax                   ; pure red: what it has over the others
        sub r10d, ecx
        sub r10d, edx
        jns .red
        xor r10d, r10d
.red:   imul eax, eax, 13933            ; and the brightness: 0.2126 red, 0.7152 green, 0.0722 blue, over 2^16
        imul ecx, ecx, 46871
        imul edx, edx, 4732
        lea r9d, [rax+rcx]
        add r9d, edx
        shr r9d, 16
        mov r11d, [r12+4]
        mov dword [rsp+40], 0
        follow r9d, 0, 0, BRIGHT
        follow r10d, 2, 2, RED
        cmp dword [rsp+40], 0
        je .free
        mov eax, r11d
        shr eax, 4
        sub eax, r13d                   ; steps until it is whole: never more than three changes, or it is from long ago
        and eax, 0FFFFFFFh
        cmp eax, CREDIT*3
        jbe .owed
        xor eax, eax
.owed:  cmp eax, CREDIT*2
        ja .late                        ; no credit: as it is
        lea eax, [rax+r13+CREDIT]
        shl eax, 4
        and r11d, 15
        or r11d, eax
.free:  mov [r12], r9w
        mov [r12+2], r10w
        mov [r12+4], r11d
        mov [rdi], r8d
        or r15d, MOVED
        cmp r8d, [rsi]
        je .next
.late:  or r15d, LEFT
.next:  add rsi, 4
        add rdi, 4
        add r12, 8
        jmp .group
.done:  win_unlock
        test r15d, MOVED
        jz .timer
        mov rcx, [rbx+WN_HWND]
        xor edx, edx
        xor r8d, r8d
        win_call InvalidateRect
.timer: shr r15d, 1
        cmp r15, [rbx+WN_STEPS]
        je .end
        mov [rbx+WN_STEPS], r15
        mov rcx, [rbx+WN_HWND]
        mov edx, 1
        test r15d, r15d
        jz .stop
        mov r8d, STEP_MS
        xor r9d, r9d
        win_call SetTimer
        jmp .end
.stop:  win_call KillTimer
.end:   win_leave

; ecx, edx = inside of the window, with the lock -> r8d, r9d = where the picture starts, ecx, edx = its size: as large as it can
; be with its proportions, in the middle. Uses rax, r10, r11.
win_place:
        mov r8d, ecx
        mov r9d, edx
        mov r10, r8
        imul r10, [rbx+WN_ROWS]
        mov r11, r9
        imul r11, [rbx+WN_COLS]
        cmp r10, r11
        jbe .wide
        mov rax, r11                    ; the height fills it
        xor edx, edx
        div qword [rbx+WN_ROWS]
        mov ecx, eax
        mov edx, r9d
        jmp .middle
.wide:  mov rax, r10
        xor edx, edx
        div qword [rbx+WN_COLS]
        mov edx, eax
.middle:
        sub r8d, ecx
        shr r8d, 1
        sub r9d, edx
        shr r9d, 1
        ret

win_paint:                              ; inside win_proc
        mov rcx, r12
        lea rdx, [rbx+WN_PAINT]
        win_call BeginPaint
        mov rsi, rax
        mov rcx, r12
        lea rdx, [rbx+WN_AREA]
        win_call GetClientRect
        mov rcx, rsi
        mov edx, 3                      ; COLORONCOLOR
        win_call SetStretchBltMode
        win_lock
        mov ecx, [rbx+WN_AREA+8]
        mov edx, [rbx+WN_AREA+12]
        call win_place
        mov edi, r8d
        mov r13d, r9d
        mov r14d, ecx
        mov r15d, edx
        mov rcx, rsi
        mov edx, edi
        mov r8d, r13d
        mov r9d, r14d
        mov [rsp+32], r15
        xor eax, eax
        mov [rsp+40], rax
        mov [rsp+48], rax
        mov rax, [rbx+WN_COLS]
        mov [rsp+56], rax
        mov rax, [rbx+WN_ROWS]
        mov [rsp+64], rax
        mov rax, [rbx+WN_PIX]
        mov [rsp+72], rax
        lea rax, [rbx+WN_BMI]
        mov [rsp+80], rax
        mov qword [rsp+88], 0
        mov qword [rsp+96], 0CC0020h    ; SRCCOPY
        win_call StretchDIBits
        win_unlock
        ; Around it, black: only that, so nothing blinks
        xor edx, edx
        xor r8d, r8d
        mov r9d, [rbx+WN_AREA+8]
        mov eax, r13d
        call .black
        xor edx, edx
        lea r8d, [r13+r15]
        mov r9d, [rbx+WN_AREA+8]
        mov eax, [rbx+WN_AREA+12]
        sub eax, r8d
        call .black
        xor edx, edx
        mov r8d, r13d
        mov r9d, edi
        mov eax, r15d
        call .black
        lea edx, [rdi+r14]
        mov r8d, r13d
        mov r9d, [rbx+WN_AREA+8]
        sub r9d, edx
        mov eax, r15d
        call .black
        mov rcx, r12
        lea rdx, [rbx+WN_PAINT]
        win_call EndPaint
        xor eax, eax
        win_leave
.black: test eax, eax                   ; edx, r8d = corner, r9d = width, eax = height
        jle .none
        test r9d, r9d
        jle .none
        sub rsp, 56
        mov rcx, rsi
        mov [rsp+32], rax
        mov qword [rsp+40], 42h         ; BLACKNESS
        win_call PatBlt
        add rsp, 56
.none:  ret

; Inside win_proc: r12 = window, r13d = message, r14, r15 = its data. If it is something to tell, it is kept and the bell rings.
win_note:
        push rbp
        mov rbp, rsp
        push r12 r13 r14 r15
        and rsp, -16
        sub rsp, 32
        xor esi, esi                    ; row
        xor edi, edi                    ; column
        cmp r13d, 201h                  ; WM_LBUTTONDOWN: a button held brings the moves from outside too
        je .hold
        cmp r13d, 204h                  ; WM_RBUTTONDOWN
        je .hold
        cmp r13d, 202h                  ; WM_LBUTTONUP
        je .loose
        cmp r13d, 205h                  ; WM_RBUTTONUP
        je .loose
        jmp .which
.hold:  mov rcx, r12
        win_call SetCapture
        jmp .which
.loose: win_call ReleaseCapture
.which: win_lock
        cmp r13d, 200h                  ; WM_MOUSEMOVE
        je .move
        cmp r13d, 100h                  ; WM_KEYDOWN
        je .key
        cmp r13d, 102h                  ; WM_CHAR
        je .char
        cmp r13d, 5                     ; WM_SIZE
        je .size
        cmp r13d, 6                     ; WM_ACTIVATE
        je .use
        mov r10d, EV_DOWN
        mov r11d, 1
        cmp r13d, 201h
        je .pointer
        mov r11d, 2
        cmp r13d, 204h
        je .pointer
        mov r10d, EV_UP
        cmp r13d, 205h
        je .pointer
        mov r11d, 1
        cmp r13d, 202h
        je .pointer
.none:  win_unlock
        jmp .end
.move:  mov r10d, EV_MOVE
        mov r11d, r14d
        and r11d, 3                     ; buttons held: 1 left, 2 right
.pointer:
        mov r13d, r10d
        and r14d, 3
        xchg r14d, r11d
        mov [rsp+24], r11
        call win_cell
        mov rax, [rsp+24]
        xchg rax, [rbx+WN_HELD]
        cmp r13d, EV_MOVE               ; Windows tells moves of a pointer that is still: not to wake anyone
        jne .moved
        cmp rax, [rbx+WN_HELD]
        jne .moved
        cmp rsi, [rbx+WN_ROW]
        jne .moved
        cmp rdi, [rbx+WN_COL]
        je .none
.moved: mov [rbx+WN_ROW], rsi
        mov [rbx+WN_COL], rdi
        jmp .keep
.key:   mov r13d, EV_KEY
        mov r14d, r14d
        jmp .where
.char:  movzx r14d, r14w
        mov eax, r14d
        and eax, 0FC00h
        cmp eax, 0D800h
        jne .second
        mov [rbx+WN_HALF], r14
        jmp .none
.second:
        cmp eax, 0DC00h
        jne .letter
        mov rax, [rbx+WN_HALF]
        test rax, rax
        jz .none
        sub eax, 0D800h
        shl eax, 10
        lea r14d, [r14+rax-0DC00h+10000h]
.letter:
        mov qword [rbx+WN_HALF], 0
        mov r13d, EV_CHAR
.where: mov rsi, [rbx+WN_ROW]
        mov rdi, [rbx+WN_COL]
        jmp .keep
.size:  movzx edi, r15w                 ; height and width of the inside, in pixels
        mov esi, r15d
        shr esi, 16
        xor r14d, r14d
        mov r13d, EV_SIZE
        jmp .keep
.use:   xor eax, eax
        test r14w, r14w
        setnz al
        mov r14d, eax
        mov r13d, EV_USE
.keep:  mov rax, [rbx+WN_COUNT]
        cmp r13d, EV_MOVE
        jne .new
        test rax, rax
        jz .new
        mov rcx, [rbx+WN_HEAD]           ; a move after a move takes its place
        lea ecx, [rcx+rax-1]
        and ecx, RING_MOST - 1
        shl ecx, 5
        cmp qword [rbx+rcx+WN_RING], EV_MOVE
        je .write
.new:   cmp rax, RING_MOST
        jb .room
        mov ecx, dword [rbx+WN_HEAD]
        inc ecx
        and ecx, RING_MOST - 1
        mov [rbx+WN_HEAD], rcx
        dec rax
.room:  lea rcx, [rax+1]
        mov [rbx+WN_COUNT], rcx
        add rax, [rbx+WN_HEAD]
        and eax, RING_MOST - 1
        shl eax, 5
        mov ecx, eax
.write: lea rcx, [rbx+rcx+WN_RING]
        mov eax, r13d
        mov [rcx], rax
        mov [rcx+8], rsi
        mov [rcx+16], rdi
        mov [rcx+24], r14
        win_unlock
        mov rcx, [rbx+WN_BELL]
        win_call SetEvent
.end:   lea rsp, [rbp-32]
        pop r15 r14 r13 r12 rbp
        ret

; r12 = window, r15 = pixel, with the lock -> rsi, rdi = its row and column, or 0, 0 if it is not on the picture
win_cell:
        sub rsp, 40
        mov rcx, r12
        lea rdx, [rbx+WN_SPOT]
        win_call GetClientRect
        add rsp, 40
        mov ecx, [rbx+WN_SPOT+8]
        mov edx, [rbx+WN_SPOT+12]
        call win_place
        xor esi, esi
        xor edi, edi
        movsx eax, r15w                 ; with a button held it can be outside
        sub eax, r8d
        cmp eax, ecx
        jae .end
        mov r10d, r15d
        sar r10d, 16
        sub r10d, r9d
        cmp r10d, edx
        jae .end
        mov r11d, edx
        imul rax, [rbx+WN_GOAL_COLS]     ; the matrix that the program has now
        xor edx, edx
        div rcx
        lea rdi, [rax+1]
        mov eax, r10d
        imul rax, [rbx+WN_GOAL_ROWS]
        xor edx, edx
        div r11
        lea rsi, [rax+1]
.end:   ret
