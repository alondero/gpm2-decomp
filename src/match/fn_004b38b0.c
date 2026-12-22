// MATCH: exact
// Oracle function at virtual address 0x004b38b0.

extern unsigned short DAT_007191f4;
int FUN_004b38f0(void);
int __stdcall mciSendCommandA(int, int, int, int);

void FUN_004b38b0(void)
{
    FUN_004b38f0();
    if (DAT_007191f4 != 0) {
        mciSendCommandA((unsigned int)DAT_007191f4, 0x804, 2, 0);
        DAT_007191f4 = 0;
    }
}
