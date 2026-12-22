

void syscall(int ax, int bx, int cx, int dx);

int main(){

char line[80];
char filename[6];
int i;
int sectorsRead; 
char buffer[13312];  
char dir[512];
int fileentry;
char lineToWrite[80];
int curChar;
int sectorsToWrite;
enableInterrupts();

while(1){
	    

/*STEP 4*/
	syscall(0,"SHELL>",0,0);
	syscall(1,line,0,0); 
	/*STEP  5*/
	if( line[0] =='t' && line[1]== 'y' && line[2]== 'p' && line[3]=='e' && line[4]== ' '){
		for(i=0; i<6; i++){
                        filename[i]= line[5+ i];
                }
		syscall(3, filename,buffer,&sectorsRead);
		if (sectorsRead !=0){
			syscall(0,buffer,0,0);
			syscall(0,"\r\n");
		}else{
			syscall(0,"File Not Found \r\n",0,0);
		}
	}
	else if(line[0] =='e' && line[1]=='x' &&line[2]=='e' && line[3]=='c' && line[4] == ' '){
		for(i=0; i<6; i++){
                	filename[i]= line[5+ i];
                }
		/*syscall(0,filename,0,0);*/
		syscall(4,filename,0,0);
		//syscall(0,"\r\n",0,0);

	}

	else if(line[0] =='d' && line[1]=='i' && line[2]=='r'){
    syscall(2,dir,2,0);
    for(fileentry=0; fileentry<512; fileentry=fileentry+32){

        if(dir[fileentry] != '\0'){
            for(i=0; i<6; i++){
            buffer[i]=dir[fileentry + i];
			}
            buffer[6]=0;

            syscall(0,buffer,0,0);
            syscall(0,"\r\n",0,0);
      }
    }

	}

	else if (line[0] =='d' && line[1]=='e' && line[2]=='l' && line[3]== ' '){
		for(i=0;i<6; i++){
			filename[i]= line[4+ i];
			
		}
	//	syscall(0,"About to delete",0,0);
		 syscall(7,filename,0,0);
	//	syscall(0, "Done with delete",0,0);
	}
	else if (line[0] == 'c' && line[1] == 'o' && line[2] == 'p' && line[3] == 'y' && line[4] == ' ' && line[11] == ' ') {
		for (i = 0; i < 6; i++) {
			filename[i] = line[5 + i];
		}
		//syscall(0, filename, 0, 0);

		syscall(3, filename, buffer, &sectorsRead);
		for (i = 0; i < 6; i++) {
			filename[i] = line[12 + i];
		}
		//syscall(0, filename, 0, 0);

		syscall(8, buffer, filename, sectorsRead);
	}
	else if (line[0] == 'c' && line[1] == 'r' && line[2] == 'e' && line[3] == 'a' && line[4] == 't' && line[5] == 'e' && line[6] == ' ') {
		//do this friday
		curChar = 0;

		//used for padding the filename with extra \0s   
		filename[6];
		for(i=0; i<6;i++){
			filename[i]= '\0';
		}

		while(1) {
			syscall(1, lineToWrite, 0, 0);

			//end loop if empty line entered
			if (lineToWrite[0] == '\r') {
				break;
			}
			 buffer[curChar] = '\0';

			
			//if characters typed into line, append to buffer
			for (i = 0; lineToWrite[i] != '\0'; i++) {
				//if enter is pressed, break so it dosent get appended to the buffer
				if(lineToWrite[i] == '\r'){
					break;
				} 
				buffer[curChar] = lineToWrite[i];
				curChar++;
			}
		
		}
		for (i = 7; i < 13; i++) {
			if( filename[i]== '\r' || filename[i]== '\0'){
				break;
			}
			filename[i-7] = line[i];
			
	
		}
		sectorsToWrite = curChar / 512;
		if (curChar % 512 != 0) {
			sectorsToWrite += 1;
		}
		syscall(8, buffer, filename, sectorsToWrite);
	}
	else if(line[0] =='k' && line[1]== 'i' && line[2]== 'l' && line[3]=='l' && line[4]== ' '){
		 
		syscall(9,line[5],0,0);
		
		syscall(0,"\r\n",0,0);
	}
	else{
		syscall(0,"Command Not Found\r\n",0,0);
		}

	}

}





