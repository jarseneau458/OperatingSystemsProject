dd if=/dev/zero of=diskc.img bs=512 count=1000 
nasm bootload.asm
dd if=bootload of=diskc.img bs=512 conv=notrunc seek=0 
bcc -ansi -c -o kernel_c.o kernel.c
gcc -o loadFile loadFile.c

as86 -o kernel_asm.o kernel2.asm 
ld86 -o kernel -d kernel_c.o kernel_asm.o

#compiling shell
bcc -ansi -c -o shell.o shell.c
as86 -o userlib.o userlib.asm
ld86 -d -o shell shell.o userlib.o


bcc -ansi -c -o tstpr1.o  tstpr1.c
bcc -ansi -c -o tstpr2.o tstpr2.c 
as86 -o userlib.o userlib.asm
ld86 -d -o tstpr1 tstpr1.o userlib.o
ld86 -d -o tstpr2 tstpr2.o userlib.o 

bcc -ansi -c -o number.o number.c
bcc -ansi -c -o letter.o letter.c

as86 -o userlib.o userlib.asm
ld86 -d -o number number.o userlib.o
ld86 -d -o letter letter.o userlib.o


./loadFile kernel
./loadFile shell
./loadFile message.txt
./loadFile tstpr1
./loadFile tstpr2
./loadFile number
./loadFile letter

java -jar ~/Downloads/simulator.jar



