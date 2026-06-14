format PE64 GUI 5.0
entry start

include 'win64w.inc'

struct MY_TRACKMOUSEEVENT
  cbSize      dd ?
  dwFlags     dd ?
  hwndTrack   dq ?
  dwHoverTime dd ?
ends

include 'imports.inc'
include 'fluent.inc'
include 'gui.inc'
include 'fluent_core.inc'

section '.data' data readable writeable
  _dwm_true dd 1

section '.code' code readable executable
  start:
    sub rsp, 8*5

    invoke CreateSolidBrush, 0x1E1E1E
    mov [hMainBrush], rax

    mov [wc.style], CS_HREDRAW or CS_VREDRAW
    mov [wc.lpfnWndProc], WindowProc
    mov [wc.hInstance], 0
    
    invoke GetModuleHandle, 0
    mov [wc.hInstance], rax
    invoke LoadIcon, 0, IDI_APPLICATION
    mov [wc.hIcon], rax
    invoke LoadCursor, 0, IDC_ARROW
    mov [wc.hCursor], rax
    
    mov rax, [hMainBrush]
    mov [wc.hbrBackground], rax
    mov [wc.lpszClassName], _class
    
    lea rcx, [wc]
    invoke RegisterClass, rcx
    test eax, eax
    jz exit

    invoke CreateWindowEx, 0, _class, _title, \
           WS_OVERLAPPEDWINDOW, \
           CW_USEDEFAULT, CW_USEDEFAULT, 420, 300, \
           0, 0, [wc.hInstance], 0
    mov [hwnd_main], rax
    test rax, rax
    jz exit

    mov eax, _use_dark_toolbar
    cmp eax, 1
    jne .skip_dwm
    
    lea r8, [_dwm_true]
    invoke DwmSetWindowAttribute, [hwnd_main], 20, r8, 4
    
    lea r8, [_dwm_true]
    invoke DwmSetWindowAttribute, [hwnd_main], 19, r8, 4

    lea r8, [_dwm_true]
    invoke DwmSetWindowAttribute, [hwnd_main], 34, r8, 4
  .skip_dwm:

    invoke ShowWindow, [hwnd_main], 1
    invoke UpdateWindow, [hwnd_main]

  msg_loop:
    lea rcx, [msg]
    invoke GetMessage, rcx, 0, 0, 0
    test eax, eax
    jz exit
    
    lea rcx, [msg]
    invoke TranslateMessage, rcx
    lea rcx, [msg]
    invoke DispatchMessage, rcx
    jmp msg_loop

  exit:
    cmp [hFont], 0
    je .no_font
    invoke DeleteObject, [hFont]
  .no_font:
    cmp [hEditBrush], 0
    je .no_brush
    invoke DeleteObject, [hEditBrush]
  .no_brush:
    cmp [hMainBrush], 0
    je .no_main_brush
    invoke DeleteObject, [hMainBrush]
  .no_main_brush:
    mov rcx, [msg.wParam]
    invoke ExitProcess, rcx
