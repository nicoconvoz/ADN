; The card (placa.inc): a function given to a row  FP row TYPE A  is also written in the language of the video card, OpenCL C, and
; travels with the texts of the program. The machine code of always is made too: the rowers do whatever the card cannot.
;
; Before anything is compiled, the source is read once: which rows are for the card, and which functions they get. The ones made of
; integers, si and no, lists of them, counts, S, G and calls to others like them are translated. If there is anything else, there is no
; translation, and the rowers do those works: nobody has to know what the card understands.
;
; There a number has 64 bits, or twice as many, or four or eight times. Which one is not known here: each count, variable, list and
; answer has a number of its own (a site), and what is written are macros (placa.cl) that look for the width of their site, W1, W2...
; Whoever builds the program there (placa.inc) says them. A count that goes past its width says which one it was (F = 8).
; The card cannot be kept for long, because it also draws the screen. So the function stops at the start of any of its loops when
; its turns are over (N), and later goes on from there: each loop has a number, Q says to which one it is going back
; (0 = none: it is computing; -1 = it stopped), and what is not on the way there is not done.
; The functions that it calls do not stop: if they need too many turns, the stretch is done again with more (F = 2).
;
; A list is an int4: where it starts, how many it has, how many fit, and what it is (1 = lent, 2 = with a fixed size). The lent ones
; are all together in c, once each. The others are in h, where each work has the same room (N[3]) and takes from it as it needs (N[2]):
; a list that grows doubles its place, and what a called function took goes back when it answers. Nobody says how much room there has
; to be: if it is not enough (F = 4) the work starts again with twice as much (placa.inc).
;
; A matrix, or anything with more dimensions, is a list with its places row by row, and next to it goes a vector, d, with its sizes: 4, 8
; or 16 numbers, and 1 in the ones that it does not have. Nobody has to look for them in the memory of the card, which is slow.
; What is done with whole ones is in placa_matrices.inc.

CV_ALONE = 0                     ; a variable of the card, in card_vars after its name: a number,
CV_LENT = 1                     ; a list that somebody gives,
CV_OWN   = 2                     ; a list of its own. Then, its site, and above
CV_RANK  = 24                    ; how many dimensions a list has
CARD_RANKS = 16                  ; the card keeps them side by side in a vector, and there is none larger

CARD_ROOM = 128                 ; bytes written for each byte read, at most: "G a H< b TAA" is 12 and becomes some 300

macro say [t] { common call card_say
  db t, 0 }

C_NAME_OF = 0                   ; a function: its name,
C_NAME_LEN = 8
C_TEXT = 16                     ; its translation, 0 = there is none
C_TEXT_LEN = 24
C_PLACE = 28                    ; and where it is with the texts of the program
CT_BACK = 8                     ; of a translation, as in placa.inc
CT_COUNT = 12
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
        push rbx rbp r12 r13 r14 r15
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
        mov rcx, [src_len]
        shl rcx, 2
        add rcx, 10000h
        call reserve
        mov [card_table], rax
        mov r15, [card_funcs]
        mov r14d, [ncard_funcs]
.each:  dec r14d
        js .end
        call card_translate
        add r15, C_ENTRY
        jmp .each
.end:   pop r15 r14 r13 r12 rbp rbx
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
        mov [card_sites], 1             ; 0 = a number written there, a count of places, si or no: 64 bits are enough
        mov [card_id], 0
        mov [card_own], 0
        mov rax, [card_heads]
        mov [card_heads_end], rax
        mov rax, [card_calls]
        mov rcx, [r15]
        mov [rax], rcx
        mov ecx, [r15+8]
        mov [rax+8], ecx
        mov dword [rax+12], 1           ; the site of its answer
        inc [card_sites]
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
        pop rdx
        mov rax, [card_start]
        call card_front
        ; and before all, for who builds it: CT_*
        push rdi
        xor eax, eax
        stosq                           ; CT_BACK and CT_COUNT, later
        mov eax, [card_own]
        stosd
        mov eax, [card_sites]
        stosd
        mov eax, [card_nargs]
        stosd
        mov eax, [ncard_table]
        stosd
        mov ecx, eax
        mov rsi, [card_table]
        rep movsd
        pop rdx
        mov rax, [card_start]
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
        mov [card_inner], 0
        mov [card_calling], 0
        mov eax, [card_sites]
        mov [card_since], eax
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
        mov [card_rank], 0
        cmp [tok], K_F
        jne .single
        call card_ranks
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
        cmp [tok], K_L                  ; it may ask in more than one line
        je .param
.body:  mov eax, [ncard_vars]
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
        mov [card_nargs], ebx
        mov ecx, [ncard_vars]
        mov [ncard_table], ecx
        mov rdx, [card_vars]
        mov r8, [card_table]
.table: dec ecx
        js .tabled
        mov rax, rcx
        shl rax, 4
        mov eax, [rdx+rax+12]
        mov [r8+rcx*4], eax
        jmp .table
.tabled:
        ; the one of the row: what it keeps between stretches
        say 'if(FF==4){E(0)=-3;return;}if(FF==8){E(0)=-6;E(1)=N[4];return;}if(FF==2&&!last){'
        cmp [card_own], 0
        jne .again                      ; its lists already changed: from the beginning
        say 'L[1]=1;return;}'
        jmp .told
.again: say 'E(0)=-4;return;}'
.told:  say 'if(FF){E(0)=-2;return;}if(P>0){E(0)=P;'
        call card_places
        say 'L[0]=1;return;}SA(1)E(0)=-1;}', 10
        push rdi
        say 'enum{P0=2'                 ; where each variable is kept, and last how much of its room is taken
        xor ebx, ebx
.where: cmp ebx, [ncard_vars]
        jae .placed
        say ',P'
        lea eax, [rbx+1]
        cmp eax, [ncard_vars]
        je .top
        call card_number
        jmp .after
.top:   say 'T'
.after: call card_kind_of
        test eax, eax
        jnz .two
        say '=PL('
        mov eax, ebx
        call card_site
        call card_number
        say ','
        call card_put_place
        say ')'
        jmp .one_more
.two:   say '='
        call card_put_place
        say '+'
        call card_shape_of
        shr eax, 1
        add eax, 2
        call card_number
.one_more:
        inc ebx
        jmp .where
.placed:
        test ebx, ebx
        jnz .some
        say ',PT=2'
.some:  say '};__kernel void K(__global long*s,__global int*L,int turns,int last,__global long*H,__global const long*c,int room,__global int*w,int places){'
        say 'int g=get_global_id(0);__global long*e=s+(long)(g/64)*64*places+g%64;', 10
        say 'if(E(0)<0)return;int Q=(int)E(0),P=0,FF=0,NN[5];int*F=&FF,*N=NN;N[0]=N[1]=turns;N[2]=(int)E(PT);N[3]=room;V(1) R=0;'
        say '__global long*h=H+(long)(g/64)*64*room+g%64;'
        xor ebx, ebx
.load:  cmp ebx, [ncard_vars]
        jae .front
        call card_kind_of
        test eax, eax
        jnz .load_list
        say 'V('
        mov eax, ebx
        call card_site
        call card_number
        say ') v'
        mov eax, ebx
        call card_number
        say '=LD('
        mov eax, ebx
        call card_site
        call card_number
        say ','
        call card_put_place
        say ');'
        jmp .loaded
.load_list:
        say 'int4 l'
        mov eax, ebx
        call card_number
        say '=(int4)(as_int2(E('
        call card_put_place
        say ')),as_int2(E('
        call card_put_place
        say '+1)));'
        call card_shape_of
        jz .loaded
        mov r14d, eax
        call card_put_shape
        say '=(int'
        mov eax, r14d
        call card_number
        say ')('
        xor r12d, r12d
.size:  say 'as_int2(E('
        call card_put_place
        say '+'
        lea eax, [r12+2]
        call card_number
        say '))'
        inc r12d
        lea eax, [r12*2]
        cmp eax, r14d
        je .sizes
        say ','
        jmp .size
.sizes: say ');'
.loaded:
        inc ebx
        jmp .load
.called:
        say 'return 0;}', 10
        push rdi                        ; who calls it does not know the sites of what it gets: f3a0 is the first of f3
        mov rdi, [card_heads_end]
        xor r14d, r14d
.known: cmp r14d, ebx
        jae .all_known
        say '#define W'
        call .argument
        say ' W'
        mov eax, r14d
        call card_site
        call card_number
        say 10, 'enum{'
        call .argument
        say '='
        mov eax, r14d
        call card_site
        call card_number
        say '};', 10
        inc r14d
        jmp .known
.argument:
        say 'f'
        mov eax, [card_which]
        call card_number
        say 'a'
        mov eax, r14d
        jmp card_number
.all_known:
        mov [card_heads_end], rdi
        mov rdi, [rsp]
        cmp [card_calling], 0           ; the card is slow to go to a function and back. One that calls no other goes where it is
        jne .apart                      ; called; the rest do not, or a chain of them would make the text grow without end
        say 'FN '
.apart: say 'V('
        mov eax, [r12+12]
        call card_number
        say ') f'
        mov eax, [card_which]
        call card_number
        say '('
        xor r14d, r14d
.name:  cmp r14d, ebx
        jae .named
        call .declare
        say ','
        call .sized
        jz .no_shape
        say ','
.no_shape:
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
        say '{int TT=N[2];N[0]-='      ; what is not in its loops
        mov eax, [card_sites]
        sub eax, [card_since]
        sub eax, [card_inner]
        call card_number
        say ';'
.local: cmp r14d, [ncard_vars]
        jae .front
        call .declare
        say '=0;'
        call .sized
        jz .no_sizes
        say '=0;'
.no_sizes:
        inc r14d
        jmp .local
.sized: push rbx                        ; its sizes, if it has more than one: then, no zero flag
        mov ebx, r14d
        call card_shape_of
        jz .unshaped
        call card_put_shape
        test rsp, rsp
.unshaped:
        pop rbx
        ret
.declare:
        push rbx
        mov ebx, r14d
        call card_kind_of
        test eax, eax
        jnz .list
        say 'V('
        mov eax, ebx
        call card_site
        call card_number
        say ') v'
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
        and eax, 3
        ret

card_shape_of:                          ; ebx = a variable -> eax = the numbers of its vector of sizes, zero flag = it has none
        mov eax, ebx
        call card_rank_of
        cmp eax, 2
        jb .none
        dec eax                         ; 4, 8 or 16
        or eax, 3
        bsr ecx, eax
        mov eax, 2
        shl eax, cl
        ret
.none:  xor eax, eax
        ret

card_put_shape:                         ; ebx = a variable, eax = the numbers of its vector: what declares it
        push rax
        say 'int'
        pop rax
        call card_number
        say ' '
        mov eax, ebx
        jmp card_put_sizes

card_put_place:                         ; ebx = a variable: P and its number, where it is kept between stretches
        mov byte [rdi], 'P'
        inc rdi
        mov eax, ebx
        jmp card_number

card_places:                            ; what is lent does not change
        xor ebx, ebx
.save:  cmp ebx, [ncard_vars]
        jae .end
        call card_kind_of
        cmp eax, CV_LENT
        je .lent
        cmp eax, CV_OWN
        je .own
        say 'ST('
        mov eax, ebx
        call card_site
        call card_number
        say ','
        call card_put_place
        say ',v'
        mov eax, ebx
        call card_number
        say ')'
        jmp .lent
.own:   say 'E('
        call card_put_place
        say ')=as_long(l'
        mov eax, ebx
        call card_number
        say '.xy);E('
        call card_put_place
        say '+1)=as_long(l'
        mov eax, ebx
        call card_number
        say '.zw);'
        call card_shape_of
        jz .lent
        push r12 r13
        mov r12d, eax
        xor r13d, r13d
.size:  say 'E('
        call card_put_place
        say '+'
        mov eax, r13d
        shr eax, 1
        add eax, 2
        call card_number
        say ')=as_long('
        mov eax, ebx
        call card_put_sizes
        say '.s'
        call .one
        call .one
        say ');'
        cmp r13d, r12d
        jb .size
        pop r13 r12
.lent:  inc ebx
        jmp .save
.end:   say 'E(PT)=N[2];'
        ret
.one:   mov eax, r13d
        inc r13d
        jmp card_digit

card_digit:                             ; eax = one of the numbers of a vector: 0 to f
        lea rdx, [t_card_digits]
        mov al, [rdx+rax]
        stosb
        ret

card_new:                               ; the current token is a variable, new or not, of card_kind and card_rank -> eax = its number
        call card_known
        jc .new
        mov ecx, [card_rank]
        shl ecx, CV_RANK
        or ecx, [card_kind]
        mov r8d, [rdx+12]
        and r8d, not (((1 shl CV_RANK) - 1) and -4)
        cmp ecx, r8d
        jne card_refuse
        ret
.new:   mov eax, [ncard_vars]
        inc [ncard_vars]
        push rax
        shl rax, 4
        add rax, [card_vars]
        mov edx, [card_sites]
        inc [card_sites]
        shl edx, 2
        or edx, [card_kind]
        mov ecx, [card_rank]
        shl ecx, CV_RANK
        or edx, ecx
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
        and edx, 3
        jz card_refuse
        ret
card_is_list:                           ; the same, without demanding: carry if it is not
        cmp [tok], K_NAME
        jne .no
        call card_known
        jc .no
        mov edx, [rdx+12]
        and edx, 3
        cmp edx, 1
        ret
.no:    stc
        ret

card_site:                              ; eax = a variable -> eax = its site
        mov eax, eax
        shl rax, 4
        add rax, [card_vars]
        mov eax, [rax+12]
        and eax, (1 shl CV_RANK) - 1
        shr eax, 2
        ret

card_rank_of:                           ; eax = a variable -> eax = its dimensions
        mov eax, eax
        shl rax, 4
        add rax, [card_vars]
        mov eax, [rax+12]
        shr eax, CV_RANK
        ret

card_ranks:                             ; the current token is F and a Roman numeral -> card_rank
        mov rax, [tok_val]
        dec rax
        cmp rax, CARD_RANKS
        jae card_refuse
        inc eax
        mov [card_rank], eax
        ret

card_new_site:                          ; -> eax
        mov eax, [card_sites]
        inc [card_sites]
        ret

card_put_id:                            ; the site of the last value
        mov byte [rdi], ','
        inc rdi
        mov eax, [card_id]
        test eax, eax
        jns card_number
        mov byte [rdi], 'b'             ; a number written there that needs more than 32 bits
        inc rdi
        ret

card_put_list:                          ; eax
        mov byte [rdi], 'l'
        inc rdi
        mov eax, eax
        jmp card_number

card_put_sizes:                         ; eax
        mov byte [rdi], 'd'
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
        call whole_in_it
        jc .value
        pop rax
        mov [whole_len], eax
        pop [whole_name]
        call card_whole
        expect K_A
        jmp .done
.value: call card_or
        expect K_A
        call card_put_id
        say ');'
        mov [card_kind], CV_ALONE
        mov [card_rank], 0
        mov rax, [tok_ptr]              ; its name again, for a moment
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
        push rax
        call card_put_var
        say '=TO('
        pop rax
        call card_site
        call card_number
        say ','
        pop rdx
        mov rax, r13
        call card_front
        jmp .done

.list:  call card_ranks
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
        cmp [card_rank], 1
        ja .rows
        say 'PN('
        mov eax, [rsp]
        call .list_of
        say ')'
.one:   say 'PB('
        mov eax, [rsp]
        call .list_of
        say ','
        call card_or
        call card_put_id
        say ')'
        cmp [tok], K_A
        jne .one
        jmp .written
.rows:  mov eax, [rsp]
        call card_rows_of
        jmp .written
.sized: cmp [card_rank], 1
        ja .sizes
        say 'PG('
        mov eax, [rsp]
        call .list_of
        say ','
        call next_token
        call card_or
        expect K_CLOSE
        expect K_Z
        call card_put_id
        say ','
        call card_or
        call card_put_id
        say ')'
        jmp .written
.sizes: mov eax, [rsp]
        call card_sizes_of
.written:
        pop r11
        expect K_A
        jmp .done
.empty: push r11
        call next_token
        say 'PN('
        pop rax
        call .list_of
        say ')'
        expect K_A
        jmp .done
.list_of:                               ; eax: its site and where it is
        push rax
        call card_site
        call card_number
        say ',&'
        pop rax
        jmp card_put_list

.place: say 'PZ('
        call .which
        push rax
        call card_site
        call card_number
        say ','
        mov eax, [rsp]
        call card_put_list
        say ','
        pop rax
        call card_index
        jmp .put
.more:  say 'PB('
        call .which
        call .list_of
.put:   say ','
        call card_or
        call card_put_id
        say ')'
        expect K_A
        jmp .done
.less:  say 'PJ(&'
        call .which
        call card_put_list
        say ',F);'
        expect K_A
        jmp .done
.which: call next_token                 ; -> eax
        call card_list
        cmp edx, CV_OWN
        jne card_refuse
        push rax
        call next_token
        pop rax
        ret

.zero:  call next_token
        cmp [tok], K_NAME
        jne card_refuse
        mov [card_kind], CV_ALONE
        mov [card_rank], 0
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
        say 'R=TO(1,'
        call card_or
        call card_put_id
        say ');Q=-1;'
        expect K_A
        jmp .done
.back:  say '{V('
        call .own_site
        say ') r=TO('
        call .own_site
        say ','
        call card_or
        call card_put_id
        say ');N[2]=TT;return r;}'
        expect K_A
        jmp .done

.own_site:
        mov eax, [card_which]
        shl rax, 4
        add rax, [card_calls]
        mov eax, [rax+12]
        jmp card_number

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
        mov eax, [card_inner]           ; what a turn costs: the counts of this loop, without the ones of the loops inside, which pay theirs
        push rax
        mov eax, [card_sites]
        push rax
        mov [card_inner], 0
        call card_or
        cmp [card_which], 0
        jne .inside
        say '))break;}'
        call card_block
        say 'if(Q<0)break;}'
        call .price
        push rdi
        say 'if(Q==0||'
        call card_range
        say ')for(;;){if(Q=='
        lea eax, [rbx+1]
        call card_number
        say ')Q=0;if(Q==0){N[0]-='
        mov eax, [card_price]
        call card_number
        say ';if(N[0]<0){P='
        lea eax, [rbx+1]
        call card_number
        say ';Q=-1;break;}if(*F||!('
        jmp .head
.inside:
        say '))break;'
        call card_block
        say '}'
        call .price
        push rdi
        say 'for(;;){if(W('
        mov eax, [card_price]
        call card_number
        say ',X)||!('
.head:  pop rdx
        mov rax, r13
        call card_front
        cmp [tok], K_TAA
        jne card_refuse
        pop r14 r13 rbx
        jmp next_token
.price: pop rdx                         ; what it says, and the ones of who is outside -> card_price
        pop rax
        mov ecx, [card_sites]
        sub ecx, eax                    ; all of its counts
        mov eax, ecx
        sub eax, [card_inner]
        inc eax
        mov [card_price], eax
        pop rax
        add eax, ecx
        mov [card_inner], eax
        jmp rdx

; ---------------------------------------------------------------- values: the same levels as in adn.asm

; Each one leaves its site in card_id

card_wrap:                              ; ( before the value that starts at r13
        push rdi
        mov byte [rdi], '('
        inc rdi
        pop rdx
        mov rax, r13
        jmp card_front

card_open:                              ; al = letter: with the value that starts at r13 a count begins -> ebx = its site
        push rdi
        stosb
        mov byte [rdi], '('
        inc rdi
        call card_new_site
        mov ebx, eax
        call card_number
        call card_put_id
        mov byte [rdi], ','
        inc rdi
        pop rdx
        mov rax, r13
        call card_front
        mov byte [rdi], ','
        inc rdi
        jmp next_token

card_shut:                              ; and it ends
        call card_put_id
        mov byte [rdi], ')'
        inc rdi
        mov [card_id], ebx
        ret

card_or:
        cmp rsp, [stack_limit]
        jb card_refuse
        push r13
        mov r13, rdi
        call card_and
.more:  cmp [tok], K_NQ
        jne .end
        call card_wrap
        say '||'
        call next_token
        call card_and
        say ')'
        mov [card_id], 0
        jmp .more
.end:   pop r13
        ret

card_and:
        push r13
        mov r13, rdi
        call card_not
.more:  cmp [tok], K_C
        jne .end
        call card_wrap
        say '&&'
        call next_token
        call card_not
        say ')'
        mov [card_id], 0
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
        mov [card_id], 0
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
.have:  push rdi
        say 'Q('
        mov eax, [card_id]
        call card_number
        say ','
        pop rdx
        mov rax, r13
        call card_front
        say ','
        and ebx, 15
        lea rdx, [t_card_signs]
        mov ax, [rdx+rbx*2]
        stosw
        say ','
        call next_token
        call card_sum
        call card_put_id
        say ')'
        mov [card_id], 0
.end:   pop rbx
        pop r13
        ret

card_sum:
        push r13
        push rbx
        mov r13, rdi
        call card_product
.more:  mov al, 'A'
        cmp [tok], K_BJ
        je .have
        mov al, 'S'
        cmp [tok], K_JB
        jne .end
.have:  call card_open
        call card_product
        call card_shut
        jmp .more
.end:   pop rbx
        pop r13
        ret

card_product:
        push r13
        push rbx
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
.have:  call card_open
        call card_sign
        call card_shut
        jmp .more
.end:   pop rbx
        pop r13
        ret

card_sign:
        cmp [tok], K_JB
        jne card_value
        cmp rsp, [stack_limit]
        jb card_refuse
        push r13
        push rbx
        mov r13, rdi
        mov [card_id], 0
        say '0L'
        mov al, 'S'
        call card_open
        call card_sign
        call card_shut
        pop rbx
        pop r13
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
        call card_new_site
        mov edx, eax
        pop rax
        mov [rax+12], edx
.known: mov [card_calling], 1
        sub rax, [card_calls]
        shr rax, 4
        cmp eax, [card_which]           ; the card does not let a function call itself
        je card_refuse
        test eax, eax
        jz card_refuse
        mov ebx, eax
        mov byte [rdi], 'f'
        inc rdi
        call card_number
        say '('
        xor r13d, r13d                  ; which argument
        call next_token
        expect K_OPEN
.arg:   cmp [tok], K_CLOSE
        je .last
        call card_is_list
        jc .single
        push rax
        call card_put_list
        mov eax, [rsp]
        call card_rank_of
        cmp eax, 1
        pop rax
        je .no_sizes
        push rax
        say ','
        pop rax
        call card_put_sizes
.no_sizes:
        call next_token
        jmp .given
.single:
        say 'TO(f'
        mov eax, ebx
        call card_number
        say 'a'
        mov eax, r13d
        call card_number
        say ','
        call card_or
        call card_put_id
        say ')'
.given: say ','
        inc r13d
        cmp [tok], K_COMMA
        jne .arg_end
        call next_token
        jmp .arg
.arg_end:
        cmp [tok], K_CLOSE
        jne card_refuse
.last:  say 'X)'
        mov eax, ebx
        shl rax, 4
        add rax, [card_calls]
        mov eax, [rax+12]
        mov [card_id], eax
        pop r13 rbx
        jmp next_token
.place: call next_token                 ; LF list which
        call card_list
        push rax
        call card_site
        push rax
        cmp edx, CV_OWN
        je .own
        cmp [card_which], 0
        jne .either
        say 'LC('
        jmp .of
.either:
        call card_new_site              ; it may be lent by who calls, or to it, and each one has its width
        mov [rsp], rax
        say 'LB('
        jmp .of
.own:   say 'LO('
.of:    mov eax, [rsp]
        call card_number
        say ','
        mov eax, [rsp+8]
        call card_put_list
        say ','
        call next_token
        mov eax, [rsp+8]
        call card_index
        say ')'
        pop rax
        mov [card_id], eax
        pop rax
        ret
.length:
        call next_token
        cmp [tok], K_OPEN
        je .which
        call card_list
        push rax
        say '(long)'
        pop rax
        call card_put_size
        mov [card_id], 0
        jmp next_token
.which: call next_token                 ; FH (list, which)
        call card_list
        push rax
        call next_token
        expect K_COMMA
        say 'GH(IN('
        call card_or
        call card_put_id
        say '),'
        mov eax, [rsp]
        call card_rank_of
        cmp eax, 1
        je .only
        call card_number
        say ',GX(d'
        pop rax
        push rbx
        mov ebx, eax
        call card_number
        call card_shape_of
        pop rbx
        push rax
        say ','
        pop rax
        call card_number
        say '),F)'
        jmp .measured
.only:  say '1,(int16)('
        pop rax
        call card_put_size
        say '),F)'
.measured:
        mov [card_id], 0
        cmp [tok], K_CLOSE
        jne card_refuse
        jmp next_token
.name:  call card_known
        jc card_refuse
        test dword [rdx+12], 3
        jnz card_refuse
        push rax
        call card_site
        mov [card_id], eax
        pop rax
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
        mov rax, [tok_val]
        shr rax, 31
        neg rax
        sbb eax, eax
        mov [card_id], eax
        jmp next_token
.group: call next_token
        call card_or
        cmp [tok], K_CLOSE
        jne card_refuse
        jmp next_token

include 'placa_matrices.inc'

; ---------------------------------------------------------------- with the rest of the compiler

; Once there is a place for the texts, the first ones, side by side. Each one says how far behind it the first is, and how many
; there are: with one of them, all are found
card_store:
        push rbx r12 r13 r14
        mov r14d, [texts_len]
        xor r13d, r13d
        mov rbx, [card_funcs]
        mov r12d, [ncard_funcs]
.count: dec r12d
        js .counted
        cmp qword [rbx+C_TEXT], 1
        sbb r13d, -1
        add rbx, C_ENTRY
        jmp .count
.counted:
        mov rbx, [card_funcs]
        mov r12d, [ncard_funcs]
.next:  dec r12d
        js .end
        mov rdx, [rbx+C_TEXT]
        test rdx, rdx
        jz .none
        mov eax, [texts_len]
        mov [rbx+C_PLACE], eax
        sub eax, r14d
        mov [rdx+CT_BACK-8], eax        ; its length is not there yet
        mov [rdx+CT_COUNT-8], r13d
        mov r8d, [rbx+C_TEXT_LEN]
        call add_text
.none:  add rbx, C_ENTRY
        jmp .next
.end:   pop r14 r13 r12 rbx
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

t_card_digits db '0123456789abcdef'
t_card_signs:                           ; by the condition code of the comparison
        db '    ', '    ', '==!=', '    ', '    ', '    ', '< >=', '<=> '
t_card_tools:
        file 'placa.cl'
        db 0
