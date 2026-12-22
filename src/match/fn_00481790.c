// MATCH: exact
// Oracle function at virtual address 0x00481790.

extern int DAT_00638ba8;
extern unsigned char DAT_006510e0;
int FUN_004816f0(void);
int FUN_00481710(int param_1);
int FUN_005131c0(int param_1, unsigned int param_2, unsigned int param_3);
int FUN_005166c0(void);

void FUN_00481790(void)
{
    if (FUN_004816f0() != 0) {
        FUN_005131c0((int)*(short *)((unsigned int)(&DAT_006510e0)[0] * 0x606 - -0x24 + DAT_00638ba8),
            *(unsigned char *)((unsigned int)DAT_006510e0 * 0x606 - -0x26 + DAT_00638ba8), 1);
        FUN_00481710(0);
    }
    else {
        FUN_005166c0();
    }
}
