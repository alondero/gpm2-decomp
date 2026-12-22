// MATCH: exact
// Oracle function at virtual address 0x004e5700.

extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2b2;
extern unsigned short _DAT_0069f61c;
int FUN_004e5330(int param_1);
int rand();

void FUN_004e5700(void)
{
    DAT_0069f2a6 = (unsigned char)((rand() * 10) / 0x7fff);
    _DAT_0069f61c = (unsigned short)((rand() * 10) / 0x7fff);
    DAT_0069f2b2 = (unsigned char)((rand() * 10) / 0x7fff);
    FUN_004e5330(0);
}
