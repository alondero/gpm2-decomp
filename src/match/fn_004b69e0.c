// MATCH: exact
// Oracle function at virtual address 0x004b69e0.

extern unsigned char commentary_text;
extern unsigned char DAT_007195a8;
extern unsigned char DAT_007195ac;
extern unsigned char DAT_007195b0;
extern unsigned char DAT_007195b4;
extern char s__wav__007195b8[];
extern char s_fover_007195a0[];
int _itoa();
int strcat();
int strcpy();

void add_fover_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, s_fover_007195a0);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch(variant) {
    case 1:
        strcat(the_text, &DAT_007195a8);
        break;
    case 2:
        strcat(the_text, &DAT_007195ac);
        break;
    case 3:
        strcat(the_text, &DAT_007195b0);
        break;
    case 4:
        strcat(the_text, &DAT_007195b4);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__007195b8);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
