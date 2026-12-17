.586
.model flat, stdcall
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

getmax PROC uses ebx ecx edx esi, parr:dword, len:dword
    mov esi, parr
    mov ecx, len
    mov eax, [esi]
    mov ebx, 1
next:
    cmp ebx, ecx
    jge done
    mov edx, [esi + ebx*4]
    cmp edx, eax
    jle skip              
    mov eax, edx
skip:
    inc ebx
    jmp next
done:
    ret
getmax ENDP

end