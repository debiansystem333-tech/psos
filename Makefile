all: boot.bin idt.o isr.o paging.o kernel.o boot.o

boot.o: boot.S
	as --32 boot.S -o boot.o

kernel.o: kernel.c
	gcc -ffreestanding -nostdlib -fno-pic -fno-stack-protector -m32 -c kernel.c -o kernel.o

paging.o: paging.c paging.h
	gcc -ffreestanding -nostdlib -fno-pic -fno-stack-protector -m32 -c paging.c -o paging.o
fault.o: fault.c fault.h
	gcc -ffreestanding -nostdlib -fno-pic -fno-stack-protector -m32 -c fault.c -o fault.o
com1.o: com1.c com1.h
	gcc -ffreestanding -nostdlib -fno-pic -fno-stack-protector -m32 -c com1.c -o com1.o
idt.o: idt.c idt.h
	gcc -ffreestanding -nostdlib -fno-pic -fno-stack-protector -m32 -c idt.c -o idt.o

pmm.o: pmm.c pmm.h
	gcc -ffreestanding -nostdlib -fno-pic -fno-stack-protector -m32 -c pmm.c -o pmm.o

isr.o: isr.S
	as --32 isr.S -o isr.o

boot.bin: boot.o kernel.o paging.o isr.o idt.o pmm.o fault.o com1.o
	ld -m elf_i386 -T linker.ld --oformat binary boot.o kernel.o idt.o isr.o paging.o pmm.o com1.o fault.o -o boot.bin

run:
	qemu-system-i386 -drive format=raw,file=boot.bin -m 32M -no-reboot -d int

run-nox:
	qemu-system-i386 -drive format=raw,file=boot.bin -m 32M -no-reboot -d int -nographic

clean:
	rm -rf *.o boot.bin
