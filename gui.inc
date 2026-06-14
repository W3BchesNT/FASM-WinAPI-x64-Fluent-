; ==============================================================================
; GUI.INC — КОНФИГУРАЦИЯ ИНТЕРФЕЙСА
; ==============================================================================

macro define_gui_layout {
    CreateAppWindow login_window, "FASM Dark Window", 420, 300, 0x1E1E1E
        
        DynamicWindowsToolbar [login_window], 1
        
        fluent_label _label_text, 301
        with_style 301
            set x, 130
            set y, 20
            set width, 140
            set height, 25
            set fontcolor, 0xFFFFFF
        end_style

        fluent_button _btn_text, 105
        with_style 105
            set x, 130
            set y, 65
            set width, 140
            set height, 50
            set background, 0x2D2D2D
            set fontcolor, 0xFFFFFF
            set border_thickness, 1
            set border_color, 0x463F3F
        end_style

        hover_style 105
            set background, 0x3D3D3D
            set fontcolor, 0xF0F0F0
        end_style

        fluent_editline 106
        with_style 106
            set x, 130
            set y, 145
            set width, 140
            set height, 30
            set background, 0x2D2D2D
            set fontcolor, 0xFFFFFF
            set border_thickness, 1
            set border_color, 0x463F3F
        end_style
        
    EndWindow
}
