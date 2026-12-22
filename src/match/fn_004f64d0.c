// MATCH: exact
// Oracle function at virtual address 0x004f64d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645d00;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern unsigned char DAT_0066dc37;
extern unsigned int DAT_00715078;
int FUN_004f6460(void);
int FUN_004f6650(void);

void FUN_004f64d0(void)
{
    int iVar1;
    int local_c;
    int iVar2;

    switch (DAT_00715078) {
    case 0x25:
        if (DAT_00645fe0 != 0) {
            DAT_00645fe2 = DAT_00645d00;
        }
        DAT_00645fe0 = 0;
        iVar1 = (int)DAT_00645fe2;
        local_c = iVar1;
        do {
            iVar1 = iVar1 + 1;
            if (iVar1 >= 39) {
                iVar1 = 0;
            }
            if (*(unsigned char *)(iVar1 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) {
                break;
            }
        } while (local_c != iVar1);
        FUN_004f6460();
        FUN_004f6650();
        break;
    case 0x27:
        if (DAT_00645fe0 != 0) {
            DAT_00645fe2 = DAT_00645d00;
        }
        DAT_00645fe0 = 0;
        iVar1 = (int)DAT_00645fe2;
        local_c = iVar1;
        do {
            iVar2 = iVar1;
            iVar1 = iVar1 - 1;
            if (iVar2 <= 0) {
                iVar1 = 0x26;
            }
            if (*(unsigned char *)(iVar1 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) {
                break;
            }
        } while (local_c != iVar1);
        FUN_004f6460();
        FUN_004f6650();
        break;
    }
}
