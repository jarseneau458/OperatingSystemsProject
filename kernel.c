/*James Arseneau, Micheal Mylett */
void printString(char*);
void readString(char*);
void readSector(char*, int);
void handleInterrupt21(int ax, int bx, int cx, int dx);
int interrupt(int, int, int, int, int);
void readFile(char*, char*, int*);
void executeProgram(char*);
void terminate();
void writeSector(char*, int);
void deleteFile(char*);
void handleTimerInterrupt(int,int);
int processActive[8];
int processStackPointer[8];
int currentProcess;
int main(){
int i;
void killProcess(char*);

char buffer2[512];
char buffer3[512];


/*Project C Step 2 Test
makeInterrupt21();
/*
interrupt(0x21,4,"tstpr1",0,0);

/*Project C step 3 test

interrupt(0x21,4,"tstpr2",0,0);

/* Project C  Step 1 Test 
char buffer[13312]; /*this is the maximum size of a file
int sectorsRead;
makeInterrupt21();
interrupt(0x21, 3, "messag", buffer, &sectorsRead); /*read the file into buffer
if (sectorsRead>0) {
    interrupt(0x21, 0, buffer, 0, 0); /*print out the file
} else {
    interrupt(0x21, 0, "messag not found\r\n", 0, 0); /*no sectors read? then print an error
}*/

/*Step 4 Test*/

makeInterrupt21();

for(i=0;i<8;i++){
	processActive[i]=0;
}

for(i=0;i<8;i++){
	processStackPointer[i]= 0xff00;
}
currentProcess= -1;
interrupt(0x21,4,"shell",0,0);


makeTimerInterrupt();





/*Part D Tests

Step 1 Test
char buffer2[512]
;
 buffer2[0] = 'H';
buffer2[1]= 'I';
*/ 
//char buffer3[512]; 
//writeSector(buffer2,30);
//readSector(buffer3, 30);
//printString(buffer3);

//interrupt(0x21,8, "test message","testing",3);
while(1);

}

/*Step 1*/
void printString(char* chars) {
    int i = 0;
    while (chars[i] != 0x0) { /*continues if the current char is not empty*/
        interrupt(0x10, 0xe*256+chars[i], 0, 0, 0);/*prints current char to screen*/
        i++;
    }
}

/*Step 2*/
void readString(char* array){
    int i =0;
    char c; /* current key that is being pressed*/
    while(1){
        c= interrupt(0x16,0,0,0,0);
        if (c==0xd){   /* If enter button is pressed last 3 elements in the string will be the ASCII of Enter key, line feed and End of String values*/
            array[i]= 0xd; /*AscII of Enter key   */
            i++;
            array[i] = 0xa; /* line feed */
            i++;
            array[i]=0x0; /* end of string*/

            /*prints characters to the screen*/
            interrupt(0x10, 0xe*256+0xd, 0, 0, 0);
            interrupt(0x10, 0xe*256+0xa, 0, 0, 0);
           break;

        }else if(c== 0x8){/* if backspace key is pressed*/
            if(i >0){
                i--;
                interrupt(0x10, 0xe*256+0x8, 0, 0, 0);/*moves cursor to the left*/
               interrupt(0x10, 0xe*256+' ', 0, 0, 0); /*Displays an empty character*/
                interrupt(0x10, 0xe*256+0x8, 0, 0, 0); /*moves cursor to the left again*/
            }
        }else{ /*prints current char if that char isnt a backspace or enter key*/
            array[i]=c;
            i++;
            interrupt(0x10,0xe*256+c, 0,0,0);
        }
    }
}

/*Step 3 */
void readSector(char* buffer, int sector){
    int relative_sec= sector+1;


    /*used formula  AX=AH*256+AL, CX=CH*256+CL and DX=DH*256+DL where AH=2, AL=1, Bx=buffer,
      CH=0, DH=0, CL is sector+1, DL=0x80   */

    interrupt(0x13,2*256+1,buffer, 0*256+relative_sec, 0*256+0x80);

}

//pROJECT d Start Need to test 
void writeSector(char* buffer, int sector){
	int relative_sec= sector+1;

    /*used formula  AX=AH*256+AL, CX=CH*256+CL and DX=DH*256+DL where AH=3, AL=>
      CH=0, DH=0, CL is sector+1, DL=0x80   */

    interrupt(0x13,3*256+1,buffer, 0*256+relative_sec, 0*256+0x80);

}

void deleteFile( char* filename){

	char dir[512];
	char map[512]; 
	int fileentry=0;
	int fileSector=0;
	int fileFound= 0;
		
	readSector( dir, 2);
	readSector( map,1);
//interrupt(0x10, 0xe*256+'a', 0, 0, 0);
	for(fileentry= 0; fileentry < 512; fileentry+=32){
	//If the file is found
	  if (filename[0]==dir[fileentry+0] && filename[1]==dir[fileentry+1] && filename[2]==dir[fileentry+2] && filename[3]==dir[fileentry+3] && filename[4]==dir[fileentry+4] && filename[5]==dir[fileentry+5]) {
//		interrupt(0x10, 0xe*256+'c', 0, 0, 0);

		//go through each sector and set it equal to 0 if it isnt already 

		for (fileSector = 6; fileSector < 32; fileSector++) {
//			interrupt(0x10, 0xe*256+'d', 0, 0, 0);

			 if (dir[fileentry+fileSector] == 00) {
				break; 
			}else{
				map[dir[fileentry+fileSector]] = 0;
			}//else statement 
		}//for statement
	dir[fileentry] = '\0';
	writeSector(map,1);
	writeSector(dir,2);
	break;
              
      }// if statement
	
    }//first for loop


//interrupt(0x10, 0xe*256+'b', 0, 0, 0);
 
}

void writeFile(char* buffer, char* filename, int numberOfSectors){
	char map[512];
	char dir[512];
	char filenameTemp[6];
	int i;
	int iterator1;
	int iterator2;
	int iterator3;
	int iterator4;
	int fileEntry;
	char sectorBuffer[512];
	readSector(map, 1);
	readSector(dir, 2);
	
	/*Sets every  char to 0....*/
	for(i=0; i<6;i++){
		filenameTemp[i]= '\0';
                                  
	}
	/*Then fills the array with the filename including the extra 0s*/
        for(i=0; i <6;i++){
        	filenameTemp[i]=filename[i];

		if(filenameTemp[i]=='\0'){
                	break;
		}
	}

	for (iterator1 = 0; iterator1 < 512; iterator1 += 32) { //checks thru directory for blank entry
		if (dir[iterator1] == '\0') { //may not work with filenames of length <6

			for(i=0; i<6;i++){
				dir[iterator1 + i]= filenameTemp[i];
			}

			for (iterator2 = 6; iterator2 < 32; iterator2++) { //sets all sector entries for that directory to 0
				dir[iterator1 + iterator2] = 0;
			}
			fileEntry = iterator1;

//			printString("Found a space");
			break;
		}
		
	}
	
	for (iterator1 = 0; iterator1 < numberOfSectors; iterator1 ++) { //does this for number of sectors provided
		//printString("about to write sector");
		for (iterator2 =0; iterator2 < 512; iterator2++) { // saves chunks of 512 characters from buffer to a temporary buffer to be written to a sector
			sectorBuffer[iterator2] = buffer[iterator1*512 + iterator2];
		}
		//printString("filled sector buffer");
		for (iterator3 = 3; iterator3 < 512; iterator3++) { //looks thru the map for an empty space
			if (map[iterator3] == 0) {
				map[iterator3] = 0xff;
				// use fileEntry to look for a 0 somewhere after the name, if found replace with iterator3
				dir[fileEntry + iterator1 + 6]= iterator3;
				//write to the sector
				writeSector(sectorBuffer, iterator3);
				break;
			}

		}
	}
	//printString("Done with write");

	//write dir and map back to real dir and map
	writeSector(dir, 2);
	writeSector(map, 1);
}

//end of function

/* Start of Project C */


void readFile(char* filename, char* buffer, int* sectorsRead) {
    char dir[512];
    int fileFound = 0;
    int fileentry;
    int fileSector;
    *sectorsRead = 0;
    readSector((char*) dir, 2);

    for (fileentry = 0; fileentry < 512; fileentry+=32) {
        if (filename[0]==dir[fileentry+0] && filename[1]==dir[fileentry+1] && filename[2]==dir[fileentry+2] && filename[3]==dir[fileentry+3] && filename[4]==dir[fileentry+4] && filename[5]==dir[fileentry+5]) {
            fileFound = 1; /* throws error unless int defined for some reason */

            /*int fileSector;*/
            for (fileSector = 6; fileSector < 32; fileSector++) {
                /* iterate through every number listed after the file name that isn't 00 and add to buffer */
                if (dir[fileentry+fileSector] == 00) {
                    break;
                } else { /* does this if the directory number is not 00 */
                    readSector((char*) buffer, dir[fileentry+fileSector]);
                   buffer += 512;
                    *sectorsRead += 1;
                }
            }
            break;
        }
    }
    return;
}

void executeProgram(char* name){
	char buffer[13312];
	int sectorsRead;
	int i;
	int j = 0;
	int segment;
	int dataseg;

	readFile(name, buffer, &sectorsRead);

	dataseg = setKernelDataSegment(); //can this wrap whole for loop? (no)
	for (i=0; i < 8; i++) {
		if (processActive[i] == 0) {
			restoreDataSegment(dataseg); //right spot?
			segment = 0x1000 * (2 + i);
			while (j < sectorsRead * 512) {
				putInMemory(segment, j, buffer[j]);
				j++;
			}
			initializeProgram(segment);
			dataseg = setKernelDataSegment();
			processActive[i] = 1;
			processStackPointer[i] = 0xff00;
			//restoreDataSegment(dataseg);
			break;
		}
	}
	restoreDataSegment(dataseg);

	/*
	if(sectorsRead ==0){
+		interrupt(0x21,0,"Error: no sectors read\r\n",0,0);
	}else{
		while(i< sectorsRead*512){
			putInMemory(0x2000,i, buffer[i]);
			i++;
		}
		launchProgram(0x2000);
	}
	*/
}


/*Step 3 */ 
void terminate() { /* was terminate(char* name) */
	
	int dataseg =setKernelDataSegment();
	processActive[currentProcess]= 0; 
	restoreDataSegment(dataseg);

while(1);
	
}

void handleTimerInterrupt(int segment, int sp){
	int dataseg;
	int i;
	dataseg = setKernelDataSegment();
	
	        for(i=0; i<8; i++)
        {
                putInMemory(0xb800,60*2+i*4,i+0x30);
                if(processActive[i]==1)
                        putInMemory(0xb800,60*2+i*4+1,0x20);
                else
                        putInMemory(0xb800,60*2+i*4+1,0);
        }



	if(currentProcess!= -1){
		processStackPointer[currentProcess]=sp;
	}
		
	while(1){
		currentProcess++;
		 if(currentProcess == 8){
                        currentProcess =0;
                }

		
		if (processActive[currentProcess] ==1){
			break; 
		}
		

		
	}
	segment = (currentProcess+2)* 0x1000;
	sp=processStackPointer[currentProcess];
	restoreDataSegment(dataseg);
		
	returnFromTimer(segment,sp);
}


void killProcess(char* bx){
	int dataseg;
	int processToKill;
	
	dataseg = setKernelDataSegment();

	processToKill = bx - '0'; //found this online. Converts char to int
	processActive[processToKill]=0;
	restoreDataSegment(dataseg);
}

/* End of Project C */

/*step4 and 5 */
void handleInterrupt21(int ax, int bx, int cx, int dx){

if(ax==0){

    printString((char*) bx);
    }
else if(ax==1){
    readString((char*) bx);
    }
else if(ax==2){
    readSector((char*) bx, cx);
    }
else if(ax==3){
    readFile((char*) bx, (char*) cx, (int*) dx);
	}
else if(ax==4){
    executeProgram((char*)bx);
    	}
else if( ax==5){
	terminate();
	}
else if(ax==6){
	writeSector((char*)bx, cx);
	}
else if(ax==7){
	deleteFile((char*)bx);
	}
else if(ax==8){
	writeFile((char*)bx,cx,dx);
	}
else if(ax==9){
	killProcess((char*)bx);
	}
}



