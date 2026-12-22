// MATCH: exact
// Oracle function at virtual address 0x004b7010.

extern unsigned char commentary_text;
extern unsigned char DAT_00719650;
extern unsigned char DAT_00719658;
extern unsigned char DAT_0071965c;
extern unsigned char DAT_00719660;
extern unsigned char DAT_00719664;
extern char s__wav__00719668[];
int _itoa();
int strcat();
int strcpy();

void add_reti_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, &DAT_00719650);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch(variant) {
    case 1:
        strcat(the_text, &DAT_00719658);
        break;
    case 2:
        strcat(the_text, &DAT_0071965c);
        break;
    case 3:
        strcat(the_text, &DAT_00719660);
        break;
    case 4:
        strcat(the_text, &DAT_00719664);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__00719668);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
