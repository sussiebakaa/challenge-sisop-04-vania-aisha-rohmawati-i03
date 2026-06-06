prepare:
	dd if=/dev/zero of=floppy.img bs=512 count=2880

bootloader:
	nasm -f bin bootloader.asm -o bootloader.bin
	dd if=bootloader.bin of=floppy.img bs=512 count=1 conv=notrunc

kernel:
	# TODO 6A: Assemble kernel.asm dengan nasm -f as86
	nasm -f as86 kernel.asm -o kernel-asm.o
	
	# TODO 6B: Compile kernel.c dengan bcc -ansi -c
	bcc -ansi -c kernel.c -o kernel.o

	# TODO 6C: Link dengan ld86 -o kernel.bin -d kernel.o kernel-asm.o
	ld86 -o kernel.bin -d kernel.o kernel-asm.o
	
	dd if=kernel.bin of=floppy.img bs=512 seek=1 conv=notrunc

build: prepare bootloader kernel

run:
	bochs -q -f bochsrc.txt

clean:
	rm -f *.o *.bin *.img
