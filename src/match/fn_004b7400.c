// MATCH: exact
// Oracle function at virtual address 0x004b7400.

extern unsigned char commentary_text;
extern unsigned char DAT_007196c0;
extern unsigned char DAT_007196c8;
extern unsigned char DAT_007196cc;
extern unsigned char DAT_007196d0;
extern unsigned char DAT_007196d4;
extern char s__wav__007196d8[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b7400(int param_1, char param_2, char param_3)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_007196c0);
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(param_3) {
    case 1:
        strcat(local_20.text, &DAT_007196c8);
        break;
    case 2:
        strcat(local_20.text, &DAT_007196cc);
        break;
    case 3:
        strcat(local_20.text, &DAT_007196d0);
        break;
    case 4:
        strcat(local_20.text, &DAT_007196d4);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__007196d8);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
