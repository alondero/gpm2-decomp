// MATCH: exact
// Oracle function at virtual address 0x00481050.

extern unsigned int DAT_005caf60;
extern unsigned short DAT_0066e508;
extern unsigned short DAT_006b4754;
extern unsigned int DAT_007191ec;
int FUN_004810e0(void);

void FUN_00481050(void)
{
    if (!(((((int)DAT_005caf60 >= 0x27) && ((int)DAT_005caf60 <= 0x2e)) || (DAT_007191ec != 0)) && ((DAT_006b4754 & 0x100) != 0))) {
        if ((DAT_0066e508 & 8) != 0) {
        }
        else {
            FUN_004810e0();
        }
    }
    else {
        if ((((int)DAT_005caf60 >= 0x27) && ((int)DAT_005caf60 <= 0x2e))) {
            FUN_004810e0();
        }
    }
}
