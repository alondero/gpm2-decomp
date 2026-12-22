// MATCH: exact
// Oracle function at virtual address 0x004b7640.

extern unsigned char commentary_text;
extern unsigned char DAT_00719700;
extern unsigned char DAT_00719708;
extern unsigned char DAT_0071970c;
extern char s__wav__00719710[];
int _itoa();
int strcat();
int strcpy();

void add_qual_sound(int number_2, char append, char variant)
{
    struct {
        char text[20];
        char number[12];
    } f;

    strcpy(f.text, &DAT_00719700);
    _itoa(number_2, f.number, 10);
    strcat(f.text, f.number);
    switch ((int)variant) {
    case 1:
        strcat(f.text, &DAT_00719708);
        break;
    case 2:
        strcat(f.text, &DAT_0071970c);
        break;
    default:
        break;
    }
    strcat(f.text, s__wav__00719710);
    if (append == 0) {
        strcpy(&commentary_text, f.text);
    }
    else {
        strcat(&commentary_text, f.text);
    }
}
