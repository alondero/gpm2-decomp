// MATCH: exact
// Oracle function at virtual address 0x004bf170.

extern char DAT_005ca150;
extern unsigned char DAT_0069cf0c;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_0069edf2;
extern short DAT_006dc7e0;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1, int *param_2, int *param_3);
int rand();

void FUN_004bf170(void)
{
    int iVar1;
    int local_24;
    int local_20 [6];
    int local_8;

    local_8 = 0xc;
    local_20[0] = 3;
    local_20[1] = 4;
    local_20[2] = 5;
    local_20[3] = 0x14;
    local_20[4] = 0x15;
    FUN_004bbf50();
    for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
        if ((&DAT_0069eb3b)[DAT_006dc7e0 * 0xe78] == 0) {
            for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
                FUN_004bbff0((int)DAT_006dc7e0, local_20 + 5, &local_8);
                iVar1 = local_20[local_24];
                if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + iVar1] != 0xff) {
                    (&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + iVar1] =
                        (char)(*(int *)(&DAT_005ca150 + local_20[5] * 8) +
                        ((rand() * local_8) / 0x7fff));
                    *(unsigned int *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78 + iVar1 * 4) = 0;
                    (&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + iVar1] = DAT_0069cf0c + 1;
                    (&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + iVar1] = DAT_0069cf0c + 1;
                    (&DAT_0069edf2)[DAT_006dc7e0 * 0xe78 + iVar1] = 0;
                }
            }
        }
    }
}
