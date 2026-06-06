; bootloader.asm
bits 16

KERNEL_SEGMENT equ 0x1000
KERNEL_SECTORS equ 15
KERNEL_START   equ 1

bootloader:
  mov ax, KERNEL_SEGMENT
  mov es, ax
  mov bx, 0x0000

  ; TODO 4A: Set AH = 0x02 (read sectors)
  mov ah, 0x02

  ; TODO 4B: Set AL = KERNEL_SECTORS
  mov al, KERNEL_SECTORS

  mov ch, 0x00
  mov cl, KERNEL_START + 1
  mov dh, 0x00
  mov dl, 0x00
  ; TODO 4C: Panggil int 0x13
  int 0x13

  mov ax, KERNEL_SEGMENT
  mov ds, ax
  mov es, ax
  mov ss, ax

  mov ax, 0xFFFF
  mov sp, ax
  mov bp, ax

  ; TODO 4D: Jump ke KERNEL_SEGMENT:0x0000
  jmp KERNEL_SEGMENT:0x0000


  times 510-($-$$) db 0
  dw 0xAA55
