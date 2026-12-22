// MATCH: exact
// Oracle function at virtual address 0x0044f7b0.

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f70;
extern char DAT_00692f9c;
extern int (*DAT_00695f04)();
extern int DAT_006973c0;
extern unsigned int DAT_00715078;
extern int DAT_0071760c;
extern int DAT_00717610;
extern unsigned int DAT_00717618;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_0044fd80(int param_1);

void FUN_0044f7b0(void)
{
    int iVar2;
    int iVar1;

    iVar2 = FUN_0044fce0();
    if ((DAT_00717610 < (DAT_0071760c + 0)) && (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)) {
        if (((iVar2 + 0) < DAT_0071760c) && (*(int *)(&DAT_00692f70 + iVar2 * 0x40) != 10)) {
            iVar1 = FUN_0044fd80(iVar2 + 1);
            if (((iVar1 != 9999) && (DAT_0071760c > (iVar1 + 0))) &&
                (100 < *(int *)(&DAT_00692f9c + iVar1 * 0x40))) {
            }
        }
        if ((iVar2 + 0) != DAT_00717610) {
            DAT_006973c0 = 3;
            (*DAT_00695f04)();
            DAT_00717610 = 9999;
            return;
        }
    }
    if ((DAT_0071760c + 0) < DAT_00717610) {
        if (((iVar2 + 0) < DAT_0071760c) && (*(int *)(&DAT_00692f70 + iVar2 * 0x40) != 10)) {
            iVar1 = FUN_0044fd80(iVar2 + 1);
            if (((iVar1 != 9999) && (DAT_0071760c > (iVar1 + 0))) &&
                (100 < *(int *)(&DAT_00692f9c + iVar1 * 0x40))) {
            }
        }
        if (((iVar2 + 0 < DAT_0071760c) && ((DAT_00690a00 & 0x10) != 0)) &&
            (*(int *)(&DAT_00692f70 + iVar2 * 0x40) == 10)) {
            if ((DAT_006973c0 == 3) || (DAT_006973c0 == 0)) {
                DAT_006973c0 = 1;
            }
            else {
                DAT_006973c0 = 2;
            }
            DAT_00717610 = iVar2;
            (*DAT_00695f04)();
            return;
        }
    }
    if ((DAT_00715078 != 0) || (DAT_00717610 == 9999)) {
    }
    else {
        if (iVar2 + 0 == DAT_00717610) {
            if (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 9) {
                DAT_00690a00 |= 2;
                DAT_00690a00 &= 0xfe;
                (*DAT_00695f04)();
            }
            else if (DAT_00717618 != 0x40) {
                DAT_00717618 = 0x40;
                FUN_0044eb90(DAT_00717610, DAT_00717618);
            }
        }
        else if (DAT_00717618 != 0) {
            DAT_00717618 = 0;
            FUN_0044eb90(DAT_00717610, DAT_00717618);
        }
    }
}
