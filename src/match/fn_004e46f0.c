// MATCH: exact
// Oracle function at virtual address 0x004e46f0.

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450ad0(void);
int FUN_004d71a0(void);

void FUN_004e46f0(void)
{
    int iVar1;

    switch(DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_004d71a0();
        break;
    case 2:
        do {
            DAT_0069c994 = DAT_0069c994 + 1;
            if (DAT_0069c994 == 0xd) {
                DAT_0069c994 = 0;
            }
        } while ((&DAT_0069eb3b)[DAT_0069c994 * 0xe78] == 2);
        FUN_0044ead0(0);
        break;
    case 3:
        do {
            iVar1 = DAT_0069c994;
            DAT_0069c994 = DAT_0069c994 - 1;
            if (iVar1 == 0) {
                DAT_0069c994 = 0xc;
            }
        } while ((&DAT_0069eb3b)[DAT_0069c994 * 0xe78] == 2);
        FUN_0044ead0(0);
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
