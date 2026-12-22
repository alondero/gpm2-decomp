// MATCH: exact
// Oracle function at virtual address 0x0042b030.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069ef14;

void FUN_0042b030(unsigned int param_1, int *param_2, int *param_3)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if ((&DAT_0069eb3b)[local_c * 0xe78] != 2) {
            for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
                if (((&DAT_0069ef14)[(local_8 + 4) * 0x34 + local_c * 0xe78] != 0) &&
                    ((unsigned char)(&DAT_0069eee4)[(local_8 + 4) * 0x34 + local_c * 0xe78] == param_1)) {
                    *param_2 = local_c;
                    *param_3 = local_8;
                }
            }
        }
    }
    *param_2 = -1;
    *param_3 = -1;
}
