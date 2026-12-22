// MATCH: exact
// Oracle function at virtual address 0x004b7400.

extern unsigned char commentary_text;
extern unsigned char DAT_007196c0;
extern unsigned char DAT_007196c8;
extern unsigned char DAT_007196cc;
extern unsigned char DAT_007196d0;
extern unsigned char DAT_007196d4;
extern char s__wav__007196d8[];
int _itoa();
int strcat();
int strcpy();

void add_endd_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, &DAT_007196c0);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch(variant) {
    case 1:
        strcat(the_text, &DAT_007196c8);
        break;
    case 2:
        strcat(the_text, &DAT_007196cc);
        break;
    case 3:
        strcat(the_text, &DAT_007196d0);
        break;
    case 4:
        strcat(the_text, &DAT_007196d4);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__007196d8);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
