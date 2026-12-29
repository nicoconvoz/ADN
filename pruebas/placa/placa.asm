format PE64 console
entry start
include 'WIN64AX.INC'
section '.data' data readable writeable
names db 'clGetPlatformIDs',0,'clGetDeviceIDs',0,'clGetDeviceInfo',0,'clCreateContext',0,'clCreateCommandQueue',0,\
 'clCreateProgramWithSource',0,'clBuildProgram',0,'clGetProgramBuildInfo',0,'clCreateKernel',0,'clCreateBuffer',0,\
 'clSetKernelArg',0,'clEnqueueNDRangeKernel',0,'clEnqueueReadBuffer',0,'clFinish',0,0
align 8
Platform dq ?
Device dq ?
Info dq ?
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
Finish dq ?
plat dq ?
dev dq ?
ctx dq ?
que dq ?
prg dq ?
krn dq ?
bin dq ?
bout dq ?
merr dd ?,?
srcp dq src
cuantos dq 256
glocal dq 64
t0 dq ?
t1 dq ?
freq dq ?
val dq ?,?
round dd 0
src file 'neuronas.cl'
    db 0
opt0 db '-DPASOS=775',0
opt1 db '-DPASOS=775 -DV',0
oyen rd 1055
res rq 16384
texto rb 8192
section '.text' code readable executable
start:
 sub rsp,8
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
 test eax,eax
 jnz fail
 invoke Info,[dev],102Bh,256,texto,0
 cinvoke printf,<'placa: %s',10>,texto
 invoke Info,[dev],1002h,8,val,0
 invoke Info,[dev],100Ch,8,val+8,0
 cinvoke printf,<'unidades %d a %d MHz',10>,dword [val],dword [val+8]
 invoke Context,0,1,dev,0,0,merr
 mov [ctx],rax
 invoke Queue,[ctx],[dev],0,merr
 mov [que],rax
 ; who hears whom, from zero
 xor ecx,ecx
.f: imul eax,ecx,7919
 add eax,13
 xor edx,edx
 mov r8d,211
 div r8d
 mov [oyen+rcx*4],edx
 inc ecx
 cmp ecx,1055
 jb .f
 invoke Buffer,[ctx],36,4220,oyen,merr
 mov [bin],rax
 invoke Buffer,[ctx],2,131072,0,merr
 mov [bout],rax
.again:
 invoke Source,[ctx],1,srcp,0,merr
 mov [prg],rax
 lea r15,[opt0]
 cmp [round],0
 je .o
 lea r15,[opt1]
.o: invoke QueryPerformanceCounter,t0
 invoke Build,[prg],1,dev,r15,0,0
 mov r14d,eax
 invoke QueryPerformanceCounter,t1
 invoke QueryPerformanceFrequency,freq
 call ms
 cinvoke printf,<'%s | armar: codigo %d, %d ms',10>,r15,r14,rax
 test r14d,r14d
 jz .built
 invoke BuildInfo,[prg],[dev],1183h,8000,texto,0
 cinvoke printf,'%s',texto
 jmp fail
.built: invoke Kernel,[prg],'job',merr
 mov [krn],rax
 invoke Arg,[krn],0,8,bin
 invoke Arg,[krn],1,8,bout
 mov [cuantos],256
.run: invoke QueryPerformanceCounter,t0
 invoke Range,[que],[krn],1,0,cuantos,glocal,0,0,0
 mov r14d,eax
 mov rax,[cuantos]
 shl rax,3
 mov [val],rax
 invoke ReadB,[que],[bout],1,0,[val],res,0,0,0
 invoke QueryPerformanceCounter,t1
 xor eax,eax
 xor ecx,ecx
 mov r8d,1000000007
.h: imul rax,31
 add rax,[res+rcx*8]
 cqo
 idiv r8
 mov rax,rdx
 inc ecx
 cmp ecx,256
 jb .h
 mov r12,rax
 call ms
 mov r13,rax
 cinvoke printf,<'  %d gusanos: %d ms (codigo %d) huella de 256: %d primero %d',10>,dword [cuantos],r13,r14,r12,dword [res]
 ; twice as many while the next one stays far from the two seconds that Windows allows
 shl [cuantos],1
 cmp r13,350
 ja .done
 cmp [cuantos],16384
 jbe .run
.done: inc [round]
 cmp [round],2
 jb .again
 invoke ExitProcess,0
fail: cinvoke printf,<'fallo %d',10>,dword [merr]
 invoke ExitProcess,1
ms: mov rax,[t1]
 sub rax,[t0]
 imul rax,1000
 xor edx,edx
 div [freq]
 ret
section '.idata' import data readable writeable
library kernel32,'KERNEL32.DLL',msvcrt,'MSVCRT.DLL'
include 'API/KERNEL32.INC'
import msvcrt,printf,'printf'
