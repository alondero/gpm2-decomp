// MATCH: exact
// Oracle function at virtual address 0x004f36f0.

extern unsigned int DAT_005b0220;
extern unsigned char DAT_006dd500;
extern int panel_control;
extern unsigned char DAT_0071b2f8;
extern unsigned char DAT_0071b2fc;
extern unsigned char DAT_0071b300;
int FUN_00406830(int param_1, int param_2);
int FUN_00406e20(int param_1);
int FUN_004f3660(unsigned int param_1);
int FUN_004f38d0(void);
int FUN_004f3d40(void);
int FUN_004f4190(void);
int FUN_004f4600(void);
int atoi();
int sprintf();

void FUN_004f36f0(void)
{
    int iVar1;

    switch(panel_control) {
    case 0:
        FUN_00406e20(0);
        break;
    case 1:
        switch(DAT_005b0220) {
        case 1:
            FUN_004f38d0();
            break;
        case 2:
            FUN_004f3d40();
            break;
        case 3:
            FUN_004f4190();
            break;
        case 4:
            FUN_004f4600();
            break;
        }
        break;
    case 2:
        iVar1 = atoi(&DAT_006dd500 + 0xc8);
        if (iVar1 < 100) {
            sprintf(&DAT_006dd500 + 0xc8, &DAT_0071b2f8, iVar1 + 1);
            FUN_00406830(4, 0);
            FUN_004f3660(1);
        }
        break;
    case 3:
        iVar1 = atoi(&DAT_006dd500 + 0xc8);
        if (1 < iVar1) {
            sprintf(&DAT_006dd500 + 0xc8, &DAT_0071b2fc, iVar1 - 1);
            FUN_00406830(4, 0);
            FUN_004f3660(1);
        }
        break;
    case 4:
        iVar1 = atoi(&DAT_006dd500 + 0xc8);
        iVar1 = (iVar1 < 100 ? iVar1 : 100) > 1 ? (iVar1 < 100 ? iVar1 : 100) : 1;
        sprintf(&DAT_006dd500 + 0xc8, &DAT_0071b300, iVar1);
        FUN_00406830(4, 0);
        FUN_004f3660(1);
        break;
    }
}
