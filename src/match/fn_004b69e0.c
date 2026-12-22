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
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, s_fover_007195a0);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(variant) {
    case 1:
        strcat(local_20.text, &DAT_007195a8);
        break;
    case 2:
        strcat(local_20.text, &DAT_007195ac);
        break;
    case 3:
        strcat(local_20.text, &DAT_007195b0);
        break;
    case 4:
        strcat(local_20.text, &DAT_007195b4);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__007195b8);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
