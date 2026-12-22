// MATCH: exact
// Oracle function at virtual address 0x004b38f0.

extern unsigned int DAT_0061b23c;
extern unsigned short DAT_007191f4;
int __stdcall mciSendCommandA(int, int, int, int);

void FUN_004b38f0(void)
{
    if (DAT_007191f4 != 0) {
        mciSendCommandA((unsigned int)DAT_007191f4, 0x808, 2, 0);
    }
    DAT_0061b23c = 0;
}
