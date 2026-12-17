.586
.model flat, stdcall
includelib kernel32.lib
includelib libucrt.lib
includelib "..\Debug\SE_asm01d.lib"

ExitProcess        PROTO : DWORD
GetStdHandle       PROTO : DWORD
WriteConsoleA      PROTO : DWORD, : DWORD, : DWORD, : DWORD, : DWORD
SetConsoleOutputCP PROTO : DWORD
SetConsoleCP       PROTO : DWORD

getmin PROTO : DWORD, : DWORD
getmax PROTO : DWORD, : DWORD

.stack 4096
.const
msg    byte "getmax + getmin = ", 0
endl   byte 10, 0

.data
massiv sdword 5, -3, 12, 7, 0, 9, -8, 4, 15, 1
maxv   sdword ?
result byte 16 dup(0)

.code
printstr PROC uses eax ecx esi edi, pstr:dword
    push -11
    call GetStdHandle
    mov esi, pstr
    mov edi, -1
count:
    inc edi
    cmp byte ptr [esi + edi], 0
    jne count
    push 0
    push 0
    push edi
    push pstr
    push eax
    call WriteConsoleA
    ret
printstr ENDP

int_to_char PROC uses eax ebx ecx edx edi, pstr:dword, num:sdword
    mov edi, pstr
    mov eax, num
    cmp eax, 0
    jge positive
    mov byte ptr [edi], '-'
    inc edi
    neg eax
positive:
    mov ebx, 10
    xor ecx, ecx
divloop:
    xor edx, edx
    div ebx 
    push edx
    inc ecx
    test eax, eax
    jnz divloop
writeloop:
    pop edx; 
    add dl, '0'
    mov [edi], dl
    inc edi
    loop writeloop
    mov byte ptr [edi], 0
    ret
int_to_char ENDP

main PROC
    push 1251
    call SetConsoleOutputCP 
    push 1251
    call SetConsoleCP

    push lengthof massiv
    push offset massiv
    call getmax
    mov maxv, eax

    push lengthof massiv
    push offset massiv
    call getmin
    add eax, maxv

    push eax
    push offset result
    call int_to_char

    push offset msg
    call printstr
    push offset result
    call printstr; число
    push offset endl
    call printstr

    push 0
    call ExitProcess
main ENDP
end main