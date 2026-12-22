// MATCH: exact
// Oracle function at virtual address 0x004b77b0.

extern unsigned char commentary_text;
extern unsigned char DAT_00719728;
extern unsigned char DAT_00719730;
extern unsigned char DAT_00719734;
extern char s__wav__00719738[];
int _itoa();
int strcat();
int strcpy();

void add_seas_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, &DAT_00719728);
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch ((int)variant) {
    case 1:
        strcat(the_text, &DAT_00719730);
        break;
    case 2:
        strcat(the_text, &DAT_00719734);
        break;
    default:
        break;
    }
    strcat(the_text, s__wav__00719738);
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
