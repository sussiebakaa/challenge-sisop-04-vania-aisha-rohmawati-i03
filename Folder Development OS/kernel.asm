; kernel.asm
global _putInMemory

; void putInMemory(int segment, int address, char character)
; argument di stack:
;   [bp+4] = segment
;   [bp+6] = address
;   [bp+8] = character
_putInMemory:
  push bp
  mov bp, sp
  push ds
  mov ax, [bp+4]
  mov si, [bp+6]
  mov cl, [bp+8]
  ; TODO 4E: Set ds = ax
  mov ds, ax

  ; TODO 4F: Tulis cl ke [si]
  mov [si], cl
  
  pop ds
  pop bp
  ret
