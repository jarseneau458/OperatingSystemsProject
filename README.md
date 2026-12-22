# James Arseneau, Michael Mylett, Zach Swett
# Project C
[Project C](https://github.com/MichaelMylett/ArseneauMylettSwettComp350ProjectC)  
For testing our operating system features, we ran our functions in main or used shell commands based on what was described in each step of the project. Any function call tests that are not still commented out in main() are provided in the project document posted on Bloackboard, which gives instructions on how to test each function.

# readFile

The readFile() function is provided with a file name, buffer, and sectorsRead counter. It reads the directory entry for the file name given and scans it for sector entries until it finds an empty space. It then repeatedly adds individual sectors of the file to the main buffer (which, in our case, is as large as the max file size). This allows the file to be printed in main() using the buffer the file has been transferred into.

# executeProgram

The executeProgram() function takes in a program name and uses the previous readFile() function to write the contents of the program to a maximum-file-size buffer. It then writes these contents to the system memory, using sectorsRead to track how much data to write (so that it doesn't write the full buffer, which is likely mostly empty, to memory). It then runs the launchProgram() function that was provided to us to run the program from location 0x2000 in memory.

# terminate

Terminate originally just told the computer to hang up, but was later rewritten to reload the shell. It does this by simply running executeProgram with the program name set to "shell\0".

# shell

We created a fairly primitive shell which would allow us to run certain commands through the operating system in real time rather than having to prepare every function we wanted to run in main(). These commands use custom syscalls to run functions we wrote in kernel.c. All syscalls reference our custom interrupts by number (for example, syscall(1, ...) is the same as calling interrupt(0x21, 1, ...)). The two shell functions we wrote for this project were "type" and "exec".

# type

The type command works by reading the 6 characters typed after the word "type " (take note of the space, it is necessary to include a space after all our shell commands). Those characters are written to a fileName buffer, which is then used in a readFile syscall to write the contents of that file into a maximum-file-size buffer, then printing that large buffer with a printString syscall.

# exec

Exec uses the same system of tracking the file name provided in the calling of the shell command, then simply using an executeProgram syscall to run the program.
