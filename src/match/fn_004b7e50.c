// MATCH: exact
// Oracle function at virtual address 0x004b7e50.

extern unsigned char commentary_text;
extern unsigned char DAT_0061b260;
extern unsigned char DAT_007197e0;
extern char s__wav__007197e4[];
int _itoa();
int strcat();
int strcpy();

void add_pos_sound(int number_2, char append)
{
    char the_number[12];
    char the_text[20];

    ++number_2;
    if (0x10 < number_2) {
        DAT_0061b260 = 1;
    }
    strcpy(the_text, &DAT_007197e0);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    strcat(the_text, s__wav__007197e4);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
