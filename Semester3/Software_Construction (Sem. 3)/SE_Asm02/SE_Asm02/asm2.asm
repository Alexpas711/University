.586                                    
.MODEL FLAT, STDCALL                    ; плоская модель памяти, соглашение stdcall
includelib kernel32.lib                 ; библиотека с ExitProcess
includelib user32.lib                   ; библиотека с MessageBoxA

ExitProcess PROTO :DWORD                ; прототип ExitProcess
MessageBoxA PROTO :DWORD, :DWORD, :DWORD, :DWORD   ; прототип MessageBoxA

.STACK 4096                             ; сегмент стека

.CONST                                  ; сегмент констант
MB_OK EQU 0                             ; тип окна: одна кнопка OK

.DATA                                 
a       dd 1                           
b       dd 2                           
result  dd ?                            
str0    db "Лабораторная asm02", 0     
str1    db "Результат сложения = ?", 0  

.CODE                                   
main PROC
START:
    mov  eax, a                         
    add  eax, b                         
    mov  result, eax                    ; сохраняем число 3 в память

    add  eax, 30h                       
    mov  str1+21, al                    

    invoke MessageBoxA, 0, offset str1, offset str0, MB_OK   

    push 0                              
    call ExitProcess                   
main ENDP

end main