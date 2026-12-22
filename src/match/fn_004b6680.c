// MATCH: exact
// Oracle function at virtual address 0x004b6680.

extern unsigned char commentary_text;
extern unsigned char DAT_00719540;
extern unsigned char DAT_00719544;
extern unsigned char DAT_00719548;
extern unsigned char DAT_0071954c;
extern unsigned char DAT_00719550;
extern char s__wav__00719554[];
int _itoa();
int strcat();
int strcpy();

void add_lap_sound(int number_2, char append, unsigned int variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, &DAT_00719540);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch(variant) {
    case 1:
        strcat(the_text, &DAT_00719544);
        break;
    case 2:
        strcat(the_text, &DAT_00719548);
        break;
    case 3:
        strcat(the_text, &DAT_0071954c);
        break;
    case 4:
        strcat(the_text, &DAT_00719550);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__00719554);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
