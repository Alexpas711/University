.686
.model flat, stdcall
.stack 4096

includelib kernel32.lib
ExitProcess PROTO, dwExitCode:DWORD

.data
int1_type  BYTE   01h
int1_val   SDWORD 1
int2_type  BYTE   01h
int2_val   SDWORD -20025
int3_type  BYTE   01h
int3_val   SDWORD 2147483647
int4_type  BYTE   01h
int4_val   SDWORD -2147483648
uint1_type BYTE   02h
uint1_val  DWORD  0
uint2_type BYTE   02h
uint2_val  DWORD  22320235
uint3_type BYTE   02h
uint3_val  DWORD  4294967295

.code
main PROC
    mov eax, int1_val
    mov eax, int2_val
    mov eax, int3_val
    mov eax, int4_val
    mov ebx, uint1_val
    mov ebx, uint2_val
    mov ebx, uint3_val
    invoke ExitProcess, 0
main ENDP
END main
