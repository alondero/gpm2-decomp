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

void FUN_004b7640(int param_1, char param_2, char param_3)
{
    struct {
        char text[20];
        char number[12];
    } f;

    strcpy(f.text, &DAT_00719700);
    _itoa(param_1, f.number, 10);
    strcat(f.text, f.number);
    switch ((int)param_3) {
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
    if (param_2 == 0) {
        strcpy(&commentary_text, f.text);
    }
    else {
        strcat(&commentary_text, f.text);
    }
}
