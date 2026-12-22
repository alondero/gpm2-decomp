// MATCH: exact
// Oracle function at virtual address 0x004b6600.

extern unsigned char commentary_text;
extern char s__wav__00719538[];
int _itoa();
int strcat();
int strcpy();

void FUN_004b6600(int param_1, char param_2)
{
    char local_10 [20];
    char local_24 [12];

    _itoa(param_1, local_24, 10);
    strcpy(local_10, local_24);
    strcat(local_10, s__wav__00719538);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_10);
    }
    else {
        strcat(&commentary_text, local_10);
    }
}
