// MATCH: exact
// Oracle function at virtual address 0x004b6dd0.

extern unsigned char commentary_text;
extern char s__wav__00719618[];
extern char s_ftens_00719610[];
int _itoa();
int strcat();
int strcpy();

void add_ftens_sound(int number_2, char append)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, s_ftens_00719610);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    strcat(local_20.text, s__wav__00719618);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
