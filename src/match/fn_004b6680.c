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

void FUN_004b6680(int param_1, char param_2, unsigned int param_3)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_00719540);
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(param_3) {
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
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
