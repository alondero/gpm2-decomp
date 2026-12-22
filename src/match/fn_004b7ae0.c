// MATCH: exact
// Oracle function at virtual address 0x004b7ae0.

extern unsigned char commentary_text;
extern unsigned char DAT_00719780;
extern unsigned char DAT_00719788;
extern unsigned char DAT_0071978c;
extern unsigned char DAT_00719790;
extern unsigned char DAT_00719794;
extern char s__wav__00719798[];
int _itoa();
int strcat();
int strcpy();

void add_rend_sound(int number_2, char append, char variant)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_00719780);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(variant) {
    case 1:
        strcat(local_20.text, &DAT_00719788);
        break;
    case 2:
        strcat(local_20.text, &DAT_0071978c);
        break;
    case 3:
        strcat(local_20.text, &DAT_00719790);
        break;
    case 4:
        strcat(local_20.text, &DAT_00719794);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__00719798);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
