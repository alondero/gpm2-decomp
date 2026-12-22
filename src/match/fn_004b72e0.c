// MATCH: exact
// Oracle function at virtual address 0x004b72e0.

extern unsigned char commentary_text;
extern unsigned char DAT_007196a0;
extern unsigned char DAT_007196a8;
extern unsigned char DAT_007196ac;
extern unsigned char DAT_007196b0;
extern unsigned char DAT_007196b4;
extern char s__wav__007196b8[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b72e0(int param_1, char param_2, char param_3)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_007196a0);
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(param_3) {
    case 1:
        strcat(local_20.text, &DAT_007196a8);
        break;
    case 2:
        strcat(local_20.text, &DAT_007196ac);
        break;
    case 3:
        strcat(local_20.text, &DAT_007196b0);
        break;
    case 4:
        strcat(local_20.text, &DAT_007196b4);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__007196b8);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
