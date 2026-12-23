# James Arseneau, Michael Mylett, Zach Swett.

## Brief Overview
- This was a semester long project given to us where we work in groups to create our own operating systems. The whole project was broken up into 5 smaller ones (Projects A through E). We used a virtual machine and simulator(given to us by our professor) to run the operating system.
- The majority of our work was creating a kernel(kernel.c) and shell(shell.c)
- All other files(assembely and other test/miscelleanous files) were provided to us by our professor.
- Each project was originally done on a different repository for simplicity. I combined them here with each part having each own branch. Each project contains a link to the original repository in the readme.
- Each readme contains information about the functions we wrote for that project either in kernel.c or shell.c
- The readme files for each part are in their respective branches but I've also added them to this one.

## Final Result
We have 6 different shell commands: type(prints out the contents of a file.), exec(executes a file), dir(prints a list of all files in the directory), create(creates a text file), del(deletes a file), and kill(stops an active process).

---

## Project A
Setting up virtual machine and simulator to run operating system (Not on github).

---

## Project B
[Project B](https://github.com/MichaelMylett/ArseneauMylettComp350ProjectB)  
**James Arsenau, Michael Mylett**

For testing our functions, we ran them in main using generic string buffers as described in the project directions. These were all commented out before completing the last step, but are all visible directly under main(). For the Step 5 test, we used another generic buffer "line" of 80 characters, called the makeInterrupt() function provided to us in Assembly code, and were successfully able to call on each of our previously defined functions in the interrupt format of "interrupt(0x21, AX, BX, CX, DX). The inner workings of each step of the project are explained below.

### void printString(char* chars)
printString() takes in a character array (essentially a "string"), then iterates through each individual character in the array and prints it onto the screen. The loop ends when the while loop reaches the null terminator of the array, or 0x0 in hex.

### void readString(char* array)
readString() takes in a character array similarly to our first function. The function repeatedly calls "c= interrupt(0x16,0,0,0,0);" inside a while loop, recording the current keyboard input in the variable c. If "enter" is pressed, the function adds the ASCII for "enter" as well as the line feed sequentially in the array, then ends it with the null terminator "0x0" and breaks from the infinite while loop, ending the function. The entire array is then printed. If "backspace" is pressed, the cursor is moved to the left and the last character is replaced by an empty space. If any other key is pressed, the function adds that character to the end of the array.

### void readSector(char* buffer, int sector)
readSector() takes in a character array and an integer. It then calls "interrupt(0x13,2*256+1,buffer, 0*256+relative_sec, 0*256+0x80)", with relative_sec being the provided integer + 1. This interrupt writes the data that it reads from the sector in the function's input and writes it into the buffer which was also provided.

### void handleInterrupt21(int ax, int bx, int cx, int dx)
handleInterrupt21() is as simple if and else statement that takes in an AX, BX, CX, and DX value (all of which are integers). AX refers to the previously defined function you want to call, with 0 being printString, 1 being readString, and 2 being readSector. Any AX input above 2 results in an error message being printed, using our printString function. Every function in the if else chain references BX as "(char*) bx", which essentially tells the function that BX is a memory address intended for reading/writing. CX is only used in the case of AX being 2, where it is used as the integer representing sector in the calling of readSector. DX is not used at all, and is always a 0 in our test calls above in main().

---

## Project C
[Project C](https://github.com/MichaelMylett/ArseneauMylettSwettComp350ProjectC)  
**James Arseneau, Michael Mylett, Zach Swett**

For testing our operating system features, we ran our functions in main or used shell commands based on what was described in each step of the project. Any function call tests that are not still commented out in main() are provided in the project document posted on Bloackboard, which gives instructions on how to test each function.

### readFile
The readFile() function is provided with a file name, buffer, and sectorsRead counter. It reads the directory entry for the file name given and scans it for sector entries until it finds an empty space. It then repeatedly adds individual sectors of the file to the main buffer (which, in our case, is as large as the max file size). This allows the file to be printed in main() using the buffer the file has been transferred into.

### executeProgram
The executeProgram() function takes in a program name and uses the previous readFile() function to write the contents of the program to a maximum-file-size buffer. It then writes these contents to the system memory, using sectorsRead to track how much data to write (so that it doesn't write the full buffer, which is likely mostly empty, to memory). It then runs the launchProgram() function that was provided to us to run the program from location 0x2000 in memory.

### terminate
Terminate originally just told the computer to hang up, but was later rewritten to reload the shell. It does this by simply running executeProgram with the program name set to "shell\0".

### shell
We created a fairly primitive shell which would allow us to run certain commands through the operating system in real time rather than having to prepare every function we wanted to run in main(). These commands use custom syscalls to run functions we wrote in kernel.c. All syscalls reference our custom interrupts by number (for example, syscall(1, ...) is the same as calling interrupt(0x21, 1, ...)). The two shell functions we wrote for this project were "type" and "exec".

### type
The type command works by reading the 6 characters typed after the word "type " (take note of the space, it is necessary to include a space after all our shell commands). Those characters are written to a fileName buffer, which is then used in a readFile syscall to write the contents of that file into a maximum-file-size buffer, then printing that large buffer with a printString syscall.

### exec
Exec uses the same system of tracking the file name provided in the calling of the shell command, then simply using an executeProgram syscall to run the program.

---

## Project D
[Project D](https://github.com/zswett10/ArseneauMylettSwettComp350ProjectD)  
**James Arseneau, Michael Mylett, Zach Swett**

For testing our operating system features, we ran our functions in main or used shell commands based on what was described in each step of the project. Any function call tests that are not still commented out in main() are provided in the project document posted on Bloackboard, which gives instructions on how to test each function.

### writeSector
The writeSector function is rather simple. It takes in a buffer and an integer for the sector you want to write to, then writes the text from the buffer provided into that sector using interrupt 0x13. It is almost identical to our readSector, just with some numbers changed so that it writes from the buffer instead of reading into it.

### dir
The dir command in the shell reads the directory to a buffer called "dir". It then reads through the buffer, printing out the first 6 characters from every file entry in the buffer (the first 6 characters in each directory entry are always the name of the file). It only prints file names that do not start with a '\0' character, so that no deleted files are printed.

### deleteFile
This function first reads the directory and map to buffers called dir and map respectively. It then searches through the directory to find an entry with a name that matches the file name provided. When it finds the entry, it looks through all sector entries for that file until finding an empty space, and sets those sector numbers in the map to be 0, so that the system knows those sectors can now be written to. It then sets the first character in the directory entry to '\0' so that the directory entry can also be overwritten. The dir and map buffers are then written back to the real directory and map.

### writeFile
The writeFile function first writes the directory and map to buffers named dir and map respectively, then searches through the dir buffer until it finds an entry where the first character is '\0'. This signals that this entry is empty or deleted, and that anything in it may be overwritten. It then overwrites the name of the directory entry with the file name provided by the user, and sets all sector entries for that directory entry to 0. It then writes from the buffer provided to a smaller, sector-sized buffer called sectorBuffer, and writes the contents of sectorBuffer to the first empty sector in the map it can find, marking that sector as used in both the map and directory entry for the file. It does this repeatedly for the amount of sectors the user told it to write to. Lastly, it overwrites the directory and map with the dir and map from the function using writeSector.

### copy
The copy command is rather simple, as it uses both readFile and writeFile syscalls while recycling the same sectorsRead value from both so that the file size matches. It writes the contents of the first file name given to the buffer, then uses the same buffer and the same sectorsRead value from running readFile with the second file name to write a new file to an empty space.

### create
The create command essentially runs an infinite loop that takes whatever the user writes (including pressing enter, which is received as a \r\n) and writes it to a buffer. This loop only ends when the user presses enter without anything typed on the current line. It also keeps track of how many characters have been written to the buffer and does some simple division math to find how many sectors should be written for the file you are creating. It then uses a writeFile syscall with the provided file name, the buffer containing the text, and the sectorsToWrite result to write the text file to the disk.

---

## Project E(final version on main branch)
[Project E](https://github.com/MichaelMylett/ArseneauMylettSwettComp350ProjectE)

For testing our operating system features, we ran our functions in main or used shell commands based on what was described in each step of the project. Any function call tests that are not still commented out in main() are provided in the project document posted on Bloackboard, which gives instructions on how to test each function.

### Updated Kernel function

#### executeProgam(char* name)
The executeProgram function takes in a filename and executes it. It uses 2 arrays that make up a process table. processActive[8] keeps track of the active process. and processStackPointer[8] to keep track of the stack pointer for each active process. When initialized in main(), each index of processActive is set to 0 and processStackPointer to 0xff00. executeProgram() first starts by reading a file using the readFile() function. Then it finds an empty spot(any index with a value of 0) in the processActive array. It then sets the segment and puts the file contents into it. After, it calls initializeProgram(segment) and sets the value of that index in processActive to 1 to mark that process as active. It then sets the corresponding index's value in processStackPointer back to 0xff00.

Note: Since the variables of the process table are global variables stored in the kernel's segment, to access these variables we were provided two assembly functions. Those being setKernelDataSegment() and restoreDataSegment() which surround the variable which is being accessed.

Ex.
```c
dataseg = setKernelDataSegment();  
currentProcess=...
restoreDataSegment(dataseg);
```

#### handleTimerInterrupt(int segment, int sp)
This function takes in two ints (a segment and a stack pointer(sp) ). First it draws the active process ids to the top right of the screen. If currentProcess != -1. (-1 the deafult value set for currentProcess in main meaning no process is running) it saves the stack pointer of the current process to the processStackPointer array. Then in the while(1) loop, it loops through the processActive array to find an active process to run. If a process is found, it gets the current segment and stack pointer of that process. It then calls the provided assembly function: returnFromTimer with segment and the stack pointer passed in as parameters.

#### void terminate()
Simple function to end an active process. Sets the current process in the processActive array = 0

#### killProcess(char *bx)
takes in a char which is the process to kill and sets that process to 0 in processActive

#### void handleInterrupt21
Added another interrupt21 call for the killProcess function where Ax= 9 and bx is the process id

#### main()
calls a provided assembly function makeInterrupt21(). Intializes the processActive and processStackPointer arrays, then loads the shell using interrupt 21. Finally itcalls another provided assemebly function: makeTimerInterrupt()

### Shell
Added a kill command where the user enters the process id to kill it
