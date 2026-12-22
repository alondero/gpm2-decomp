// MATCH: exact
// Oracle function at virtual address 0x004b7e50.

extern unsigned char commentary_text;
extern unsigned char DAT_0061b260;
extern unsigned char DAT_007197e0;
extern char s__wav__007197e4[];
int _itoa();
int strcat();
int strcpy();

void add_pos_sound(int number_2, char append)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    ++number_2;
    if (0x10 < number_2) {
        DAT_0061b260 = 1;
    }
    strcpy(local_20.text, &DAT_007197e0);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    strcat(local_20.text, s__wav__007197e4);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
