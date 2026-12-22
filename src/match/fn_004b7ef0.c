// MATCH: exact
// Oracle function at virtual address 0x004b7ef0.

extern unsigned char commentary_text;
extern unsigned char DAT_007197f0;
extern unsigned char DAT_007197f4;
extern unsigned char DAT_007197f8;
extern unsigned char DAT_007197fc;
extern unsigned char DAT_00719800;
extern unsigned char DAT_00719804;
extern unsigned char DAT_00719808;
extern unsigned char DAT_0071980c;
extern unsigned char DAT_00719810;
extern unsigned char DAT_00719814;
extern unsigned char DAT_00719818;
extern unsigned char DAT_0071981c;
extern unsigned char DAT_00719820;
extern unsigned char DAT_00719824;
extern unsigned char DAT_00719828;
extern unsigned char DAT_0071982c;
extern unsigned char DAT_00719830;
extern char s__wav__0071983c[];
extern char s_ceuro_00719834[];
int strcat();
int strcpy();

void add_number_word(unsigned int number, char param_2)
{
    char text [20];

    strcpy(text, &DAT_007197f0);
    switch(number) {
    case 0:
        strcat(text, &DAT_007197f4);
        break;
    case 1:
        strcat(text, &DAT_007197f8);
        break;
    case 2:
        strcat(text, &DAT_007197fc);
        break;
    case 3:
        strcat(text, &DAT_00719800);
        break;
    case 4:
        strcat(text, &DAT_00719804);
        break;
    case 5:
        strcat(text, &DAT_00719808);
        break;
    case 6:
        strcat(text, &DAT_0071980c);
        break;
    case 7:
        strcat(text, &DAT_00719810);
        break;
    case 8:
        strcat(text, &DAT_00719814);
        break;
    case 9:
        strcat(text, &DAT_00719818);
        break;
    case 10:
        strcat(text, &DAT_0071981c);
        break;
    case 0xb:
        strcat(text, &DAT_00719820);
        break;
    case 0xc:
        strcat(text, &DAT_00719824);
        break;
    case 0xd:
        strcat(text, &DAT_00719828);
        break;
    case 0xe:
        strcat(text, &DAT_0071982c);
        break;
    case 0x14:
        strcat(text, &DAT_00719830);
        break;
    default:
        strcat(text, s_ceuro_00719834);
        break;
    }
    strcat(text, s__wav__0071983c);
    if (param_2 == 0) {
        strcpy(&commentary_text, text);
    }
    else {
        strcat(&commentary_text, text);
    }
}
