// MATCH: exact
// Oracle function at virtual address 0x004d6e60.

extern unsigned int DAT_005c9490;
extern unsigned char DAT_005c94a8;
extern unsigned int _DAT_00719f20;
int FUN_004d6340(void);
int FUN_004d64d0(int param_1, unsigned char param_2);

void __stdcall FUN_004d6e60(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004d64d0(DAT_005c9490, 1);
    _DAT_00719f20 = 1 - _DAT_00719f20;
    *(int *)(&DAT_005c94a8 + DAT_005c9490 * 0xc) = *(int *)(&DAT_005c94a8 + DAT_005c9490 * 0xc) - 1;
    FUN_004d6340(1);
    if (*(int *)(&DAT_005c94a8 + DAT_005c9490 * 0xc) == 0) {
        *(unsigned int *)(&DAT_005c94a8 + DAT_005c9490 * 0xc) = 100;
    }
}
