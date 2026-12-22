// MATCH: exact
// Oracle function at virtual address 0x004b71c0.

extern unsigned char commentary_text;
extern unsigned char DAT_00719688;
extern unsigned char DAT_0071968c;
extern unsigned char DAT_00719690;
extern unsigned char DAT_00719694;
extern char s__wav__00719698[];
extern char s_early_00719680[];
int _itoa();
int strcat();
int strcpy();

void add_early_sound(int number_2, char append, char variant)
{
    struct {
        char text[20];
        char number[12];
    } local_20;

    strcpy(local_20.text, s_early_00719680);
    _itoa(number_2, local_20.number, 10);
    strcat(local_20.text, local_20.number);
    switch(variant) {
    case 1:
        strcat(local_20.text, &DAT_00719688);
        break;
    case 2:
        strcat(local_20.text, &DAT_0071968c);
        break;
    case 3:
        strcat(local_20.text, &DAT_00719690);
        break;
    case 4:
        strcat(local_20.text, &DAT_00719694);
        break;
    default:
        break;
    }
    strcat(local_20.text, s__wav__00719698);
    if (append == 0) {
        strcpy(&commentary_text, local_20.text);
    }
    else {
        strcat(&commentary_text, local_20.text);
    }
}
