// MATCH: exact
// Oracle function at virtual address 0x0044b5f0.

extern int DAT_006973dc;
extern int DAT_0069c994;
extern int DAT_006be744;
extern int DAT_006e5724;
int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int FUN_00446c30(int param_1, int param_2, int param_3, int param_4, unsigned int param_5, int param_6, int param_7);

void FUN_0044b5f0(void)
{
    int local_8;

    local_8 = 0;
    FUN_0040bd30(99);
    FUN_00411340(0);
    for (; local_8 < DAT_006973dc; local_8 = local_8 + 1) {
        FUN_00446c30((&DAT_006e5724)[(local_8 + 5) * 0x10], local_8 * 0x1e + DAT_006be744 + 0x20, 5,
            (&DAT_0069c994)[0] == local_8, 0x3a9a, local_8, 0);
    }
}
