// MATCH: exact
// Oracle function at virtual address 0x004b6c20.

extern unsigned char commentary_text;
extern unsigned char DAT_007195e8;
extern unsigned char DAT_007195ec;
extern unsigned char DAT_007195f0;
extern unsigned char DAT_007195f4;
extern char s__wav__007195f8[];
extern char s_ftyre_007195e0[];
int _itoa();
int strcat();
int strcpy();

void add_ftyre_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, s_ftyre_007195e0);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch(variant) {
    case 1:
        strcat(the_text, &DAT_007195e8);
        break;
    case 2:
        strcat(the_text, &DAT_007195ec);
        break;
    case 3:
        strcat(the_text, &DAT_007195f0);
        break;
    case 4:
        strcat(the_text, &DAT_007195f4);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__007195f8);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
