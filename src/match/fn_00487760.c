// MATCH: exact
// Oracle function at virtual address 0x00487760.

extern unsigned int DAT_00638cf4;
extern unsigned short DAT_0066e508;
extern unsigned int DAT_00695f00;
extern unsigned int _DAT_0066d3b8;
int FUN_00407920(void);
int FUN_00481250(void);
int FUN_004823f0(unsigned int param_1, int param_2);

void FUN_00487760(void)
{
    _DAT_0066d3b8 = 0;
    if (DAT_00638cf4 == 0) {
        if ((DAT_0066e508 & 0x100) != 0) {
            DAT_00638cf4 = 1;
        }
        else {
            DAT_00638cf4 = 0;
        }
    }
    DAT_0066e508 = DAT_0066e508 & 0xfeff;
    FUN_00407920();
    if (DAT_00695f00 == FUN_00481250) {
        FUN_004823f0(0, 1);
    }
}
