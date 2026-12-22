// MATCH: exact
// Oracle function at virtual address 0x004b8150.

extern unsigned char commentary_text;
extern unsigned char DAT_00719848;
extern char s__wav__0071984c[];
int _itoa();
int strcat();
int strcpy();

void add_g_sound(int number_2, char append)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, &DAT_00719848);
    --number_2;
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    strcat(the_text, s__wav__0071984c);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
