format PE64 console
entry start
include 'WIN64AX.INC'
section '.data' data readable writeable
names db 'clGetPlatformIDs',0,'clGetDeviceIDs',0,'clCreateContext',0,'clCreateCommandQueue',0,\
 'clCreateProgramWithSource',0,'clBuildProgram',0,'clGetProgramBuildInfo',0,'clCreateKernel',0,'clCreateBuffer',0,\
 'clSetKernelArg',0,'clEnqueueNDRangeKernel',0,'clEnqueueReadBuffer',0,0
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
plat dq ?
dev dq ?
ctx dq ?
que dq ?
prg dq ?
krn dq ?
bufs rq 9
merr dd ?,?
srcp dq src
cuantos dq ?
glocal dq 64
desde dq 0
t0 dq ?
t1 dq ?
freq dq ?
largo dd ?,?
fname db 'b0.bin',0
src rb 200000
data1 rb 4000000
res rq 4*65536
texto rb 60000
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
 invoke QueryPerformanceFrequency,freq
 invoke QueryPerformanceCounter,t0
 invoke Build,[prg],1,dev,0,0,0
 mov r14d,eax
 invoke QueryPerformanceCounter,t1
 call ms
 cinvoke printf,<'armar: codigo %d, %d ms',10>,r14,rax
 test r14d,r14d
 jz .built
 invoke BuildInfo,[prg],[dev],1183h,50000,texto,0
 cinvoke printf,'%s',texto
 jmp fail
.built: invoke Kernel,[prg],'job',merr
 mov [krn],rax
 xor r15d,r15d
.b: mov eax,r15d
 add al,'0'
 mov [fname+1],al
 lea r12,[fname]
 lea r13,[data1]
 mov r14d,4000000
 call load_file
 mov eax,[largo]
 mov ecx,eax
 shr ecx,4
 mov [cuantos],rcx
 mov r14,rax
 invoke Buffer,[ctx],36,r14,data1,merr
 mov [bufs+r15*8],rax
 lea r12,[bufs+r15*8]
 invoke Arg,[krn],r15,8,r12
 inc r15d
 cmp r15d,8
 jb .b
 invoke Buffer,[ctx],2,2097152,0,merr
 mov [bufs+64],rax
 invoke Arg,[krn],8,8,bufs+64
 mov r12d,1
.run: invoke QueryPerformanceCounter,t0
 invoke Range,[que],[krn],1,0,cuantos,glocal,0,0,0
 mov r14d,eax
 mov r13,[cuantos]
 shl r13,5
 invoke ReadB,[que],[bufs+64],1,0,r13,res,0,0,0
 mov r15d,eax
 invoke QueryPerformanceCounter,t1
 call ms
 cinvoke printf,<'%d nados: %d ms, codigos %d %d',10>,dword [cuantos],rax,r14,r15
 dec r12d
 jnz .run
 invoke CreateFile,'res.bin',40000000h,0,0,2,80h,0
 mov r12,rax
 invoke WriteFile,r12,res,r13,largo,0
 invoke CloseHandle,r12
 invoke ExitProcess,0
fail: cinvoke printf,<'fallo %d',10>,dword [merr]
 invoke ExitProcess,1
load_file: push rbp
 invoke CreateFile,r12,80000000h,1,0,3,80h,0
 mov rbp,rax
 invoke ReadFile,rbp,r13,r14,largo,0
 invoke CloseHandle,rbp
 pop rbp
 ret
ms: mov rax,[t1]
 sub rax,[t0]
 imul rax,1000
 xor edx,edx
 div [freq]
 ret
nado db 'nado.cl',0
section '.idata' import data readable writeable
library kernel32,'KERNEL32.DLL',msvcrt,'MSVCRT.DLL'
include 'API/KERNEL32.INC'
import msvcrt,printf,'printf'
