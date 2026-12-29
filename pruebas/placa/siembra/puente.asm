; The bridge between a program in ADN and the card: the program says the works through its output and sleeps until nados.txt changes
format PE64 console
entry start
include 'WIN64AX.INC'
TOPE_CRIAS = 4096
CASILLAS = 118
TOPE_NADOS = 5120
section '.data' data readable writeable
names db 'clGetPlatformIDs',0,'clGetDeviceIDs',0,'clCreateContext',0,'clCreateCommandQueue',0,\
 'clCreateProgramWithSource',0,'clBuildProgram',0,'clGetProgramBuildInfo',0,'clCreateKernel',0,'clCreateBuffer',0,\
 'clSetKernelArg',0,'clEnqueueNDRangeKernel',0,'clEnqueueReadBuffer',0,'clEnqueueWriteBuffer',0,0
align 8
Platform dq ?
Device dq ?
Context dq ?
Queue dq ?
Source dq ?
Build dq ?
BuildInfo dq ?
Kernel dq ?
Buffer dq ?
Arg dq ?
Range dq ?
ReadB dq ?
WriteB dq ?
plat dq ?
dev dq ?
ctx dq ?
que dq ?
prg dq ?
nada dq ?
prep dq ?
bufs rq 6
bclaves dq ?
bmarca dq ?
bhijos dq ?
brasgos dq ?
bjobs dq ?
bout dq ?
bem dq ?
bev dq ?
bfalta dq ?
otro dq ?
tramos dq ?
peor dq ?
antes dq ?
desde dq ?
cual dq ?
falta dd ?,?
merr dd ?,?
srcp dq src
largo dd ?,?
kk dd ?,?
ncrias dq ?
nnados dq ?
cuantos dq ?
glocal dq 64
hr dq ?
hw dq ?
salida dq ?
tarea dq ?
sa dd 24,0
   dq 0
   dd 1,0
si_ rb 104
pi_ rb 24
lim rb 144
lleno dq 0
fname db 'b0.bin',0
nado db 'nado.cl',0
section '.bss' data readable writeable
src rb 200000
data1 rb 1000000
texto rb 60000
nums rd 4000000
lazos rd TOPE_CRIAS
jobs rd TOPE_NADOS*4
res rd TOPE_NADOS*6
escrito rb 4000000
linea rb 33554432
section '.text' code readable executable
start:
 sub rsp,8
 invoke GetStdHandle,-11
 mov [salida],rax
 invoke LoadLibrary,'OpenCL.dll'
 test rax,rax
 jz fail
 mov rbx,rax
 lea rsi,[names]
 lea rdi,[Platform]
.l: cmp byte [rsi],0
 je .ok
 invoke GetProcAddress,rbx,rsi
 mov [rdi],rax
 add rdi,8
.s: inc rsi
 cmp byte [rsi-1],0
 jne .s
 jmp .l
.ok: invoke Platform,1,plat,0
 invoke Device,[plat],4,1,dev,0
 invoke Context,0,1,dev,0,0,merr
 mov [ctx],rax
 invoke Queue,[ctx],[dev],0,merr
 mov [que],rax
 lea r12,[nado]
 lea r13,[src]
 mov r14d,199999
 call load_file
 invoke Source,[ctx],1,srcp,0,merr
 mov [prg],rax
 invoke Build,[prg],1,dev,0,0,0
 test eax,eax
 jz .built
 invoke BuildInfo,[prg],[dev],1183h,50000,texto,0
 cinvoke printf,'%s',texto
 jmp fail
.built: invoke Kernel,[prg],'arranca',merr
 mov [nada],rax
 invoke Kernel,[prg],'sigue',merr
 mov [otro],rax
 invoke Kernel,[prg],'prepara',merr
 mov [prep],rax
 xor r15d,r15d
.b: mov eax,r15d
 add al,'0'
 mov [fname+1],al
 lea r12,[fname]
 lea r13,[data1]
 mov r14d,1000000
 call load_file
 mov r14d,[largo]
 invoke Buffer,[ctx],36,r14,data1,merr
 mov [bufs+r15*8],rax
 lea r12,[bufs+r15*8]
 invoke Arg,[nada],r15,8,r12
 invoke Arg,[otro],r15,8,r12
 inc r15d
 cmp r15d,6
 jb .b
macro nuevo donde,bytes { invoke Buffer,[ctx],1,bytes,0,merr
 mov [donde],rax
 cmp [merr],0
 jne fail }
 nuevo bclaves,60000
 nuevo bmarca,60000
 nuevo bhijos,TOPE_CRIAS*4096
 nuevo brasgos,TOPE_CRIAS*1899*4
 nuevo bjobs,TOPE_NADOS*16
 nuevo bout,TOPE_NADOS*24
 nuevo bem,TOPE_NADOS*16260
 nuevo bev,TOPE_NADOS*CASILLAS*8
 nuevo bfalta,8
 invoke Arg,[nada],9,8,bem
 invoke Arg,[otro],9,8,bem
 invoke Arg,[nada],10,8,bev
 invoke Arg,[otro],10,8,bev
 invoke Arg,[nada],11,8,bfalta
 invoke Arg,[otro],11,8,bfalta
 invoke Arg,[nada],6,8,brasgos
 invoke Arg,[otro],6,8,brasgos
 invoke Arg,[nada],7,8,bjobs
 invoke Arg,[otro],7,8,bjobs
 invoke Arg,[nada],8,8,bout
 invoke Arg,[otro],8,8,bout
 invoke Arg,[prep],0,8,bclaves
 invoke Arg,[prep],1,8,bmarca
 invoke Arg,[prep],2,8,bhijos
 invoke Arg,[prep],4,8,brasgos
 ; the program of ADN dies with the bridge
 invoke CreateFile,'nados.txt',40000000h,3,0,2,80h,0
 invoke CloseHandle,rax
 invoke CreatePipe,hr,hw,sa,1048576
 invoke SetHandleInformation,[hr],1,0
 mov dword [si_],104
 mov dword [si_+60],100h
 mov rax,[hw]
 mov qword [si_+88],rax
 invoke GetStdHandle,-12
 mov qword [si_+96],rax
 invoke CreateJobObject,0,0
 mov [tarea],rax
 mov dword [lim+16],2000h
 invoke SetInformationJobObject,[tarea],9,lim,144
 invoke CreateProcess,'siembra.exe',0,0,0,1,4,0,0,si_,pi_
 test eax,eax
 jz fail
 invoke AssignProcessToJobObject,[tarea],qword [pi_]
 invoke ResumeThread,qword [pi_+8]
 invoke CloseHandle,[hw]
 cinvoke printf,<'la placa esta lista',10>
 cinvoke fflush,0
.more: ; what was read and not used is at the start of linea, [lleno] bytes
 mov rax,33554432
 sub rax,[lleno]
 jz fail
 cmp rax,1048576
 jbe .size
 mov eax,1048576
.size: mov r14,rax
 mov r13,[lleno]
 lea r12,[linea]
 add r12,r13
 invoke ReadFile,[hr],r12,r14,largo,0
 test eax,eax
 jz ended
 mov ecx,[largo]
 test ecx,ecx
 jz ended
 mov rdx,r12                    ; only what is new is searched
 lea r15,[linea]                ; start of the line
 add r12,rcx                    ; end
.find: cmp rdx,r12
 jae .keep
 inc rdx
 cmp byte [rdx-1],10
 jne .find
 mov rbx,rdx
 call one_line
 mov r15,rbx
 mov rdx,rbx
 jmp .find
.keep: mov rcx,r12
 sub rcx,r15
 mov [lleno],rcx
 mov rsi,r15
 lea rdi,[linea]
 cld
 rep movsb
 jmp .more
ended: cinvoke printf,<'el programa termino',10>
 invoke ExitProcess,0
fail: cinvoke printf,<'el puente fallo %d',10>,dword [merr]
 invoke ExitProcess,1

; r15 = line, rbx = after its end. Keeps rbx, r12
one_line:
 push rbp r12 r12
 cmp byte [r15],'@'
 je .order
 mov r13,rbx
 sub r13,r15
 invoke WriteFile,[salida],r15,r13,largo,0
 jmp .hecho
.order: movzx ebp,byte [r15+1]
 ; the numbers of the line -> nums, r13 = how many
 lea rsi,[r15+2]
 lea rdi,[nums]
 xor r13d,r13d
.skip: cmp rsi,rbx
 jae .read
 lodsb
 cmp al,'-'
 je .minus
 xor r8d,r8d
 sub al,'0'
 cmp al,9
 ja .skip
 jmp .first
.minus: mov r8d,1
 lodsb
 sub al,'0'
.first: movzx ecx,al
.digit: movzx eax,byte [rsi]
 sub al,'0'
 cmp al,9
 ja .number
 imul ecx,10
 add ecx,eax
 inc rsi
 jmp .digit
.number: test r8d,r8d
 jz .put
 neg ecx
.put: mov eax,ecx
 stosd
 inc r13
 cmp r13,4000000
 jb .skip
 jmp fail
.read: mov r14,r13
 shl r14,2
 cmp bpl,'c'
 je .claves
 cmp bpl,'m'
 je .marca
 cmp bpl,'h'
 je .hijos
 cmp bpl,'l'
 je .lazos
 cmp bpl,'j'
 je .jobs
 cmp bpl,'x'
 je .swim
 cmp bpl,'z'
 jne .hecho
 invoke ExitProcess,2
.claves: mov rax,r13
 xor edx,edx
 mov ecx,3
 div rcx
 mov [kk],eax
 invoke WriteB,[que],[bclaves],1,0,r14,nums,0,0,0
 invoke Arg,[prep],3,4,kk
 jmp .hecho
.marca: invoke WriteB,[que],[bmarca],1,0,r14,nums,0,0,0
 jmp .hecho
.hijos: mov rax,r13
 xor edx,edx
 mov ecx,[kk]
 div rcx
 mov [ncrias],rax
 cmp rax,TOPE_CRIAS
 ja fail
 invoke WriteB,[que],[bhijos],1,0,r14,nums,0,0,0
 test eax,eax
 jnz .wrong
 invoke Range,[que],[prep],1,0,ncrias,0,0,0,0
 test eax,eax
 jnz .wrong
 jmp .hecho
.lazos: lea rsi,[nums]
 lea rdi,[lazos]
 mov rcx,r13
 rep movsd
 jmp .hecho
.jobs: shr r13,1
 mov [nnados],r13
 cmp r13,TOPE_NADOS
 ja fail
 lea rsi,[nums]
 lea rdi,[jobs]
 mov rcx,r13
.job: mov eax,[rsi]
 dec eax
 mov [rdi],eax
 mov eax,[lazos+rax*4]
 mov [rdi+4],eax
 mov eax,[rsi+4]
 mov [rdi+8],eax
 imul rax,97
 xor edx,edx
 mov r8d,150
 div r8
 add edx,250
 mov [rdi+12],edx
 add rsi,8
 add rdi,16
 dec rcx
 jnz .job
 ; the last group is filled with the last work
.fill: test r13,63
 jz .filled
 movups xmm0,[rdi-16]
 movups [rdi],xmm0
 add rdi,16
 inc r13
 jmp .fill
.filled: mov [cuantos],r13
 shl r13,4
 invoke WriteB,[que],[bjobs],1,0,r13,jobs,0,0,0
 test eax,eax
 jnz .wrong
 jmp .hecho
.wrong: mov [merr],eax
 jmp fail
; the card is never kept for long: stretch by stretch until nobody is left swimming
.swim: mov [tramos],0
 mov [peor],0
 invoke GetTickCount
 mov [desde],rax
 mov rax,[nada]
 mov [cual],rax
.tramo: invoke GetTickCount
 mov [antes],rax
 mov [falta],0
 invoke WriteB,[que],[bfalta],1,0,4,falta,0,0,0
 test eax,eax
 jnz .wrong
 invoke Range,[que],[cual],1,0,cuantos,glocal,0,0,0
 test eax,eax
 jnz .wrong
 invoke ReadB,[que],[bfalta],1,0,4,falta,0,0,0
 test eax,eax
 jnz .wrong
 mov rax,[otro]
 mov [cual],rax
 inc [tramos]
 invoke GetTickCount
 sub eax,dword [antes]
 cmp rax,[peor]
 jbe .menor
 mov [peor],rax
.menor:
 cmp [falta],0
 jne .tramo
 invoke GetTickCount
 sub eax,dword [desde]
 cinvoke printf,<'tanda: nados %d tramos %d, el mas largo %d ms, todo %d ms',10>,[nnados],[tramos],[peor],rax
 cinvoke fflush,0
 imul r13,[nnados],24
 invoke ReadB,[que],[bout],1,0,r13,res,0,0,0
 test eax,eax
 jnz .wrong
 lea rsi,[res]
 lea rdi,[escrito]
 imul r13,[nnados],6
.one: lodsd
 test eax,eax
 jns .abs
 mov byte [rdi],'-'
 inc rdi
 neg eax
.abs: lea r9,[texto+32]
 mov r8d,10
.dig: xor edx,edx
 div r8d
 add dl,'0'
 dec r9
 mov [r9],dl
 test eax,eax
 jnz .dig
 lea rcx,[texto+32]
 sub rcx,r9
.cop: mov al,[r9]
 mov [rdi],al
 inc r9
 inc rdi
 dec rcx
 jnz .cop
 mov byte [rdi],' '
 inc rdi
 dec r13
 jnz .one
 mov byte [rdi-1],10
 lea r13,[escrito]
 sub rdi,r13
 mov r13,rdi
 invoke CreateFile,'nados.txt',40000000h,3,0,2,80h,0
 mov r12,rax
 invoke WriteFile,r12,escrito,r13,largo,0
 invoke CloseHandle,r12
.hecho: pop r12 r12 rbp
 ret
load_file: push rbp
 invoke CreateFile,r12,80000000h,1,0,3,80h,0
 mov rbp,rax
 invoke ReadFile,rbp,r13,r14,largo,0
 invoke CloseHandle,rbp
 pop rbp
 ret
section '.idata' import data readable writeable
library kernel32,'KERNEL32.DLL',msvcrt,'MSVCRT.DLL'
include 'API/KERNEL32.INC'
import msvcrt,printf,'printf',fflush,'fflush'
