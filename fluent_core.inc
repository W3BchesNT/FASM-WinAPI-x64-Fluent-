; ==============================================================================
; FLUENT_CORE.INC — ПОЛНОСТЬЮ ПЕРЕПИСАННОЕ СТАБИЛЬНОЕ ЯДРО ДВИЖКА (ФУЛЛ)
; ==============================================================================

if ~ defined _prop_105_border_color
  _prop_105_border_color = 0x3F3F46
  _prop_106_border_color = 0x3F3F46
end if

if ~ defined _prop_105_border_thickness
  _prop_105_border_thickness = 2
end if
if ~ defined _prop_106_border_thickness
  _prop_106_border_thickness = 2
end if

if ~ defined _prop_105_fontcolor
  _prop_105_fontcolor = 0xFFFFFF
end if

if ~ defined _prop_106_fontcolor
  _prop_106_fontcolor = 0xFFFFFF
end if

if ~ defined _use_dark_toolbar
  _use_dark_toolbar = 0
end if

_edit_x = _left_106
_edit_y = _top_106
_edit_w = _right_106 - _left_106
_edit_h = _bottom_106 - _top_106

section '.data' data readable writeable

  _btn_text     dw 0x041A, 0x043D, 0x043E, 0x043F, 0x043A, 0x0430, 0         
  _label_text   dw 0x0412, 0x0432, 0x0435, 0x0432, 0x0438, 0x0442, 0x0435, 0x0020
                dw 0x0434, 0x0430, 0x043D, 0x043D, 0x044B, 0x0435, 0x003A, 0 

  _class        du 'MyWindowClass64',0
  _title        du 'FASM Dark Window',0
  _font_name    du 'Segoe UI',0
  _edit_class   du 'EDIT',0
  
  _msg_title    dw 0x0421, 0x043E, 0x0431, 0x044B, 0x0442, 0x0438, 0x0435, 0  
  _msg_text     dw 0x0412, 0x044B, 0x0020, 0x043D, 0x0430, 0x0436, 0x0430, 0x043B, 0x0438, 0x0020
                dw 0x043A, 0x043D, 0x043E, 0x043F, 0x043A, 0x0443, 0x0021, 0  

  hwnd_main     dq 0
  hEdit         dq 0
  hFont         dq 0
  hEditBrush    dq 0
  hMainBrush    dq 0

  msg           MSG
  wc            WNDCLASS
  ps            PAINTSTRUCT
  rct           RECT
  tme           MY_TRACKMOUSEEVENT
  border_rect   RECT

  btn_state     dd 0  
  is_tracking   dd 0
  
  dwm_dark_flag dd 1 
  accent_color  dd 0xFFFFFFFE
  os_ver        rb 276

  define_gui_layout

section '.code' code readable executable

proc WindowProc hwnd, wmsg, wparam, lparam
    push rbx rsi rdi r14
    mov rbx, rcx  
    mov rsi, rdx  
    mov rdi, r8   
    mov r14, r9   

    cmp edx, WM_CREATE
    je .wm_create
    cmp edx, WM_PAINT
    je .wm_paint
    cmp edx, WM_CTLCOLOREDIT
    je .wm_ctlcoloredit
    cmp edx, WM_MOUSEMOVE
    je .wm_mousemove
    cmp edx, WM_MOUSELEAVE
    je .wm_mouseleave
    cmp edx, WM_LBUTTONDOWN
    je .wm_lbuttondown
    cmp edx, WM_LBUTTONUP
    je .wm_lbuttonup
    cmp edx, WM_DESTROY
    je .wm_destroy
    
    pop r14 rdi rsi rbx
    invoke DefWindowProc, rcx, rdx, r8, r9
    ret

  .wm_create:
    mov [hwnd_main], rcx

    mov eax, _use_dark_toolbar
    cmp eax, 1
    jne .skip_dwm
    
    mov dword [os_ver], 276
    lea rax, [os_ver]
    invoke GetVersionEx, rax
    
    mov eax, dword [os_ver + 4]
    cmp eax, 10
    jl .skip_dwm

    lea rax, [dwm_dark_flag]
    invoke DwmSetWindowAttribute, [hwnd_main], 20, rax, 4
    lea rax, [dwm_dark_flag]
    invoke DwmSetWindowAttribute, [hwnd_main], 19, rax, 4
    lea rax, [accent_color]
    invoke DwmSetWindowAttribute, [hwnd_main], 35, rax, 4
  .skip_dwm:

    invoke CreateFont, 16, 0, 0, 0, FW_NORMAL, 0, 0, 0, \
           204, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, \
           5, DEFAULT_PITCH or FF_DONTCARE, _font_name
    mov [hFont], rax

    invoke CreateSolidBrush, 0x2D2D2D
    mov [hEditBrush], rax

    invoke CreateWindowEx, 0, _edit_class, 0, \
           WS_CHILD or WS_VISIBLE or ES_AUTOHSCROLL, \
           _edit_x, _edit_y, _edit_w, _edit_h, \
           [hwnd_main], 101, [wc.hInstance], 0
    mov [hEdit], rax

    invoke SendMessage, [hEdit], WM_SETFONT, [hFont], 1
    xor eax, eax
    jmp .finish

  .wm_ctlcoloredit:
    invoke SetTextColor, rdi, _prop_106_fontcolor     
    invoke SetBkColor, rdi, 0x2D2D2D       
    mov rax, [hEditBrush]                  
    jmp .finish

  .wm_paint:
    lea rdx, [ps]
    invoke BeginPaint, rbx, rdx
    mov r12, rax  

    invoke SelectObject, r12, [hFont]
    invoke SetBkMode, r12, 1

    ; === 1. Label ===
    invoke SetTextColor, r12, _prop_301_fontcolor 
    mov [rct.left], _left_301
    mov [rct.top], _top_301
    mov [rct.right], _right_301
    mov [rct.bottom], _bottom_301
    mov r8, _text_ptr_301
    lea r9, [rct]
    invoke DrawText, r12, r8, -1, r9, 37 

    ; === 2. Button ===
    mov eax, [btn_state]
    cmp eax, 1
    je .color_hover
    cmp eax, 2
    je .color_pressed
    
    invoke CreateSolidBrush, _prop_105_background  
    jmp .draw_btn
  .color_hover:
    invoke CreateSolidBrush, _hover_105_background  
    jmp .draw_btn
  .color_pressed:
    invoke CreateSolidBrush, 0x1D1D1D  

  .draw_btn:
    mov r13, rax  
    mov [rct.left], _left_105
    mov [rct.top], _top_105
    mov [rct.right], _left_105 + 140
    mov [rct.bottom], _top_105 + 50
    lea rdx, [rct]
    invoke FillRect, r12, rdx, r13
    invoke DeleteObject, r13
    
    mov eax, _prop_105_border_thickness
    cmp eax, 0
    je .skip_btn_border 

    invoke CreateSolidBrush, _prop_105_border_color  
    mov r15, rax
    mov [border_rect.left], _left_105
    mov [border_rect.top], _top_105
    mov [border_rect.right], _left_105 + 140
    mov [border_rect.bottom], _top_105 + 50
    lea rdx, [border_rect]
    invoke FrameRect, r12, rdx, r15
    
    mov eax, _prop_105_border_thickness
    cmp eax, 2
    jl .clean_btn_brush 
    
    lea rcx, [border_rect]
    invoke InflateRect, rcx, -1, -1
    lea rdx, [border_rect]
    invoke FrameRect, r12, rdx, r15

  .clean_btn_brush:
    invoke DeleteObject, r15
  .skip_btn_border:
    
    mov eax, [btn_state]
    cmp eax, 1
    je .text_hover
    invoke SetTextColor, r12, _prop_105_fontcolor 
    jmp .draw_btn_text
  .text_hover:
    invoke SetTextColor, r12, _hover_105_fontcolor 

  .draw_btn_text:
    mov [rct.left], _left_105
    mov [rct.top], _top_105
    mov [rct.right], _left_105 + 140
    mov [rct.bottom], _top_105 + 50
    mov r8, _text_ptr_105
    lea r9, [rct]
    invoke DrawText, r12, r8, -1, r9, 37

    ; === 3. Editline Border ===
    mov eax, _prop_106_border_thickness
    cmp eax, 0
    je .skip_edit_border 

    invoke CreateSolidBrush, _prop_106_border_color  
    mov r15, rax
    
    mov [border_rect.left], _left_106 - 2
    mov [border_rect.top], _top_106 - 1
    mov [border_rect.right], _right_106 + 2
    mov [border_rect.bottom], _bottom_106 + 2
    lea rdx, [border_rect]
    invoke FrameRect, r12, rdx, r15
    
    mov eax, _prop_106_border_thickness
    cmp eax, 2
    jl .clean_edit_brush
    
    lea rcx, [border_rect]
    invoke InflateRect, rcx, -1, -1
    lea rdx, [border_rect]
    invoke FrameRect, r12, rdx, r15

  .clean_edit_brush:
    invoke DeleteObject, r15
  .skip_edit_border:

    lea rdx, [ps]
    invoke EndPaint, rbx, rdx
    xor eax, eax
    jmp .finish

  .wm_mousemove:
    mov rdx, r14
    movzx eax, dx        
    shr rdx, 16
    movzx edx, dx        
    
    cmp eax, _left_105
    jl .mouse_outside
    cmp eax, _left_105 + 140
    jg .mouse_outside
    cmp edx, _top_105
    jl .mouse_outside
    cmp edx, _top_105 + 50
    jg .outside_track
    
    cmp [is_tracking], 0
    jne .skip_track
    mov [tme.cbSize], 24
    mov [tme.dwFlags], 2  
    mov [tme.hwndTrack], rbx
    mov [tme.dwHoverTime], 0
    lea rdx, [tme]
    invoke TrackMouseEvent, rdx
    mov [is_tracking], 1
  .skip_track:

    cmp [btn_state], 2
    je .no_redraw
    cmp [btn_state], 1
    je .no_redraw
    mov [btn_state], 1 
    invoke InvalidateRect, rbx, 0, 1
    jmp .no_redraw

  .mouse_outside:
  .outside_track:
    cmp [btn_state], 0
    je .no_redraw
    mov [btn_state], 0
    invoke InvalidateRect, rbx, 0, 1
  .no_redraw:
    xor eax, eax
    jmp .finish

  .wm_mouseleave:
    mov [is_tracking], 0
    mov [btn_state], 0
    invoke InvalidateRect, rbx, 0, 1
    xor eax, eax
    jmp .finish

  .wm_lbuttondown:
    cmp [btn_state], 1
    jne .down_skip
    mov [btn_state], 2 
    invoke InvalidateRect, rbx, 0, 1
  .down_skip:
    xor eax, eax
    ret

  .wm_lbuttonup:
    cmp [btn_state], 2
    jne .up_skip
    mov [btn_state], 1 
    invoke InvalidateRect, rbx, 0, 1
    
    ; === ДИНАМИЧЕСКИЙ РАСЧЕТ КООРДИНАТ КЛИКА В ЯДРЕ ===
    mov rdx, r14
    movzx eax, dx        ; eax = X мыши
    shr rdx, 16
    movzx edx, dx        ; edx = Y мыши
    
    cmp eax, _left_105
    jl .up_skip
    cmp eax, _left_105 + 140
    jg .up_skip
    cmp edx, _top_105
    jl .up_skip
    cmp edx, _top_105 + 50
    jg .up_skip
    
    ; Передаем честный ID в ecx и вызываем твой логический роутер
    mov ecx, 105
    call FluentLogic_Dispatch
    
  .up_skip:
    xor eax, eax
    jmp .finish

  .wm_destroy:
    invoke PostQuitMessage, 0
    xor eax, eax

  .finish:
    pop r14 rdi rsi rbx
    ret
endp

; Подключаем файл logic.inc строго один раз внизу секции кода ядра
include 'logic.inc'
