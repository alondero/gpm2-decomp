// MATCH: exact
// Oracle function at virtual address 0x004b6d40.

extern unsigned char commentary_text;
extern char s__wav__00719608[];
extern char s_ftwoc_00719600[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b6d40(int param_1, char param_2)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, s_ftwoc_00719600);
    _itoa(param_1, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    strcat(local_20.text, s__wav__00719608);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
