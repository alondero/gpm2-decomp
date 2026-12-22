// MATCH: exact
// Oracle function at virtual address 0x00537960.

extern short DAT_0054ccb0[];
extern short DAT_0054ccc4[];
extern short DAT_0054ccc8[];
extern short DAT_0054ccf0[];
extern short DAT_0054ccf2[];
extern short DAT_0054ccf4[];

void FUN_00537960()
{
    int i;

    for (i = 0; i < 4; i++) {
        *(unsigned char *)&DAT_0054ccb0[i * 35] = 0;
        *(int *)&DAT_0054ccc4[i * 35] = 0;
        *(unsigned char *)&DAT_0054ccc8[i * 35] = 0;
        *(unsigned char *)&DAT_0054ccf0[i * 35] = 0;
        DAT_0054ccf2[i * 35] = 0;
        DAT_0054ccf4[i * 35] = 0;
    }
}
