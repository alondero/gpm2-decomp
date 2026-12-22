// MATCH: exact
// Oracle function at virtual address 0x004b7db0.

extern unsigned char commentary_text;
extern unsigned char DAT_0061b260;
extern unsigned char DAT_007197d0;
extern char s__wav__007197d4[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b7db0(int param_1, char param_2)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    ++param_1;
    if (0x10 < param_1) {
        DAT_0061b260 = 1;
    }
    strcpy(local_20.text, &DAT_007197d0);
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    strcat(local_20.text, s__wav__007197d4);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
