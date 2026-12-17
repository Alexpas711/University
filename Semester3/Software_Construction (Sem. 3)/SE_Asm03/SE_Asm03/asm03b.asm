.586
.MODEL FLAT, STDCALL
includelib kernel32.lib

ExitProcess PROTO :DWORD

.STACK 4096

.CONST

.DATA
myBytes    BYTE  10h, 20h, 30h, 40h
myWords    WORD  8Ah, 3Bh, 44h, 5Fh, 99h
myDoubles  DWORD 1, 2, 3, 4, 5, 6
myPointer  DWORD myDoubles

arr        DWORD 5, 3, 0, 8, 2, 7, 1   

.CODE
main PROC
    mov  esi, OFFSET myBytes
    mov  ah, [esi + 1]                  ; ah = 20h
    mov  al, [esi + 3]                  ; al = 40h

    mov  esi, offset arr
    mov  ecx, lengthof arr              
    xor  eax, eax                      
    mov  ebx, 1                         

CYCLE:
    add  eax, [esi]                     

    push ecx                           
    mov  ecx, [esi]                     
    inc  ecx                            
    loop SKIP                           
    mov  ebx, 0                         
SKIP:
    pop  ecx                            

    add  esi, TYPE arr
    loop CYCLE

    push 0
    call ExitProcess
main ENDP

end main