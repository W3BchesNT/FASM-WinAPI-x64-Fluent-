; ==============================================================================
; IMPORTS.INC — ТАБЛИЦА ИМПОРТА С ПОДДЕРЖКОЙ DWM
; ==============================================================================

section '.idata' import data readable writeable
  library kernel32, 'KERNEL32.DLL', \
          user32,   'USER32.DLL', \
          gdi32,    'GDI32.DLL',  \
          dwmapi,   'DWMAPI.DLL'

  include 'api\kernel32.inc'
  include 'api\user32.inc'
  include 'api\gdi32.inc'

  ; Ручной импорт нужной функции, если её нет в стандартных инклудах FASM
  import dwmapi, \
         DwmSetWindowAttribute, 'DwmSetWindowAttribute'
