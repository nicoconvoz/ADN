; Matrices in the card, and what is done with whole ones, matrices or lists.
;
; Z c a BO b BJ a A is not one thing for the card: each operation is a loop of its own over the places of its result, which stops
; and goes on as the ones that somebody writes do. So a product as large as it may be does not keep the card.
; An operation leaves its result in a list without a name. The last one is of the same site as c, so they only swap their places: nothing
; is copied, c may be in the count, and the next time around both have where to write.
; The numbers alone (a BO (n BJ 1)) are counted before, once.
;
; A product has a gate, the one of the loops (puerta.inc, an idea of Nicolas Astorga): before it starts, both matrices are gone over
; once to know how large a total can get. If it cannot outgrow 64 bits, and their numbers fit in 32, the places are added with nothing
; else to check. If it can, each count is checked as always.
;
; While an expression with whole ones is read, whole_kind says what the last piece was: 1 = a whole one, and eax is its variable;
; 0 = a number, and what it is worth is written from r13 on, as in the other expressions.

PIN = 80000000h                 ; an operand: a variable with a list, PIN + a variable with a number,
NOTHING = -1                    ; or 0
; The ones without a name, by what they are for
HID_PLACE = 1                   ; which place it is going for
HID_GATE  = 2                   ; whether the gate of a product is open
HID_PIN   = 100h                ; numbers
HID_TEMP  = 10000h              ; results on the way, by dimensions
HID_LAST  = 1000000h            ; the last one, by which variable it is for

card_index:                             ; eax = a list, and the current token starts its coordinates: which place, from 1, and its site
        push rbx r12
        mov ebx, eax
        call card_rank_of
        cmp eax, 1
        je .one
        mov r12d, eax
        push rax
        say '('
.size:  dec r12d
        js .sizes
        say 'GI('
        mov eax, ebx
        call card_put_sizes
        say '.s'
        mov eax, r12d
        call card_digit
        say ','
        jmp .size
.sizes: say '0L'
        pop r12
        expect K_OPEN
.next:  say ',IN('
        call card_or
        call card_put_id
        say '),F)'
        dec r12d
        jz .all
        expect K_COMMA
        jmp .next
.all:   expect K_CLOSE
        say '+1),0'
        pop r12 rbx
        ret
.one:   pop r12 rbx
        call card_value
        jmp card_put_id

card_put_size:                          ; eax = a list: how many FH says, its rows if it has them
        push rax
        call card_rank_of
        cmp eax, 1
        pop rax
        je .one
        call card_put_sizes
        say '.s0'
        ret
.one:   call card_put_list
        say '.y'
        ret

card_vector:                            ; eax = a variable: the type of its sizes
        push rbx
        mov ebx, eax
        call card_shape_of
        pop rbx
        push rax
        say 'int'
        pop rax
        jmp card_number

; eax = a matrix just declared: (size, size...) Z value
card_sizes_of:
        push rbx r12
        mov ebx, eax
        say '{'
        mov eax, ebx
        call card_vector
        say ' z=1;'
        xor r12d, r12d
.next:  call next_token
        say 'z.s'
        cmp r12d, [card_rank]
        jae card_refuse
        mov eax, r12d
        call card_digit
        say '=GZ(IN('
        call card_or
        call card_put_id
        say '),F);'
        inc r12d
        cmp [tok], K_COMMA
        je .next
        cmp r12d, [card_rank]
        jne card_refuse
        expect K_CLOSE
        expect K_Z
        say 'PG('
        mov eax, ebx
        call card_block.list_of
        say ',GV'
        call card_shape_of
        call card_number
        say '(z),0,'
        call card_or
        call card_put_id
        say ')'
        mov eax, ebx
        call card_put_sizes
        say '=z;}'
        pop r12 rbx
        ret

; eax = a matrix just declared: its rows
card_rows_of:
        push rbx r12
        mov ebx, eax
        say 'PN('
        mov eax, ebx
        call card_block.list_of
        say ')'
        mov eax, ebx                    ; until it is whole, it has no places
        call card_put_sizes
        say '=0;'
        lea rax, [whole_counts]
        mov ecx, CARD_RANKS
.clear: mov dword [rax], 0
        add rax, 4
        dec ecx
        jnz .clear
        xor r12d, r12d
        call .row
        mov eax, ebx
        call card_put_sizes
        say '=1;'
        xor r12d, r12d
.size:  mov eax, ebx
        call card_put_sizes
        say '.s'
        mov eax, r12d
        call card_digit
        say '='
        lea rax, [whole_counts]
        mov eax, [rax+r12*4]
        call card_number
        say ';'
        inc r12d
        cmp r12d, [card_rank]
        jb .size
        mov eax, ebx
        call card_put_list
        say '.w|=2;'
        pop r12 rbx
        ret
.row:   push r13                        ; at depth r12d
        xor r13d, r13d
.next:  cmp [tok], K_A
        je .end
        cmp [tok], K_CLOSE
        je .end
        lea eax, [r12+1]
        cmp eax, [card_rank]
        je .value
        expect K_OPEN
        inc r12d
        call .row
        dec r12d
        expect K_CLOSE
        jmp .counted
.value: say 'PB('
        mov eax, ebx
        call card_block.list_of
        say ','
        call card_or
        call card_put_id
        say ')'
.counted:
        inc r13d
        jmp .next
.end:   test r13d, r13d
        jz card_refuse
        lea rax, [whole_counts]
        mov ecx, [rax+r12*4]
        test ecx, ecx
        jnz .known
        mov [rax+r12*4], r13d
        mov ecx, r13d
.known: cmp ecx, r13d
        jne card_refuse
        pop r13
        ret

; ---------------------------------------------------------------- is there a whole one ahead?

; Carry = there is not. The reading does not move
whole_in_it:                            ; from here to the end of the sentence
        mov eax, 2
        jmp whole_ahead
whole_next:                             ; in the operand after the current token
        mov eax, 1
        jmp whole_ahead
whole_here:                             ; in the operand that starts here
        xor eax, eax
whole_ahead:
        push rsi rbx r12
        push [tok_val]
        push [tok_ptr]
        irp what, tok, tok_len, line, tok_line, prev_line, tok_big {
          mov ecx, dword [what]
          push rcx }
        mov r12d, eax
        cmp eax, 1
        jne .signs
.sign:  call next_token
.signs: cmp r12d, 2
        je .start
        cmp [tok], K_JB
        je .sign
.start: xor ebx, ebx
.next:  mov eax, [tok]
        cmp eax, K_EOF
        je .no
        cmp eax, K_A
        je .no
        cmp eax, K_NAME
        je .name
        cmp eax, K_OPEN
        je .open
        cmp eax, K_CLOSE
        je .close
        cmp eax, K_LF
        je .one_of
        cmp eax, K_FH
        je .size
        cmp eax, K_MI
        jne .after
        call next_token                 ; what it gets is not in the count
        xor r8d, r8d
        push r8
.given: call next_token
        cmp [tok], K_EOF
        je .given_all
        cmp [tok], K_OPEN
        sete al
        movzx eax, al
        add [rsp], rax
        cmp [tok], K_CLOSE
        jne .deeper
        dec qword [rsp]
.deeper:
        cmp qword [rsp], 0
        jg .given
.given_all:
        pop r8
        jmp .after
.size:  call next_token
        cmp [tok], K_OPEN
        jne .after
        inc ebx
.one_of:
        call next_token
        jmp .after
.name:  call card_is_list
        jnc .end
        jmp .after
.open:  inc ebx
        jmp .after
.close: dec ebx
.after: cmp r12d, 2
        je .go_on
        test ebx, ebx
        jle .no
.go_on: call next_token
        jmp .next
.no:    stc
.end:   irp what, tok_big, prev_line, tok_line, line, tok_len, tok {
          pop rcx
          mov dword [what], ecx }
        pop [tok_ptr]
        pop [tok_val]
        pop r12 rbx rsi
        ret

; ---------------------------------------------------------------- what has no name

card_hidden:                            ; ecx = what for, edx = what it is, with site 0 if it is a new one -> eax = its number
        mov rax, [card_vars]
        xor r8d, r8d
.next:  cmp r8d, [ncard_vars]
        jae .new
        cmp dword [rax+8], -1
        jne .other
        cmp [rax], rcx
        je .end
.other: add rax, 16
        inc r8d
        jmp .next
.new:   mov ecx, ecx
        mov [rax], rcx
        mov dword [rax+8], -1           ; no name is so long
        test edx, ((1 shl CV_RANK) - 1) and -4
        jnz .known
        mov ecx, [card_sites]
        inc [card_sites]
        shl ecx, 2
        or edx, ecx
.known: mov [rax+12], edx
        inc [ncard_vars]
.end:   mov eax, r8d
        ret

whole_place:                            ; -> eax = which place it is going for
        mov ecx, HID_PLACE
        xor edx, edx
        jmp card_hidden

whole_for:                              ; eax = dimensions -> eax = the variable of the sentence
        mov [card_rank], eax
        mov [card_kind], CV_OWN
        mov [card_own], 1
        push [tok_ptr]
        mov eax, [tok_len]
        push rax
        mov rax, [whole_name]
        mov [tok_ptr], rax
        mov eax, [whole_len]
        mov [tok_len], eax
        call card_new
        pop rcx
        mov [tok_len], ecx
        pop [tok_ptr]
        ret

whole_result:                           ; eax = dimensions -> eax = where the result of an operation goes
        cmp [tok], K_A
        je .last
        mov [card_own], 1
        mov edx, eax
        shl edx, CV_RANK
        or edx, CV_OWN
        shl eax, 8
        add eax, HID_TEMP
        add eax, [whole_temps]
        inc [whole_temps]
        mov ecx, eax
        jmp card_hidden
.last:  mov [whole_last], 1
        call whole_for
        lea ecx, [rax+HID_LAST]
        mov eax, eax
        shl rax, 4
        add rax, [card_vars]
        mov edx, [rax+12]               ; the same site
        jmp card_hidden

whole_when:                             ; not on the way back to a loop
        cmp [card_which], 0
        jne .end
        say 'if(Q==0)'
.end:   ret

whole_pin:                              ; the number written from r13 on, to a variable -> eax = PIN + the variable
        call card_put_id
        say ');'
        mov ecx, [whole_pins]
        inc [whole_pins]
        add ecx, HID_PIN
        xor edx, edx
        call card_hidden
        push rax
        push rdi
        call whole_when
        mov eax, [rsp+8]
        call card_put_var
        say '=TO('
        mov eax, [rsp+8]
        call card_site
        call card_number
        say ','
        pop rdx
        mov rax, r13
        call card_front
        pop rax
        or eax, PIN
        ret

; ---------------------------------------------------------------- expressions

card_whole:                             ; the one of a sentence, for whole_name
        push r13
        mov [whole_temps], 0
        mov [whole_pins], 0
        mov [whole_last], 0
        call whole_sum
        cmp [whole_kind], 1
        jne card_refuse
        cmp [tok], K_A
        jne card_refuse
        mov r13d, eax
        call card_rank_of
        call whole_for
        push rax
        call whole_when
        say '{'
        cmp [whole_last], 0
        je .copy
        say 'int4 z='
        mov eax, [rsp]
        call card_put_list
        say ';'
        mov eax, [rsp]
        call card_put_list
        say '='
        mov eax, r13d
        call card_put_list
        say ';'
        mov eax, r13d
        call card_put_list
        say '=z;'
        jmp .sizes
.copy:  say 'PC('
        mov eax, [rsp]
        call card_block.list_of
        say ','
        mov eax, r13d
        call card_put_list
        say ')'
.sizes: mov eax, r13d
        call card_rank_of
        cmp eax, 1
        je .end
        mov eax, [rsp]
        call card_put_sizes
        say '='
        mov eax, r13d
        call card_put_sizes
        say ';'
.end:   say '}'
        pop rax
        pop r13
        ret

whole_sum:
        cmp rsp, [stack_limit]
        jb card_refuse
        push r13 rbx r12
        mov r13, rdi
        call whole_product
.more:  mov ecx, 'A'
        cmp [tok], K_BJ
        je .have
        mov ecx, 'S'
        cmp [tok], K_JB
        jne .end
.have:  cmp [whole_kind], 0
        je .numbers
        push rax rcx
        call next_token
        call whole_product
        cmp [whole_kind], 1
        jne card_refuse
        mov [whole_right_one], eax
        pop rcx rax
        mov [whole_left_one], eax
        mov [whole_op], ecx
        call whole_places
        jmp .more
.numbers:
        mov eax, ecx
        call card_open
        call whole_product
        cmp [whole_kind], 0
        jne card_refuse
        call card_shut
        jmp .more
.end:   pop r12 rbx r13
        ret

whole_product:
        push r13 rbx r12
        mov r13, rdi
        call whole_sign
.more:  mov ecx, 'M'
        cmp [tok], K_BO
        je .have
        mov ecx, 'D'
        cmp [tok], K_JO
        je .have
        mov ecx, 'O'
        cmp [tok], K_OJ
        jne .end
.have:  push rax rcx
        call whole_next
        pop rcx rax
        jc .by_number
        cmp ecx, 'M'
        jne card_refuse
        cmp [whole_kind], 0
        je .number_first
        push rax
        call next_token
        call whole_sign
        mov [whole_right_one], eax
        pop rax
        mov [whole_left_one], eax
        call whole_matrix
        jmp .more
.number_first:
        call whole_pin
        push rax
        call next_token
        call whole_sign
        mov [whole_right_one], eax
        pop rax
        mov [whole_left_one], eax
        mov [whole_op], 'M'
        call whole_places
        jmp .more
.by_number:
        cmp [whole_kind], 0
        je .numbers
        push rax rcx r13
        call next_token
        mov r13, rdi
        call card_sign
        call whole_pin
        mov [whole_right_one], eax
        pop r13 rcx rax
        mov [whole_left_one], eax
        mov [whole_op], ecx
        call whole_places
        jmp .more
.numbers:
        mov eax, ecx
        call card_open
        call card_sign
        call card_shut
        mov [whole_kind], 0
        jmp .more
.end:   pop r12 rbx r13
        ret

whole_sign:
        cmp rsp, [stack_limit]
        jb card_refuse
        call whole_here
        jc .number
        cmp [tok], K_JB
        je .minus
        cmp [tok], K_OPEN
        je .group
        call card_list
        push rax
        call next_token
        pop rax
        mov [whole_kind], 1
        ret
.minus: call next_token
        call whole_sign
        mov [whole_left_one], NOTHING
        mov [whole_right_one], eax
        mov [whole_op], 'S'
        jmp whole_places
.group: call next_token
        call whole_sum
        cmp [tok], K_CLOSE
        jne card_refuse
        push rax
        call next_token
        pop rax
        ret
.number:
        call card_sign
        mov [whole_kind], 0
        ret

; ---------------------------------------------------------------- operations

whole_site:                             ; eax = an operand -> eax = its site
        cmp eax, NOTHING
        je .nothing
        btr eax, 31
        jc card_site
        push rbx
        mov ebx, eax
        call card_kind_of
        cmp eax, CV_OWN
        mov eax, ebx
        pop rbx
        je card_site
        cmp [card_which], 0
        je card_site
        jmp card_new_site               ; it may be lent by who calls, or to it
.nothing:
        xor eax, eax
        ret

whole_value:                            ; eax = an operand, edx = its site, r8 = which place: what is there
        cmp eax, NOTHING
        jne .something
        say '0L'
        ret
.something:
        btr eax, 31
        jc card_put_var
        push rbx r8 rdx
        mov ebx, eax
        call card_kind_of
        cmp eax, CV_OWN
        je .own
        cmp [card_which], 0
        jne .either
        say 'LC('
        jmp .of
.either:
        say 'LB('
        jmp .of
.own:   say 'LO('
.of:    pop rax
        call card_number
        say ','
        mov eax, ebx
        call card_put_list
        say ','
        pop rdx
        call card_copy
        say ',0)'
        pop rbx
        ret

whole_prepare:                          ; r12d = where the result goes, ebx = which place: before the loop
        call whole_when
        say '{'
        mov eax, ebx
        call card_put_var
        say '=0;'
        ret

whole_store:                            ; and where each one ends: PZ(site,list,
        say 'PZ('
        mov eax, r12d
        call card_site
        call card_number
        say ','
        mov eax, r12d
        call card_put_list
        say ','
        ret

; The loop that starts at r13, whose body was written: goes to the next place, and its beginning. rdx = what a turn costs besides the
; counts that it does, which start at site r14d
whole_loop:
        push rdx
        say '}'
        mov eax, ebx
        call card_put_var
        say '=A('
        call .site
        say ','
        call .site
        say ','
        mov eax, ebx
        call card_put_var
        say ',1L,0);}'
        push rdi
        cmp [card_which], 0
        jne .inside
        say 'LP('
        mov eax, [card_loops]
        call card_number
        say ','
        jmp .cost
.inside:
        say 'LN('
.cost:  mov edx, [card_sites]
        sub edx, r14d
        add [card_inner], edx           ; who is outside does not pay for them
        mov rdx, [rsp+8]
        call card_copy
        say ',IN('
        mov eax, ebx
        call card_put_var
        say ','
        call .site
        say ')<'
        mov eax, r12d
        call card_put_list
        say '.y)'
        pop rdx
        mov rax, r13
        call card_front
        pop rdx
        mov [whole_kind], 1
        mov eax, r12d
        ret
.site:  mov eax, ebx
        call card_site
        jmp card_number

; whole_left_one, whole_op and whole_right_one, place by place -> eax = the result
whole_places:
        push rbx r12 r13 r14 r15 rbp
        mov ebp, [whole_left_one]       ; the one that says how the result is
        test ebp, ebp
        cmovs ebp, [whole_right_one]
        mov eax, ebp
        call card_rank_of
        call whole_result
        mov r12d, eax
        call whole_place
        mov ebx, eax
        call whole_prepare
        mov eax, [whole_left_one]
        or eax, [whole_right_one]
        js .fits
        say 'if('                       ; the same shape
        mov eax, ebp
        call card_rank_of
        cmp eax, 1
        je .lengths
        say 'any('
        mov eax, [whole_left_one]
        call card_put_sizes
        say '!='
        mov eax, [whole_right_one]
        call card_put_sizes
        say ')'
        jmp .shapes
.lengths:
        mov eax, [whole_left_one]
        call card_put_size
        say '!='
        mov eax, [whole_right_one]
        call card_put_size
.shapes:
        say ')ER(1,F);'
.fits:  say 'PE('
        mov eax, r12d
        call card_block.list_of
        say ','
        mov eax, ebp
        call card_put_list
        say '.y,'
        mov eax, ebp
        call card_put_list
        say '.w&2)'
        mov eax, ebp
        call card_rank_of
        cmp eax, 1
        je .no_sizes
        mov eax, r12d
        call card_put_sizes
        say '='
        mov eax, ebp
        call card_put_sizes
        say ';'
.no_sizes:
        say '}'
        inc [card_loops]
        mov r13, rdi
        mov r14d, [card_sites]
        say '{long z=IN('
        mov eax, ebx
        call card_put_var
        say ','
        mov eax, ebx
        call card_site
        call card_number
        say ')+1;'
        call whole_store
        say 'z,0,'
        mov eax, [whole_op]
        stosb
        say '('
        call card_new_site
        push rax
        call card_number
        say ','
        mov eax, [whole_left_one]
        call whole_site
        mov r15d, eax
        call card_number
        say ','
        mov eax, [whole_left_one]
        mov edx, r15d
        lea r8, [t_whole_z]
        call whole_value
        say ','
        mov eax, [whole_right_one]
        call whole_site
        mov r15d, eax
        mov edx, eax
        mov eax, [whole_right_one]
        lea r8, [t_whole_z]
        call whole_value
        say ','
        mov eax, r15d
        call card_number
        say '),'
        pop rax
        call card_number
        say ')'
        lea rdx, [t_whole_cost]
        call whole_loop
        pop rbp r15 r14 r13 r12 rbx
        ret

; whole_left_one BO whole_right_one, both matrices -> eax = the result
whole_matrix:
        push rbx r12 r13 r14 r15 rbp
        mov eax, [whole_left_one]
        call card_rank_of
        cmp eax, 2
        jne card_refuse
        mov eax, [whole_right_one]
        call card_rank_of
        cmp eax, 2
        jne card_refuse
        call whole_result
        mov r12d, eax
        call whole_place
        mov ebx, eax
        call whole_prepare
        say 'if('
        call .left
        say '.s1!='
        call .right
        say '.s0)ER(1,F);PE('
        mov eax, r12d
        call card_block.list_of
        say ',(long)'
        call .left
        say '.s0*'
        call .right
        say '.s1,2)'
        mov eax, r12d
        call card_put_sizes
        say '=(int4)('
        call .left
        say '.s0,'
        call .right
        say '.s1,1,1);'
        mov ecx, HID_GATE
        xor edx, edx
        call card_hidden
        mov [whole_gate], eax
        call card_put_var
        say '=GM('
        mov eax, [whole_left_one]
        call card_put_list
        say ','
        mov eax, [whole_right_one]
        call card_put_list
        say ','
        call .left
        say '.s0,'
        call .left
        say '.s1,'
        call .right
        say '.s1);}'
        inc [card_loops]
        mov r13, rdi
        mov r14d, [card_sites]
        say '{int z=(int)IN('
        mov eax, ebx
        call card_put_var
        say ','
        mov eax, ebx
        call card_site
        call card_number
        say '),m='
        call .left
        say '.s1,n='
        call .right
        say '.s1,y=z/n*m+1,x=z%n+1;V('
        call card_new_site
        mov ebp, eax
        call card_number
        say ') r=0;if(IN('
        mov eax, [whole_gate]
        call card_put_var
        say ','
        mov eax, [whole_gate]
        call card_site
        call card_number
        say ')!=0)QD('
        mov eax, ebp
        call card_number
        mov eax, [whole_left_one]
        call .raw
        mov eax, [whole_right_one]
        call .raw
        say ')else for(int u=0;u<m&&!*F;u++)r=A('
        mov eax, ebp
        call card_number
        say ','
        mov eax, ebp
        call card_number
        say ',r,M('
        call card_new_site
        push rax
        call card_number
        say ','
        mov eax, [whole_left_one]
        call whole_site
        mov r15d, eax
        call card_number
        say ','
        mov eax, [whole_left_one]
        mov edx, r15d
        lea r8, [t_whole_row]
        call whole_value
        say ','
        mov eax, [whole_right_one]
        call whole_site
        mov r15d, eax
        mov edx, eax
        mov eax, [whole_right_one]
        lea r8, [t_whole_column]
        call whole_value
        say ','
        mov eax, r15d
        call card_number
        say '),'
        pop rax
        call card_number
        say ');'
        call whole_store
        say 'z+1L,0,r,'
        mov eax, ebp
        call card_number
        say ')'
        sub rsp, 40                     ; what it costs: each place of a row, three counts
        push rdi
        lea rdi, [rsp+8]
        call .left
        say '.s1*3+4'
        mov byte [rdi], 0
        pop rdi
        mov rdx, rsp
        call whole_loop
        add rsp, 40
        pop rbp r15 r14 r13 r12 rbx
        ret
.raw:   push rbx                        ; eax = one of them: whose memory it is in, and itself
        mov ebx, eax
        say ','
        call card_kind_of
        mov edx, '0'
        cmp eax, CV_OWN
        je .whose
        mov edx, '1'
        cmp [card_which], 0
        je .whose
        mov eax, ebx                    ; whoever calls knows
        call card_put_list
        say '.w&1'
        jmp .itself
.whose: mov [rdi], dl
        inc rdi
.itself:
        say ','
        mov eax, ebx
        pop rbx
        jmp card_put_list
.left:  mov eax, [whole_left_one]
        jmp card_put_sizes
.right: mov eax, [whole_right_one]
        jmp card_put_sizes

t_whole_z      db 'z', 0
t_whole_row    db 'y+u', 0
t_whole_column db 'u*n+x', 0
t_whole_cost   db '4', 0
