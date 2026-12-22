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
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_00719540);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(variant) {
    case 1:
        strcat(local_20.text, &DAT_00719544);
        break;
    case 2:
        strcat(local_20.text, &DAT_00719548);
        break;
    case 3:
        strcat(local_20.text, &DAT_0071954c);
        break;
    case 4:
        strcat(local_20.text, &DAT_00719550);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__00719554);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
