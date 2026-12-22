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

void FUN_004b7ef0(unsigned int param_1, char param_2)
{
    char local_18 [20];

    strcpy(local_18, &DAT_007197f0);
    switch(param_1) {
    case 0:
        strcat(local_18, &DAT_007197f4);
        break;
    case 1:
        strcat(local_18, &DAT_007197f8);
        break;
    case 2:
        strcat(local_18, &DAT_007197fc);
        break;
    case 3:
        strcat(local_18, &DAT_00719800);
        break;
    case 4:
        strcat(local_18, &DAT_00719804);
        break;
    case 5:
        strcat(local_18, &DAT_00719808);
        break;
    case 6:
        strcat(local_18, &DAT_0071980c);
        break;
    case 7:
        strcat(local_18, &DAT_00719810);
        break;
    case 8:
        strcat(local_18, &DAT_00719814);
        break;
    case 9:
        strcat(local_18, &DAT_00719818);
        break;
    case 10:
        strcat(local_18, &DAT_0071981c);
        break;
    case 0xb:
        strcat(local_18, &DAT_00719820);
        break;
    case 0xc:
        strcat(local_18, &DAT_00719824);
        break;
    case 0xd:
        strcat(local_18, &DAT_00719828);
        break;
    case 0xe:
        strcat(local_18, &DAT_0071982c);
        break;
    case 0x14:
        strcat(local_18, &DAT_00719830);
        break;
    default:
        strcat(local_18, s_ceuro_00719834);
        break;
    }
    strcat(local_18, s__wav__0071983c);
    if (param_2 == 0) {
        strcpy(&commentary_text, local_18);
    }
    else {
        strcat(&commentary_text, local_18);
    }
}
