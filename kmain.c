extern void run_sum_test(void);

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

int addition(int arg1, int arg2){
	return arg1 + arg2;
}

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg)
{
	char *fb = (char *) 0x000B8000;
	fb[i] = c;
	fb[i+1] = ((fg & 0x0F) << 4) | (bg & 0x0F);
}

void clear(void){
	for(int i = 0; i <= 3999; i+=2){
		fb_write_cell(i, ' ', DEFAULT_FG, DEFAULT_BG);
	}
}

unsigned int string_length(const char *input){
	unsigned int length = 0;
	while(input[length] != '\0'){
		length++;
	}
	return length;
}

void writeword(const unsigned int offset, const char* input){
	const unsigned int length = string_length(input);
	for(unsigned int i = 0; i < length * 2; i+= 2){
		fb_write_cell(i + offset, input[i/2], DEFAULT_FG, DEFAULT_BG);
	}
}

void kmain(void){
	clear();
	fb_write_cell(0, 'A', DEFAULT_FG, DEFAULT_BG);
	writeword(160, "Hello!");
	writeword(320, "Hello there!");
	for(;;){
	}
}