// MATCH: exact
// Oracle function at virtual address 0x004cbca0.

extern char DAT_0069eb30;
extern short DAT_006adb1c;
extern char DAT_006b3940;
extern char DAT_006e9328;
int FUN_004075d0(void);
int FUN_0041fa00(void);
int rand();
int strcpy();

void FUN_004cbca0(int param_1, int param_2)
{
    int pointer;

    DAT_006e9328 = (unsigned char)param_2;
    FUN_0041fa00();
    pointer = (int)&DAT_0069eb30 + param_1 * 0xe78 + (param_2 - 4) * 0x34 + 0x3b4;
    *(char *)pointer = 0x20;
    *(char *)(pointer + 6) = 1;
    *(int *)(pointer + 2) = 25000;
    *(int *)(pointer + 8) = 500;
    *(int *)(pointer + 0xc) = 5000;
    *(char *)(pointer + 0x10) = ((rand() * 10) / 0x7fff) +
        ((rand() * 10) / 0x7fff) + 0x14;
    *(char *)(pointer + 0x11) = (char)((rand() * 5) / 0x7fff);
    FUN_004075d0();
    strcpy((char *)(pointer + 0x12), &DAT_006b3940 + (int)(short)DAT_006adb1c * 0x14);
}
