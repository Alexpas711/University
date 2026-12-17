.586
.model flat, stdcall
includelib kernel32.lib
ExitProcess PROTO :DWORD

.stack 4096
.data
massiv sdword 5, -3, 12, 7, 0, 9, -8, 4, 15, 1

.code

getmin PROC uses ebx ecx edx esi, parr:dword, len:dword
    mov esi, parr          
    mov ecx, len          
    mov eax, [esi]        
    mov ebx, 1             
next:
    cmp ebx, ecx           
    jge done
    mov edx, [esi + ebx*4] 
    cmp edx, eax
    jge skip               
    mov eax, edx          
skip:
    inc ebx
    jmp next
done:
    ret
getmin ENDP

main PROC
    push lengthof massiv  
    push offset massiv     
    call getmin            

    push 0
    call ExitProcess
main ENDP
end main