; ==============================================================================
; LOGIC.INC — АВТО-ПЕРЕВОД КИРИЛЛИЦЫ ИЗ UTF-8 (АВТОНОМНЫЙ ФИКС С БУФЕРОМ)
; ==============================================================================

section '.data' data readable writeable
  ; Выделяем свой собственный широкий буфер на 512 слов под Юникод текст
  _local_wide  dw 512 dup (0)

section '.code' code readable executable

function
        OnCommandID 105, .btn_click             
        jmp     .def_proc

.btn_click:
        push rbp
        mov rbp, rsp
        and rsp, -16                ; Жесткое выравнивание стека x64
        sub rsp, 64                 ; Выделяем место под вызовы WinAPI с параметрами

        ; === 1. ДЕКОДИРУЕМ ТЕКСТ СООБЩЕНИЯ ИЗ UTF-8 В ЮНИКОД ===
        mov rcx, 65001              ; CP_UTF8 (65001)
        xor edx, edx                ; dwFlags = 0
        lea r8, [.test_text]        ; lpMultiByteStr (Наша кириллица ниже)
        mov r9d, -1                 ; cbMultiByte = -1 (строка с нулем на конце)
        lea rax, [_local_wide]      ; lpWideCharStr (Наш локальный буфер)
        mov [rsp + 32], rax         
        mov dword [rsp + 40], 512   ; cchWideChar = 512
        call [MultiByteToWideChar]  ; Декодируем!

        ; === 2. ВЫЗЫВАЕМ СТАБИЛЬНЫЙ ЮНИКОД MESSAGEBOXW ===
        xor rcx, rcx                ; HWND = 0
        lea rdx, [_local_wide]      ; lpText = Раскодированный русский текст из нашего буфера
        mov r8, _msg_title          ; lpCaption = Заголовок "Событие" из ядра
        mov r9d, 0x00000040         ; uType = MB_OK + Иконка информации (Information)
        call [MessageBoxW]          
        
        mov rsp, rbp
        pop rbp

        jmp .def_proc

; Обычная кириллица руками в кавычках (Sublime Text сохраняет в UTF-8, как ты и хотел)
.test_text  db 'Кнопка работает идеально, вылетов нет!',0

function_end
