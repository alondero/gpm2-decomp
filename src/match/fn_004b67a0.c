// MATCH: exact
// Oracle function at virtual address 0x004b67a0.

extern unsigned char commentary_text;
extern unsigned char DAT_00719568;
extern unsigned char DAT_0071956c;
extern unsigned char DAT_00719570;
extern unsigned char DAT_00719574;
extern char s__wav__00719578[];
extern char s_fpits_00719560[];
int _itoa();
int strcat();
int strcpy();

void add_fpits_sound(int number_2, char append, char variant)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, s_fpits_00719560);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(variant) {
    case 1:
        strcat(local_20.text, &DAT_00719568);
        break;
    case 2:
        strcat(local_20.text, &DAT_0071956c);
        break;
    case 3:
        strcat(local_20.text, &DAT_00719570);
        break;
    case 4:
        strcat(local_20.text, &DAT_00719574);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__00719578);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
