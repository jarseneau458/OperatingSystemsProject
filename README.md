# James Arseneau, Michael Mylett, Zach Swett.
# Project E

For testing our operating system features, we ran our functions in main or used shell commands based on what was described in each step of the project. Any function call tests that are not still commented out in main() are provided in the project document posted on Bloackboard, which gives instructions on how to test each function.


# Kernel methods 
## executeProgam(char* name)
The executeProgram function takes in a filename and executes it. It uses 2 arrays that make up a process table. processActive[8] keeps track of the active process. and processStackPointer[8] to keep track of the stack pointer for each active process. When initialized in main(), each index of processActive is set to 0 and processStackPointer to 0xff00. executeProgram() first starts by reading a file using the readFile() function. Then it finds an empty spot(any index with a value of 0) in the processActive array. It then sets the segment and puts the file contents into it. After, it calls initializeProgram(segment) and sets the value of that index in processActive to 1 to mark that process as active. It then sets the corresponding index's value in processStackPointer back to 0xff00. 

Note: Since the variables of the process table are global variables stored in the kernel's segment, to access these variables we were provided two assembly functions. Those being setKernelDataSegment() and restoreDataSegment() which surround the variable which is being accessed.

Ex. 
```
dataseg = setKernelDataSegment();  
currentProcess=...
restoreDataSegment(dataseg);
```


## handleTimerInterrupt(int segment, int sp) 
This function takes in two ints (a segment and a stack pointer(sp) ). First it draws the active process ids to the top right of the screen. If currentProcess != -1. (-1 the deafult value set for currentProcess in main meaning no process is running) it saves the stack pointer of the current process to the processStackPointer array. Then in the while(1) loop, it loops through the processActive array to find an active process to run. If a process is found, it gets the current segment and stack pointer of that process. It then calls the provided assembly function: returnFromTimer with segment and the stack pointer passed in as parameters.


## void terminate()
Simple function to end an active process. Sets the current process in the processActive array = 0

## killProcess(char *bx)
takes in a char which is the process to kill and sets that process to 0 in processActive

## void handleInterrupt21
Added another interrupt21 call for the killProcess function where Ax= 9 and bx is the process id


## main()
calls a provided assembly function makeInterrupt21(). Intializes the processActive and processStackPointer arrays, then loads the shell using interrupt 21. Finally itcalls another provided assemebly function: makeTimerInterrupt()

# Shell
Added a kill command where the user enters the process id to kill it
