// MATCH: exact
// Oracle function at virtual address 0x00448770.

typedef int code();

extern unsigned char DAT_00647457;
extern unsigned int DAT_00697434;
extern unsigned char DAT_00715080;
extern char s_dumgame_pcx_00717350[];
int FUN_00406e20(unsigned char param_1);
int FUN_00407550(void);
int FUN_0040b0a0(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_0042bf40(void);
int FUN_00448530(void);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_004875a0(void);
int FUN_004a2100(code *param_1);

void FUN_00448770(void)
{
    if (DAT_00697434 == 1) {
        FUN_00406e20(0);
        FUN_004875a0();
        DAT_00647457 = 0;
        FUN_00482840(0xffff, 1);
    }
    else {
        if (DAT_00697434 == 3) {
            FUN_004a2100(FUN_00407550);
            FUN_00411d80(s_dumgame_pcx_00717350, 0x104);
            FUN_0042bf40();
        }
        FUN_00406e20(4);
        DAT_00715080 = 0xff;
        FUN_0040b0a0();
        FUN_00448530();
    }
}
