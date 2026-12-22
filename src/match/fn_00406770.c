// MATCH: exact
// Oracle function at virtual address 0x00406770.

extern int (*DAT_006be6f0)();
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_006e9330;
extern unsigned int DAT_006f734c;
extern unsigned char DAT_00713d00;
extern int DAT_00715088;
extern unsigned char DAT_0071508c;
int FUN_00405830(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004079d0(unsigned int param_1);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00406770(int param_1)
{
    int local_8;

    local_8 = 0;
    DAT_006e8ef0 = 0xb;
    if (((DAT_0071508c & 0x20) == 0x20) == 0) {
        FUN_00405830(DAT_006e8eec, DAT_006be744, DAT_006f734c >> 5, DAT_006e9330 >> 5, &DAT_00713d00);
    }
    DAT_006e8ef0 = 10;
    (*DAT_006be6f0)();
    for (; local_8 + 0 < DAT_00715088; local_8 = local_8 + 1) {
        FUN_00406830(local_8, 4);
    }
    FUN_004079d0(5);
    if ((param_1 & 4) == 0) {
        FUN_0044d670(0, 0, 0x280, 0x1cb);
    }
}
