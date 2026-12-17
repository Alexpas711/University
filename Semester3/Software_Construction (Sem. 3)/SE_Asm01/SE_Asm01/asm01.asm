.586P                                                       ; система команд
.MODEL FLAT, STDCALL										; модель памяти, соглашение о вызовах							
includelib kerne132.lib										; компоновать с kerne132

ExitProcess PROTO : DWORD									; прототип функции для завершения процесса Windows
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD		; прототип API-функции MessageBoxA

.STACK 4096													; выделение стека

.CONST														; сегмент констант

.DATA														; сегмент данных
MB_OK	EQU 0												; EQU определяет константу
STR1	DB "My first program", 0							; строка, первый элемент данные + нулевой бит
STR2	DB "Hello everyone!", 0								; строка, первый элемент данные + нулевой бит
HW		DD ?												; двойное слово длиной 4 байта, неинициалицировано

.CODE														; сегмент кода

main PROC													; точка входа main
START :														; метка
	INVOKE MessageBoxA, HW, OFFSET STR2, OFFSET STR1, MB_OK

	push - 1												; код возврата процесса Windows(параметр ExitProcess)
	call ExitProcess										; так завершается любой процесс Windows
main ENDP													; конец процедуры 

end main													;конец модуля main
