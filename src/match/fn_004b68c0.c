// MATCH: exact
// Oracle function at virtual address 0x004b68c0.

extern unsigned char commentary_text;
extern unsigned char DAT_00719580;
extern unsigned char DAT_00719584;
extern unsigned char DAT_00719588;
extern unsigned char DAT_0071958c;
extern unsigned char DAT_00719590;
extern char s__wav__00719594[];
int _itoa();
int strcat();
int strcpy();

void add_pit_sound(int number_2, char append, char variant)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_00719580);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(variant) {
    case 1:
        strcat(local_20.text, &DAT_00719584);
        break;
    case 2:
        strcat(local_20.text, &DAT_00719588);
        break;
    case 3:
        strcat(local_20.text, &DAT_0071958c);
        break;
    case 4:
        strcat(local_20.text, &DAT_00719590);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__00719594);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
