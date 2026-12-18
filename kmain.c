//I'vwe decided to dedicate kmain as a file that handles basic output in VGA mode.

extern void run_sum_test(void);
#include "headerfiles/io.h"
#include "headerfiles/gdt.h"

#define FB_BLACK		0
#define FB_BLUE			1
#define FB_GREEN		2
#define FB_CYAN			3
#define FB_RED			4
#define FB_MAGENTA		5
#define FB_BROWN		6
#define FB_LGREY		7
#define FB_DGREY		8
#define FB_LBLUE		9
#define FB_LGREEN		10
#define FB_LCYAN		11
#define FB_LRED			12
#define FB_LMAGENTA		13
#define FB_LBROWN		14
#define FB_WHITE		15

#define DEFAULT_FG 		FB_BLACK
#define DEFAULT_BG		FB_LMAGENTA

#define FB_COMMAND_PORT	0x3D4
#define FB_DATA_PORT	0x3D5

#define FB_HIGH_BYTE_COMMAND	14
#define FB_LOW_BYTE_COMMAND		15

int addition(int arg1, int arg2){
	return arg1 + arg2;
}

void MOVECURSOR(unsigned short position){
	outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);			//set the framebuffer command port to set the high byte.
	outb(FB_DATA_PORT, ((position>>8) & 0x00FF));			//set the position, shift so that it matches high byte,
	outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);				//set the framebuffer command port to the low byte,
	outb(FB_DATA_PORT, (position&0x00FF));					//set the position, in the lowbyte,
	//movecursor is for some reason row * 80 + column.
}

void WRITECELL(unsigned int i, char c, unsigned char fg, unsigned char bg)
{
	char *fb = (char *) 0x000B8000;
	fb[i] = c;
	fb[i+1] = ((fg & 0x0F) << 4) | (bg & 0x0F);
}

void CLEAR(void){
	for(int i = 0; i <= 3999; i+=2){
		WRITECELL(i, ' ', DEFAULT_FG, DEFAULT_BG);
	}
}

unsigned int STRINGLENGTH(const char* input){
	unsigned int length = 0;
	while(input[length] != '\0'){
		length++;
	}
	return length;
}

void WRITEWORD(const unsigned int offset, const char* input){
	const unsigned int length = STRINGLENGTH(input);
	for(unsigned int i = 0; i < length * 2; i+= 2){
		WRITECELL(i + offset, input[i/2], DEFAULT_FG, DEFAULT_BG);
	}
}

char* STRINGAPPENDCHAR(char character, char* target){
	unsigned int length = STRINGLENGTH(target);
	target[length] = character;
	target[length+1] = '\0';
	return target;
}

//use string_length to try and find the current index.
/*
how text formatting will work:

1. COMMAND -> green
2. NUMBER OF ARGUMENTS FOR INPUT -> cyan
3. INPUT -> brown
4. NUMBER OF ARGUMENTS FOR OUTPUT -> blue
5. OUTPUT -> red

let's just output them for now.
*/

void PARSESTRING(const char* input){
	//every function will return a number.
	//lets for shits and giggles add "calc" as one.
	// char* COMMAND = "\0";
	// char* NUMARGINPUT = "\0";
	unsigned int numarg = 0;
	// char* INPUT = "\0";
	// char* NUMARGOUTPUT = "\0";
	unsigned int numarg2 = 0;
	// char* OUTPUT= "\0";

	/*
	okay it turns out that if i do the char* method
	these are simply just pointers that live in rodata --
	so they overlap each other. using these "arrays"
	i can force allocate volatile bytes on the stack
	to make it work.
	*/

	char COMMAND[32] = {0};
	char NUMARGINPUT[32] = {0};
	char INPUT[64] = {0};
	char NUMARGOUTPUT[32] = {0};
	char OUTPUT[64] = {0};

	unsigned int index = 0; //unsigned int limit = string_length(input);

	while(input[index] != ' '){
		//this will recieve the command.
		STRINGAPPENDCHAR(input[index], COMMAND);
		index++;
	}

	index++;

	while(input[index] != ' '){
		//this will recieve the input numbers.
		STRINGAPPENDCHAR(input[index], NUMARGINPUT);
		numarg = input[index] - '0';
		index++;
	}

	index++;

	unsigned int spacecounter2 = 0;
	while(spacecounter2 < numarg){
		//first check if it's a valid value!
		if(spacecounter2 + 1 == numarg && input[index] == ' ') break;
		else if(spacecounter2 + 1 != numarg && input[index] == ' ') spacecounter2++;
		STRINGAPPENDCHAR(input[index], INPUT);
		index++;
	}

	index++;

	while(input[index] != ' '){
		//this will recieve the output number.
		STRINGAPPENDCHAR(input[index], NUMARGOUTPUT);
		numarg2 = input[index] - '0';
		index++;
	}

	index++;

	unsigned int spacecounter = 0;
	while(spacecounter < numarg2){
		//first check if it's a valid value!
		if(spacecounter + 1 == numarg2 && input[index] == '\0') break;
		else if(spacecounter + 1 != numarg2 && input[index] == ' ') spacecounter++;
		STRINGAPPENDCHAR(input[index], OUTPUT);
		index++;
	}

	WRITEWORD(0, COMMAND);
	WRITEWORD(160, NUMARGINPUT);
	WRITEWORD(320, INPUT);
	WRITEWORD(480, NUMARGOUTPUT);
	WRITEWORD(640, OUTPUT);

}

void CLEARROW(unsigned int row){
	//row is the row we're clearing here.
	for(int j = 0; j < 160; j+=2){
		WRITECELL(row*160+j, ' ', DEFAULT_FG, DEFAULT_BG);
	}
}

void SCROLL(void){
	//basically remove everything from the top row.
	//then shift everything one row down to the top.
	for(int i = 1; i < 25; i++){
		for(int j = 0; j < 160; j+=2){
			char* fb = (char *) 0x000B8000;
			fb[(i-1) * 160 + j] = fb[i * 160 +j];
			fb[(i-1) * 160 + j + 1] = fb[(i*160+j)+1];
		}
	}

	CLEARROW(24);
}



void kmain(void){
	gdt_init();
	CLEAR();
	WRITECELL(0, 'A', DEFAULT_FG, DEFAULT_BG);
	PARSESTRING("CALC 2 3 4 1 ADD");
	SCROLL();
	MOVECURSOR(0);
	for(;;){
	}
}