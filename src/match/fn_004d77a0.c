// MATCH: exact
// Oracle function at virtual address 0x004d77a0.

extern char DAT_005beb90;
extern char DAT_005beb92;
extern char DAT_005beb9a;
extern char DAT_005c80e0;
extern unsigned char DAT_0069ed20;
extern short DAT_006dc7e0;
int FUN_004de6b0(int param_1);

void FUN_004d77a0(void)
{
    int local_c;
    int local_8;

    for (local_c = 0; *(short *)(&DAT_005c80e0 + (&DAT_006dc7e0)[0] * 2) > local_c; local_c = local_c + 1) {
        if (((*(short *)(&DAT_005beb90 + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) == 4) &&
            (*(int *)(&DAT_005beb92 + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) == 0)) &&
            ((&DAT_0069ed20)
            [DAT_006dc7e0 * 0xe78 + *(int *)(&DAT_005beb9a + local_c * 0x2a + DAT_006dc7e0 * 0xb7c)] !=
            0xff)) {
            for (local_8 = 0; local_8 < 0x16; local_8 = local_8 + 1) {
                if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + local_8] == 0xff) {
                    *(int *)(&DAT_005beb9a + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) = local_8;
                    return;
                }
            }
            *(unsigned short *)(&DAT_005beb90 + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) = 0xffff;
        }
    }
    FUN_004de6b0((int)DAT_006dc7e0);
}
