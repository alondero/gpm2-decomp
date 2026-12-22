// MATCH: exact
// Oracle function at virtual address 0x00424d10.

extern short DAT_00645d02;
extern int DAT_006b7420;
int FUN_00406e20(unsigned char param_1);
int FUN_00413200(void);
int FUN_0041b090(void);
int FUN_004c3df0(void);

void FUN_00424d10(void)
{
    FUN_00406e20(4);
    if (DAT_00645d02 == 10) {
        FUN_004c3df0();
    }
    else {
        switch (DAT_006b7420) {
        case 8:
            FUN_00413200();
            break;
        default:
            FUN_0041b090();
            break;
        }
    }
}
