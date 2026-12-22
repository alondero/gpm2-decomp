// MATCH: exact
// Oracle function at virtual address 0x004b7720.

extern unsigned char commentary_text;
extern char s__wav__00719720[];
extern char s_intro_00719718[];
int _itoa();
int strcat();
int strcpy();

void add_intro_sound(int number_2, char append)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, s_intro_00719718);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    strcat(the_text, s__wav__00719720);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
