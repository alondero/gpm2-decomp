// MATCH: exact
// Oracle function at virtual address 0x004a8080.

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
extern unsigned int DAT_00717610;
extern char s_dumgame_pcx_00718bd0[];
int FUN_004076a0(void);
int FUN_00407920(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004a3cf0(void);
int FUN_004a80f0(void);
int FUN_004b3430(void);
int FUN_004b82a0(void);
int FUN_00538980(int param_1);

void FUN_004a8080(void)
{
    if (DAT_00717610 != 0) {
        FUN_004b3430();
        FUN_004076a0();
        FUN_00407920();
        FUN_00411d80(s_dumgame_pcx_00718bd0, 0x104);
        DAT_0066dc37 = 0;
        FUN_004a80f0();
        FUN_004b82a0();
        FUN_004a3cf0();
        if (DAT_0057b2ee != 0) {
            FUN_00538980(0);
        }
    }
}
