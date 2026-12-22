// MATCH: exact
// Oracle function at virtual address 0x004b71c0.

extern unsigned char commentary_text;
extern unsigned char DAT_00719688;
extern unsigned char DAT_0071968c;
extern unsigned char DAT_00719690;
extern unsigned char DAT_00719694;
extern char s__wav__00719698[];
extern char s_early_00719680[];
int _itoa();
int strcat();
int strcpy();

void add_early_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, s_early_00719680);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch(variant) {
    case 1:
        strcat(the_text, &DAT_00719688);
        break;
    case 2:
        strcat(the_text, &DAT_0071968c);
        break;
    case 3:
        strcat(the_text, &DAT_00719690);
        break;
    case 4:
        strcat(the_text, &DAT_00719694);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__00719698);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
