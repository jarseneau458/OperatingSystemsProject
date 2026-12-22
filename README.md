# James Arseneau, Michael Mylett, Zach Swett
# Project D
[Project D](https://github.com/zswett10/ArseneauMylettSwettComp350ProjectD)  
For testing our operating system features, we ran our functions in main or used shell commands based on what was described in each step of the project. Any function call tests that are not still commented out in main() are provided in the project document posted on Bloackboard, which gives instructions on how to test each function.

# writeSector

The writeSector function is rather simple. It takes in a buffer and an integer for the sector you want to write to, then writes the text from the buffer provided into that sector using interrupt 0x13. It is almost identical to our readSector, just with some numbers changed so that it writes from the buffer instead of reading into it.

# dir

The dir command in the shell reads the directory to a buffer called "dir". It then reads through the buffer, printing out the first 6 characters from every file entry in the buffer (the first 6 characters in each directory entry are always the name of the file). It only prints file names that do not start with a '\0' character, so that no deleted files are printed.

# deleteFile

This function first reads the directory and map to buffers called dir and map respectively. It then searches through the directory to find an entry with a name that matches the file name provided. When it finds the entry, it looks through all sector entries for that file until finding an empty space, and sets those sector numbers in the map to be 0, so that the system knows those sectors can now be written to. It then sets the first character in the directory entry to '\0' so that the directory entry can also be overwritten. The dir and map buffers are then written back to the real directory and map.

# writeFile

The writeFile function first writes the directory and map to buffers named dir and map respectively, then searches through the dir buffer until it finds an entry where the first character is '\0'. This signals that this entry is empty or deleted, and that anything in it may be overwritten. It then overwrites the name of the directory entry with the file name provided by the user, and sets all sector entries for that directory entry to 0. It then writes from the buffer provided to a smaller, sector-sized buffer called sectorBuffer, and writes the contents of sectorBuffer to the first empty sector in the map it can find, marking that sector as used in both the map and directory entry for the file. It does this repeatedly for the amount of sectors the user told it to write to. Lastly, it overwrites the directory and map with the dir and map from the function using writeSector.

# copy

The copy command is rather simple, as it uses both readFile and writeFile syscalls while recycling the same sectorsRead value from both so that the file size matches. It writes the contents of the first file name given to the buffer, then uses the same buffer and the same sectorsRead value from running readFile with the second file name to write a new file to an empty space.

# create

The create command essentially runs an infinite loop that takes whatever the user writes (including pressing enter, which is received as a \r\n) and writes it to a buffer. This loop only ends when the user presses enter without anything typed on the current line. It also keeps track of how many characters have been written to the buffer and does some simple division math to find how many sectors should be written for the file you are creating. It then uses a writeFile syscall with the provided file name, the buffer containing the text, and the sectorsToWrite result to write the text file to the disk.
