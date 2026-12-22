// MATCH: exact
// Oracle function at virtual address 0x004b8150.

extern unsigned char commentary_text;
extern unsigned char DAT_00719848;
extern char s__wav__0071984c[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b8150(int param_1, char param_2)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, &DAT_00719848);
    --param_1;
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    strcat(local_20.text, s__wav__0071984c);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
