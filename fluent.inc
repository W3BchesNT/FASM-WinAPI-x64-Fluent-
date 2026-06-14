; ==============================================================================
; FLUENT.INC — СИНТАКСИЧЕСКИЙ ПАРСЕР ОПИСАНИЯ СТИЛЕЙ + МАКРОСЫ ONCOMMANDID
; ==============================================================================

macro CreateAppWindow label, title_str, w, h, bg {
    _win_w = w
    _win_h = h
    _win_bg = bg
}
macro EndWindow {}
macro fluent_editline id {}

macro DynamicWindowsToolbar hwnd, state {
    if state eq 1
        _use_dark_toolbar = 1
    end if
}

macro fluent_label text_var, id { _text_ptr_#id = text_var }
macro fluent_button text_var, id { _text_ptr_#id = text_var }

macro function {
  FluentLogic_Dispatch:
    push rbp
    mov rbp, rsp
    push rbx rsi rdi r12 r13 r14 r15
    
    and rsp, -16              
    sub rsp, 40               

    mov eax, ecx              
}

macro OnCommandID id_num, target_label {
    cmp eax, id_num
    je target_label
}

macro function_end {
  .def_proc:
    lea rsp, [rbp - 56]       
    pop r15 r14 r13 r12 rdi rsi rbx
    pop rbp
    ret                       
}

macro with_style id {
    macro set prop, val \{
        if \`prop eq 'x'
            _left_#id = val
        else if \`prop eq 'y'
            _top_#id = val
        else if \`prop eq 'width'
            _right_#id = _left_#id + val
        else if \`prop eq 'height'
            _bottom_#id = _top_#id + val
        else if \`prop eq 'background'
            _prop_#id#_background = val
        else if \`prop eq 'fontcolor'
            _prop_#id#_fontcolor = val
        else if \`prop eq 'border_thickness'
            _prop_#id#_border_thickness = val
        else if \`prop eq 'border_color'
            _prop_#id#_border_color = val
        end if
    \}
    macro end_style \{
        purge set
        purge end_style
    \}
}

macro hover_style id {
    macro set prop, val \{
        if \`prop eq 'background'
            _hover_#id#_background = val
        else if \`prop eq 'fontcolor'
            _hover_#id#_fontcolor = val
        end if
    \}
    macro end_style \{
        purge set
        purge end_style
    \}
}
