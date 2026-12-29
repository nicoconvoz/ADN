; The card (placa.inc): a function given to a row  FP row TYPE A  is also written in the language of the video card, OpenCL C, and
; travels with the texts of the program. The machine code of always is made too: the rowers do whatever the card cannot.
;
; Before anything is compiled, the source is read once: which rows are for the card, and which functions they get. The ones made of
; integers, si and no, lists of them, counts, S, G and calls to others like them are translated. If there is anything else, there is no
; translation, and the rowers do those works: nobody has to know what the card understands.
;
; There every number has 64 bits. Each count that could go past them says so (F), and that work is done again by a rower.
; The card cannot be kept for long, because it also draws the screen. So the function stops at the start of any of its loops when
; its turns are over (N), and later goes on from there: each loop has a number, Q says to which one it is going back
; (0 = none: it is computing; -1 = it stopped), and what is not on the way there is not done.
; The functions that it calls do not stop: if they need too many turns, the stretch is done again with more (F = 2).
;
; A list is an int4: where it starts, how many it has, how many fit, and what it is (1 = lent, 2 = with a fixed size). The lent ones
; are all together in c, once each. The others are in h, where each work has the same room (N[3]) and takes from it as it needs (N[2]):
; a list that grows doubles its place, and what a called function took goes back when it answers. Nobody says how much room there has
; to be: if it is not enough (F = 4) the work starts again with twice as much (placa.inc).

CV_ALONE = 0                     ; a variable of the card, in card_vars after its name: a number,
CV_LENT = 1                     ; a list that somebody gives,
CV_OWN   = 2                     ; a list of its own

CARD_ROOM = 128                 ; bytes written for each byte read, at most: "G a H< b TAA" is 12 and becomes some 300

macro say [t] { common call card_say
  db t, 0 }

C_NAME_OF = 0                   ; a function: its name,
C_NAME_LEN = 8
C_TEXT = 16                     ; its translation, 0 = there is none
C_TEXT_LEN = 24
C_PLACE = 28                    ; and where it is with the texts of the program
C_ENTRY = 32

card_say:                               ; the text after the call -> rdi
        pop rdx
.next:  mov al, [rdx]
        inc rdx
        test al, al
        jz .end
        stosb
        jmp .next
.end:   jmp rdx

card_number:                            ; rax -> rdi, in digits
        push rbx
        mov ebx, 10
        xor ecx, ecx
.digit: xor edx, edx
        div rbx
        push rdx
        inc ecx
        test rax, rax
        jnz .digit
.put:   pop rax
        add al, '0'
        stosb
        dec ecx
        jnz .put
        pop rbx
        ret

; What was written from rdx on goes to rax, before what is there
card_front:
        push rsi
        push rbx
        mov rbx, rdi
        sub rbx, rdx                    ; bytes to move
        jz .end
        push rdi
        push rax
        push rdx
        mov rsi, rdx
        mov rdi, [card_aside]
        mov rcx, rbx
        rep movsb
        pop rcx
        mov rax, [rsp]
        sub rcx, rax                    ; bytes that go back
        mov rdi, [rsp+8]
        dec rdi
        mov rsi, rdi
        sub rsi, rbx
        std
        rep movsb
        cld
        mov rsi, [card_aside]
        pop rdi
        mov rcx, rbx
        rep movsb
        pop rdi
.end:   pop rbx
        pop rsi
        ret

same_word:                              ; rax = where a name is kept: is it the current token? zero flag. Keeps rax
        mov ecx, [rax+8]
        cmp ecx, [tok_len]
        jne .end
        push rsi rdi
        mov rsi, [rax]
        mov rdi, [tok_ptr]
        repe cmpsb
        pop rdi rsi
.end:   ret

find_word:                              ; the current token, in the list rax of ecx entries of edx bytes -> rax, or carry
        mov r8d, ecx
        mov r9d, edx
.next:  sub r8d, 1
        jc .end
        call same_word
        je .found
        add rax, r9
        jmp .next
.found: clc
.end:   ret

add_word:                               ; rax = room for one more
        mov rcx, [tok_ptr]
        mov [rax], rcx
        mov ecx, [tok_len]
        mov [rax+8], ecx
        ret

is_card_row:                            ; the current token names one of them: no carry
        mov rax, [card_rows]
        mov ecx, [ncard_rows]
        mov edx, 16
        jmp find_word

card_prepare:
        push rbx r12 r13 r14 r15
        mov [ncard_rows], 0
        mov [ncard_funcs], 0
        mov [card_bytes], 0
        call rewind
        xor ebx, ebx
.count: cmp [tok], K_EOF
        je .counted
        cmp [tok], K_FP
        sete al
        movzx eax, al
        add ebx, eax
        call next_token
        jmp .count
.counted:
        test ebx, ebx
        jz .end
        mov rcx, [src_len]
        lea rcx, [rcx*4+64]
        call reserve
        mov [card_rows], rax
        mov rcx, [src_len]
        lea rcx, [rcx*4+64]
        call reserve
        mov [card_funcs], rax
        call rewind
.rows:  cmp [tok], K_EOF
        je .rows_read
        cmp [tok], K_FP
        jne .no_row
        call next_token
        cmp [tok], K_NAME
        jne .rows
        call is_card_row
        jnc .no_row
        mov eax, [ncard_rows]
        inc [ncard_rows]
        shl rax, 4
        add rax, [card_rows]
        call add_word
.no_row:
        call next_token
        jmp .rows
.rows_read:
        call rewind
.works: cmp [tok], K_EOF
        je .works_read
        cmp [tok], K_FB
        jne .no_work
        call next_token
        cmp [tok], K_NAME
        jne .works
        call is_card_row
        jc .no_work
        call next_token
        cmp [tok], K_MI
        jne .works
        call next_token
        cmp [tok], K_NAME
        jne .works
        mov rax, [card_funcs]
        mov ecx, [ncard_funcs]
        mov edx, C_ENTRY
        call find_word
        jnc .no_work
        mov eax, [ncard_funcs]
        inc [ncard_funcs]
        shl rax, 5                      ; C_ENTRY
        add rax, [card_funcs]
        call add_word
.no_work:
        call next_token
        jmp .works
.works_read:
        mov rcx, [src_len]
        shl rcx, 4
        add rcx, 10000h
        call reserve
        mov [card_vars], rax
        mov rcx, [src_len]
        shl rcx, 4
        add rcx, 10000h
        call reserve
        mov [card_calls], rax
        mov rcx, [src_len]
        imul rcx, rcx, CARD_ROOM
        add rcx, 10000h
        call reserve
        mov [card_aside], rax
        mov rcx, [src_len]
        shl rcx, 5
        add rcx, 10000h
        call reserve
        mov [card_heads], rax
        mov r15, [card_funcs]
        mov r14d, [ncard_funcs]
.each:  dec r14d
        js .end
        call card_translate
        add r15, C_ENTRY
        jmp .each
.end:   pop r15 r14 r13 r12 rbx
        ret

; r15 = a function of the list: its translation, if it has one
card_translate:
        push rsi r14 r15
        push rdi
        mov rcx, [src_len]
        imul rcx, rcx, CARD_ROOM
        add rcx, 10000h
        call reserve
        mov rdi, rax
        mov [card_start], rax
        mov [card_stack], rsp
        add rdi, 8                      ; how many places each work needs, and 1 if it has lists of its own
        mov [card_own], 0
        mov rax, [card_heads]
        mov [card_heads_end], rax
        mov rax, [card_calls]
        mov rcx, [r15]
        mov [rax], rcx
        mov ecx, [r15+8]
        mov [rax+8], ecx
        mov [ncard_calls], 1
        mov [card_which], 0
.next:  call card_function
        inc [card_which]
        mov eax, [card_which]
        cmp eax, [ncard_calls]
        jb .next
        ; before them, what they use
        push rdi
        lea rdx, [t_card_tools]
        call card_copy
        mov rsi, [card_heads]
        mov rcx, [card_heads_end]
        sub rcx, rsi
        rep movsb
        mov rax, [card_start]
        mov edx, [card_own]
        mov [rax+4], edx
        pop rdx
        add rax, 8
        call card_front
        mov rax, [card_start]
        mov [r15+C_TEXT], rax
        mov rcx, rdi
        sub rcx, rax
        mov [r15+C_TEXT_LEN], ecx
        lea ecx, [rcx+16]
        add [card_bytes], rcx
.end:   pop rdi
        pop r15 r14 rsi
        ret
card_refuse:                            ; from anywhere inside: the card does not know that
        mov rsp, [card_stack]
        jmp card_translate.end

card_copy:                              ; rdx = a text that ends in 0
        mov al, [rdx]
        inc rdx
        test al, al
        jz .end
        stosb
        jmp card_copy
.end:   ret

macro expect kind { cmp [tok], kind
  jne card_refuse
  call next_token }

; The function [card_which] of card_calls
card_function:
        mov [ncard_vars], 0
        mov [card_loops], 0
        mov [card_tags], 0
        mov r12d, [card_which]
        shl r12, 4
        add r12, [card_calls]
        call rewind
.seek:  cmp [tok], K_EOF
        je card_refuse
        mov eax, [tok]
        mov ebx, eax
        call next_token
        cmp ebx, K_M
        jne .seek
        cmp [tok], K_NAME
        jne .seek
        mov rax, r12
        call same_word
        jne .seek
        call next_token
        cmp [tok], K_L
        jne .body
.param: call next_token
        cmp [tok], K_NAME
        jne card_refuse
        push [tok_ptr]
        mov eax, [tok_len]
        push rax
        call next_token
        mov [card_kind], CV_ALONE
        cmp [tok], K_F
        jne .single
        cmp dword [tok_val], 1
        jne card_refuse
        mov [card_kind], CV_LENT
        call next_token
.single:
        mov ecx, [tok_len]
        pop rax
        mov [tok_len], eax
        pop rdx
        xchg [tok_ptr], rdx
        push rdx
        push rcx
        call card_new
        pop rcx
        mov [tok_len], ecx
        pop [tok_ptr]
        cmp [tok], K_INT
        je .typed
        cmp [tok], K_LOG
        jne card_refuse
.typed: call next_token
        cmp [tok], K_COMMA
        je .param
        expect K_A
.body:  mov eax, [ncard_vars]
        mov [r12+12], eax
        push rdi
        push rax
        call card_block
        cmp [tok], K_M
        je .read
        cmp [tok], K_EOF
        jne card_refuse
.read:  cmp [card_tags], 0              ; without TAG it only shows, writes or greets
        je card_refuse
        pop rbx                         ; its parameters
        pop r13                         ; where it starts
        cmp [card_which], 0
        jne .called
        ; the one of the row: what it keeps between stretches
        say 'if(FF&4){E(0)=-3;return;}if((FF&2)&&!last){'
        cmp [card_own], 0
        jne .again                      ; its lists already changed: from the beginning
        say 'L[1]=1;return;}'
        jmp .told
.again: say 'E(0)=-4;return;}'
.told:  say 'if(FF||R>>61!=R>>63){E(0)=-2;return;}if(P>0){E(0)=P;'
        call card_places
        say 'L[0]=1;return;}E(1)=R;E(2)=R^20261229;E(0)=-1;}', 10
        call card_top
        inc eax                         ; how much of its room is taken goes last
        mov rcx, [card_start]
        mov [rcx], eax
        push rdi
        push rax
        say '__kernel void K(__global long*s,__global int*L,int turns,int last,__global long*H,__global const long*c,int room){int g=get_global_id(0);__global long*e=s+(long)(g/64)*64*'
        pop rax
        call card_number
        say '+g%64;', 10, 'if(E(0)<0)return;int Q=(int)E(0),P=0,FF=0,NN[4];int*F=&FF,*N=NN;N[0]=N[1]=turns;N[2]=(int)E('
        call card_top
        call card_number
        say ');N[3]=room;long R=0;__global long*h=H+(long)(g/64)*64*room+g%64;'
        xor ebx, ebx
        mov r14d, 2
.load:  cmp ebx, [ncard_vars]
        jae .front
        call card_kind_of
        test eax, eax
        jnz .load_list
        say 'long v'
        mov eax, ebx
        call card_number
        say '=E('
        mov eax, r14d
        call card_number
        say ');'
        jmp .loaded
.load_list:
        say 'int4 l'
        mov eax, ebx
        call card_number
        say '=(int4)(as_int2(E('
        mov eax, r14d
        call card_number
        say ')),as_int2(E('
        inc r14d
        mov eax, r14d
        call card_number
        say ')));'
.loaded:
        inc r14d
        inc ebx
        jmp .load
.called:
        say 'return 0;}', 10
        push rdi
        say 'long f'
        mov eax, [card_which]
        call card_number
        say '('
        xor r14d, r14d
.name:  cmp r14d, ebx
        jae .named
        call .declare
        say ','
        inc r14d
        jmp .name
.named: say 'U)'
        push rsi                        ; the others have to know it before
        push rdi
        mov rsi, [rsp+16]
        mov rcx, rdi
        sub rcx, rsi
        mov rdi, [card_heads_end]
        rep movsb
        mov ax, 0A3Bh                   ; ;
        stosw
        mov [card_heads_end], rdi
        pop rdi
        pop rsi
        say '{int TT=N[2];'
.local: cmp r14d, [ncard_vars]
        jae .front
        call .declare
        say '=0;'
        inc r14d
        jmp .local
.declare:
        push rbx
        mov ebx, r14d
        call card_kind_of
        test eax, eax
        jnz .list
        say 'long v'
        jmp .its
.list:  say 'int4 l'
.its:   mov eax, ebx
        call card_number
        pop rbx
        ret
.front: pop rdx
        mov rax, r13
        jmp card_front

card_kind_of:                           ; ebx = a variable -> eax
        mov eax, ebx
        shl rax, 4
        add rax, [card_vars]
        mov eax, [rax+12]
        ret

card_top:                               ; -> eax = the place after the variables: a number takes one, a list two
        push rbx
        mov ebx, [ncard_vars]
        lea edx, [rbx+2]
.next:  dec ebx
        js .end
        call card_kind_of
        test eax, eax
        setnz al
        movzx eax, al
        add edx, eax
        jmp .next
.end:   mov eax, edx
        pop rbx
        ret

card_places:                            ; what is lent does not change
        push r14
        xor ebx, ebx
        mov r14d, 2
.save:  cmp ebx, [ncard_vars]
        jae .end
        call card_kind_of
        cmp eax, CV_LENT
        je .lent
        cmp eax, CV_OWN
        je .own
        say 'E('
        mov eax, r14d
        call card_number
        say ')=v'
        mov eax, ebx
        call card_number
        say ';'
        jmp .saved
.own:   say 'E('
        mov eax, r14d
        call card_number
        say ')=as_long(l'
        mov eax, ebx
        call card_number
        say '.xy);E('
        lea eax, [r14+1]
        call card_number
        say ')=as_long(l'
        mov eax, ebx
        call card_number
        say '.zw);'
.lent:  inc r14d
.saved: inc r14d
        inc ebx
        jmp .save
.end:   say 'E('
        mov eax, r14d
        call card_number
        say ')=N[2];'
        pop r14
        ret

card_new:                               ; the current token is a variable, new or not, of card_kind -> eax = its number
        call card_known
        jc .new
        mov ecx, [card_kind]
        cmp ecx, [rdx+12]
        jne card_refuse
        ret
.new:   mov eax, [ncard_vars]
        inc [ncard_vars]
        push rax
        shl rax, 4
        add rax, [card_vars]
        mov edx, [card_kind]
        mov [rax+12], edx
        call add_word
        pop rax
        ret
card_known:                             ; if it is not there, carry; if it is, rdx = where
        mov rax, [card_vars]
        mov ecx, [ncard_vars]
        mov edx, 16
        call find_word
        jc .end
        mov rdx, rax
        sub rax, [card_vars]
        shr rax, 4
.end:   ret

card_list:                              ; the current token is a list -> eax = its number, edx = its kind
        cmp [tok], K_NAME
        jne card_refuse
        call card_known
        jc card_refuse
        mov edx, [rdx+12]
        test edx, edx
        jz card_refuse
        ret
card_is_list:                           ; the same, without demanding: carry if it is not
        cmp [tok], K_NAME
        jne .no
        call card_known
        jc .no
        mov edx, [rdx+12]
        cmp edx, 1
        ret
.no:    stc
        ret

card_put_list:                          ; eax
        mov byte [rdi], 'l'
        inc rdi
        mov eax, eax
        jmp card_number

card_put_var:                           ; eax
        mov byte [rdi], 'v'
        inc rdi
        mov eax, eax
        jmp card_number

; ---------------------------------------------------------------- sentences

; Up to a word that ends the block. In the function of the row, what has no loops goes in groups that are only done when Q is 0, and
; a group ends where something may have changed it
card_block:
        cmp rsp, [stack_limit]
        jb card_refuse
        push r12 r13 r14 r15
        xor r14d, r14d                  ; 1 = a group is open
.next:  mov r13, rdi
        mov r15d, [card_loops]
        mov r12d, [card_tags]
        mov eax, [tok]
        cmp eax, K_Z
        je .let
        cmp eax, K_W
        je .let
        cmp eax, K_I
        je .zero
        cmp eax, K_F
        je .list
        cmp eax, K_FZ
        je .place
        cmp eax, K_FB
        je .more
        cmp eax, K_FJ
        je .less
        cmp eax, K_S
        je .if
        cmp eax, K_G
        je .while
        cmp eax, K_TAG
        je .answer
        cmp eax, K_TAA
        je .end
        cmp eax, K_KR
        je .end
        cmp eax, K_Y
        je .end
        cmp eax, K_DE
        je .end
        cmp eax, K_M
        je .end
        cmp eax, K_EOF
        jne card_refuse
.end:   test r14d, r14d
        jz .out
        say '}'
.out:   pop r15 r14 r13 r12
        ret

.let:   call next_token
        cmp [tok], K_NAME
        jne card_refuse
        push [tok_ptr]
        mov eax, [tok_len]
        push rax
        call next_token
        mov [card_kind], CV_ALONE
        call card_is_list
        jc .value
        mov [card_kind], CV_OWN
        call card_put_list
        say ',X);'
        call next_token
        expect K_A
        jmp .kept
.value: call card_or
        expect K_A
        say ';'
        mov [card_kind], CV_ALONE
.kept:  mov rax, [tok_ptr]              ; its name again, for a moment
        mov ecx, [tok_len]
        pop rdx
        mov [tok_len], edx
        pop [tok_ptr]
        push rax
        push rcx
        call card_new
        pop rcx
        mov [tok_len], ecx
        pop [tok_ptr]
        push rdi
        cmp [card_kind], CV_OWN
        je .copy
        call card_put_var
        say '='
        jmp .to
.copy:  mov [card_own], 1
        push rax
        say 'PC(&'
        pop rax
        call card_put_list
        say ','
.to:    pop rdx
        mov rax, r13
        call card_front
        jmp .done

.list:  cmp dword [tok_val], 1
        jne card_refuse
        call next_token
        cmp [tok], K_NAME
        jne card_refuse
        mov [card_kind], CV_OWN
        mov [card_own], 1
        call card_new
        mov r11d, eax
        push r11
        call next_token
        pop r11
        cmp [tok], K_INT
        je .empty
        cmp [tok], K_LOG
        je .empty
        push r11
        cmp [tok], K_OPEN
        jne .values
        call is_sized
        test al, al
        jnz .sized
.values:
        say 'PN(&'
        mov eax, [rsp]
        call card_put_list
        say ');'
.one:   say 'PB(&'
        mov eax, [rsp]
        call card_put_list
        say ','
        call card_or
        say ',X);'
        cmp [tok], K_A
        jne .one
        jmp .written
.sized: say 'PG(&'
        mov eax, [rsp]
        call card_put_list
        say ','
        call next_token
        call card_or
        expect K_CLOSE
        expect K_Z
        say ','
        call card_or
        say ',X);'
.written:
        pop r11
        expect K_A
        jmp .done
.empty: push r11
        call next_token
        say 'PN(&'
        pop rax
        call card_put_list
        say ');'
        expect K_A
        jmp .done

.place: say 'PZ('
        call .which
        call card_value
        say ','
        jmp .put
.more:  say 'PB(&'
        call .which
.put:   call card_or
        say ',X);'
        expect K_A
        jmp .done
.less:  say 'PJ(&'
        call .which
        say 'F);'
        expect K_A
        jmp .done
.which: call next_token
        call card_list
        cmp edx, CV_OWN
        jne card_refuse
        call card_put_list
        say ','
        jmp next_token

.zero:  call next_token
        cmp [tok], K_NAME
        jne card_refuse
        mov [card_kind], CV_ALONE
        call card_new
        call card_put_var
        say '=0;'
        call next_token
        cmp [tok], K_INT
        je .typed
        cmp [tok], K_LOG
        jne card_refuse
.typed: call next_token
        cmp [tok], K_COMMA
        je .zero
        expect K_A
        jmp .done

.answer:
        call next_token
        cmp [tok], K_A
        je card_refuse
        inc [card_tags]
        cmp [card_which], 0
        jne .back
        say 'R='
        call card_or
        say ';Q=-1;'
        expect K_A
        jmp .done
.back:  say '{long r='
        call card_or
        say ';N[2]=TT;return r;}'
        expect K_A
        jmp .done

.if:    call card_if
        jmp .done
.while: call card_while

.done:  cmp [card_which], 0
        jne .next
        cmp r15d, [card_loops]
        jne .alone
        test r14d, r14d
        jnz .grouped
        mov r14d, 1
        push rdi
        say 'if(Q==0){'
        pop rdx
        mov rax, r13
        call card_front
.grouped:
        cmp r12d, [card_tags]
        je .next
        jmp .shut
.alone: test r14d, r14d
        jz .next
        push rdi
        say '}'
        pop rdx
        mov rax, r13
        call card_front
        xor r14d, r14d
        jmp .next
.shut:  say '}'
        xor r14d, r14d
        jmp .next

card_range:                             ; the loops after ebx, up to now: are we going back to one of them?
        say '(Q>='
        lea eax, [rbx+1]
        call card_number
        say '&&Q<='
        mov eax, [card_loops]
        call card_number
        say ')'
        ret

card_if:                                ; S cond T ... [KR cond T ...]* [Y ... | DE ...] TAA
        push rbx r13 r14
.branch:
        call next_token
        mov ebx, [card_loops]
        mov r13, rdi
        call card_or
        mov r14, rdi
        expect K_T
        call card_block
        say '}'
        cmp [card_which], 0
        jne .no_loops
        cmp ebx, [card_loops]
        je .no_loops
        push rdi                        ; there is no need to ask again on the way back
        say '):'
        call card_range
        say '){'
        pop rdx
        mov rax, r14
        call card_front
        push rdi
        say 'if(Q==0?('
        jmp .head
.no_loops:
        push rdi
        say ')){'
        pop rdx
        mov rax, r14
        call card_front
        push rdi
        cmp [card_which], 0
        je .own
        say 'if(('
        jmp .head
.own:   say 'if(Q==0&&('
.head:  pop rdx
        mov rax, r13
        call card_front
        cmp [tok], K_TAA
        je .end
        say 'else '
        cmp [tok], K_KR
        je .branch
        call next_token                 ; Y or DE
        mov ebx, [card_loops]
        mov r13, rdi
        call card_block
        push rdi
        cmp [card_which], 0
        jne .open
        say 'if(Q==0'
        cmp ebx, [card_loops]
        je .shut
        say '||'
        call card_range
.shut:  say ')'
.open:  say '{'
        pop rdx
        mov rax, r13
        call card_front
        say '}'
        cmp [tok], K_TAA
        jne card_refuse
.end:   pop r14 r13 rbx
        jmp next_token

card_while:                             ; G cond ... TAA
        push rbx r13 r14
        call next_token
        mov ebx, [card_loops]
        inc [card_loops]
        mov r13, rdi
        call card_or
        cmp [card_which], 0
        jne .inside
        say '))break;}'
        call card_block
        say 'if(Q<0)break;}'
        push rdi
        say 'if(Q==0||'
        call card_range
        say ')for(;;){if(Q=='
        lea eax, [rbx+1]
        call card_number
        say ')Q=0;if(Q==0){if(--N[0]<0){P='
        lea eax, [rbx+1]
        call card_number
        say ';Q=-1;break;}if(*F||!('
        jmp .head
.inside:
        say '))break;'
        call card_block
        say '}'
        push rdi
        say 'for(;;){if(W(X)||!('
.head:  pop rdx
        mov rax, r13
        call card_front
        cmp [tok], K_TAA
        jne card_refuse
        pop r14 r13 rbx
        jmp next_token

; ---------------------------------------------------------------- values: the same levels as in adn.asm

card_wrap:                              ; what goes before the value that starts at r13: its letter in al
        push rdi
        test al, al
        jz .open
        stosb
.open:  mov byte [rdi], '('
        inc rdi
        pop rdx
        mov rax, r13
        jmp card_front

card_or:
        cmp rsp, [stack_limit]
        jb card_refuse
        push r13
        mov r13, rdi
        call card_and
.more:  cmp [tok], K_NQ
        jne .end
        xor eax, eax
        call card_wrap
        say '||'
        call next_token
        call card_and
        say ')'
        jmp .more
.end:   pop r13
        ret

card_and:
        push r13
        mov r13, rdi
        call card_not
.more:  cmp [tok], K_C
        jne .end
        xor eax, eax
        call card_wrap
        say '&&'
        call next_token
        call card_not
        say ')'
        jmp .more
.end:   pop r13
        ret

card_not:
        cmp [tok], K_P
        jne card_compare
        cmp rsp, [stack_limit]
        jb card_refuse
        call next_token
        say '!('
        call card_not
        say ')'
        ret

card_compare:
        push r13
        push rbx
        mov r13, rdi
        call card_sum
        mov ebx, CC_NE
        cmp [tok], K_P
        je .have
        cmp [tok], K_CMP
        jne .end
        mov rbx, [tok_val]
.have:  xor eax, eax
        call card_wrap
        and ebx, 15
        lea rdx, [t_card_signs]
        mov ax, [rdx+rbx*2]
        stosw
        call next_token
        call card_sum
        say ')'
.end:   pop rbx
        pop r13
        ret

card_sum:
        push r13
        mov r13, rdi
        call card_product
.more:  mov al, 'A'
        cmp [tok], K_BJ
        je .have
        mov al, 'S'
        cmp [tok], K_JB
        jne .end
.have:  call card_wrap
        say ','
        call next_token
        call card_product
        say ',F)'
        jmp .more
.end:   pop r13
        ret

card_product:
        push r13
        mov r13, rdi
        call card_sign
.more:  mov al, 'M'
        cmp [tok], K_BO
        je .have
        mov al, 'D'
        cmp [tok], K_JO
        je .have
        mov al, 'O'
        cmp [tok], K_OJ
        jne .end
.have:  call card_wrap
        say ','
        call next_token
        call card_sign
        say ',F)'
        jmp .more
.end:   pop r13
        ret

card_sign:
        cmp [tok], K_JB
        jne card_value
        cmp rsp, [stack_limit]
        jb card_refuse
        call next_token
        say 'S(0,'
        call card_sign
        say ',F)'
        ret

card_value:
        mov eax, [tok]
        cmp eax, K_NAME
        je .name
        cmp eax, K_NUM
        je .number
        cmp eax, K_YESNO
        je .digits
        cmp eax, K_OPEN
        je .group
        cmp eax, K_LF
        je .place
        cmp eax, K_FH
        je .length
        cmp eax, K_MI
        jne card_refuse
        ; a call
        push rbx r13
        call next_token
        cmp [tok], K_NAME
        jne card_refuse
        mov rax, [card_calls]
        mov ecx, [ncard_calls]
        mov edx, 16
        call find_word
        jnc .known
        mov eax, [ncard_calls]
        inc [ncard_calls]
        shl rax, 4
        add rax, [card_calls]
        push rax
        call add_word
        pop rax
.known: sub rax, [card_calls]
        shr rax, 4
        cmp eax, [card_which]           ; the card does not let a function call itself
        je card_refuse
        test eax, eax
        jz card_refuse
        push rax
        mov byte [rdi], 'f'
        inc rdi
        pop rax
        call card_number
        say '('
        call next_token
        expect K_OPEN
.arg:   cmp [tok], K_CLOSE
        je .last
        call card_is_list
        jc .single
        call card_put_list
        call next_token
        jmp .given
.single:
        call card_or
.given: say ','
        cmp [tok], K_COMMA
        jne .arg_end
        call next_token
        jmp .arg
.arg_end:
        cmp [tok], K_CLOSE
        jne card_refuse
.last:  say 'X)'
        pop r13 rbx
        jmp next_token
.place: call next_token                 ; LF list which
        call card_list
        push rax
        cmp edx, CV_OWN
        je .own
        cmp [card_which], 0
        jne .either
        say 'LC('
        jmp .of
.either:
        say 'LB('                       ; it may be lent by who calls, or to it
        jmp .of
.own:   say 'LH('
.of:    pop rax
        call card_put_list
        say ','
        call next_token
        call card_value
        say ',X)'
        ret
.length:
        call next_token
        call card_list
        push rax
        say '(long)'
        pop rax
        call card_put_list
        say '.y'
        jmp next_token
.name:  call card_known
        jc card_refuse
        cmp dword [rdx+12], CV_ALONE
        jne card_refuse
        call card_put_var
        jmp next_token
.number:
        cmp [tok_big], 0
        jne card_refuse
.digits:
        mov rax, [tok_val]
        call card_number
        mov byte [rdi], 'L'
        inc rdi
        jmp next_token
.group: call next_token
        call card_or
        cmp [tok], K_CLOSE
        jne card_refuse
        jmp next_token

; ---------------------------------------------------------------- with the rest of the compiler

card_store:                             ; once there is a place for the texts
        push rbx r12
        mov rbx, [card_funcs]
        mov r12d, [ncard_funcs]
.next:  dec r12d
        js .end
        mov rdx, [rbx+C_TEXT]
        test rdx, rdx
        jz .none
        mov eax, [texts_len]
        mov [rbx+C_PLACE], eax
        mov r8d, [rbx+C_TEXT_LEN]
        call add_text
.none:  add rbx, C_ENTRY
        jmp .next
.end:   pop r12 rbx
        ret

; Who hires for the row at rbx the function r8 (both kept): is it for the card? If so, no carry, and r10 will have the translation
card_hire:
        push r8
        push [tok_ptr]
        mov eax, [tok_len]
        push rax
        mov rax, [rbx+V_NAME]
        mov [tok_ptr], rax
        mov eax, [rbx+V_LEN]
        mov [tok_len], eax
        call is_card_row
        jc .end
        mov r8, [rsp+16]
        mov eax, [rbx+V_TYPE]
        xor eax, T_ROW
        cmp eax, [r8+F_RET]
        jne .nobody
        cmp eax, T_INT
        je .single
        cmp eax, T_LOG
        jne .nobody
.single:
        mov rax, [r8+F_NAME]
        mov [tok_ptr], rax
        mov eax, [r8+F_LEN]
        mov [tok_len], eax
        mov rax, [card_funcs]
        mov ecx, [ncard_funcs]
        mov edx, C_ENTRY
        call find_word
        jc .nobody
        cmp qword [rax+C_TEXT], 0
        je .nobody
        mov edx, [rax+C_PLACE]
        mov ecx, 2
        call emit_load
        emit 49h, 89h, 0C2h             ; mov r10,rax
        jmp .there
.nobody:
        emit 45h, 31h, 0D2h             ; xor r10d,r10d
.there: clc
.end:   pop rax
        mov [tok_len], eax
        pop [tok_ptr]
        pop r8
        ret

t_card_signs:                           ; by the condition code of the comparison
        db '    ', '    ', '==!=', '    ', '    ', '    ', '< >=', '<=> '
t_card_tools:
        db '#define E(i) e[(i)*64]', 10
        db '#define U int*F,int*N,__global long*h,__global const long*c', 10
        db '#define X F,N,h,c', 10
        db '#define HP(i) h[(long)(i)*64]', 10
        db 'long A(long a,long b,int*F){long r=(long)((ulong)a+(ulong)b);if(((a^r)&(b^r))<0)*F|=1;return r;}', 10
        db 'long S(long a,long b,int*F){long r=(long)((ulong)a-(ulong)b);if(((a^b)&(a^r))<0)*F|=1;return r;}', 10
        db 'long M(long a,long b,int*F){long r=(long)((ulong)a*(ulong)b);if(mul_hi(a,b)!=(r>>63))*F|=1;return r;}', 10
        db 'int Z(long a,long b,int*F){if(b==0||(b==-1&&a<=-0x7fffffffffffffffL)){*F|=1;return 1;}return 0;}', 10
        db 'long D(long a,long b,int*F){if(Z(a,b,F))return 0;if(a==(int)a&&b==(int)b&&b!=-1)return (int)a/(int)b;return a/b;}', 10
        db 'long O(long a,long b,int*F){if(Z(a,b,F))return 0;if(a==(int)a&&b==(int)b&&b!=-1)return (int)a%(int)b;return a%b;}', 10
        db 'int W(U){if(*F)return 1;if(--N[0]<-N[1]){*F|=2;return 1;}return 0;}', 10
        db 'int T(int4 l,long i,int*F){if((ulong)(i-1)<(ulong)l.y)return 1;*F|=1;return 0;}', 10
        db 'long LC(int4 l,long i,U){return T(l,i,F)?c[l.x+(int)i-1]:0;}', 10
        db 'long LH(int4 l,long i,U){return T(l,i,F)?HP(l.x+(int)i-1):0;}', 10
        db 'long LB(int4 l,long i,U){return (l.w&1)?LC(l,i,X):LH(l,i,X);}', 10
        ; room for n of them, with the first ones kept
        db 'int PR(int4*l,int n,int kept,U){int t=N[2],x=(*l).x;if(n<=(*l).z)return 1;if((*l).z&&x+(*l).z==t)t=x;'
        db 'if(n>N[3]-t){*F|=4;return 0;}if(t!=x)for(int k=0;k<kept;k++)HP(t+k)=HP(x+k);'
        db 'N[0]-=kept>>2;(*l).x=t;(*l).z=n;N[2]=t+n;return 1;}', 10
        db 'void PN(int4*l){(*l).y=0;(*l).w=0;}', 10
        db 'void PJ(int4*l,int*F){if((*l).w||!(*l).y)*F|=1;else (*l).y--;}', 10
        db 'void PZ(int4 l,long i,long v,U){if(T(l,i,F))HP(l.x+(int)i-1)=v;}', 10
        db 'void PB(int4*l,long v,U){int n=(*l).y;if((*l).w){*F|=1;return;}'
        db 'if(n==(*l).z&&!PR(l,n?2*n:2,n,X))return;HP((*l).x+n)=v;(*l).y=n+1;}', 10
        db 'void PG(int4*l,long n,long v,U){if(n<1||n>0x3fffffff){*F|=1;return;}if(!PR(l,(int)n,0,X))return;'
        db 'for(int k=0;k<(int)n;k++)HP((*l).x+k)=v;N[0]-=(int)n>>2;(*l).y=(int)n;(*l).w=2;}', 10
        db 'void PC(int4*l,int4 s,U){int n=s.y;if(!PR(l,n,0,X))return;'
        db 'for(int k=0;k<n;k++)HP((*l).x+k)=(s.w&1)?c[s.x+k]:HP(s.x+k);N[0]-=n>>2;(*l).y=n;(*l).w=s.w&2;}', 10, 0
