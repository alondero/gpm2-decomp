// MATCH: exact
// Oracle function at virtual address 0x004b6600.

extern unsigned char commentary_text;
extern char s__wav__00719538[];
int _itoa();
int strcat();
int strcpy();

void add_number_sound(int number, char append)
{
    char the_text [20];
    char text [12];

    _itoa(number, text, 10);
    strcpy(the_text, text);
    strcat(the_text, s__wav__00719538);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
