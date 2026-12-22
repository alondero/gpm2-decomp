// MATCH: exact
// Oracle function at virtual address 0x004b6e60.

extern unsigned char commentary_text;
extern char s__wav__00719628[];
extern char s_fcheq_00719620[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b6e60(int param_1, char param_2)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, s_fcheq_00719620);
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    strcat(local_20.text, s__wav__00719628);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
