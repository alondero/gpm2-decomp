// MATCH: exact
// Oracle function at virtual address 0x004b7520.

extern unsigned char commentary_text;
extern unsigned char DAT_007196e0;
extern char s__wav__007196e8[];
int _itoa();
int strcat();
int strcpy();

void add_weat_sound(int number_2, char append)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, &DAT_007196e0);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    strcat(the_text, s__wav__007196e8);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
