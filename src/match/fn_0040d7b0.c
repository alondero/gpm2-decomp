// MATCH: exact
// Oracle function at virtual address 0x0040d7b0.

extern unsigned char DAT_0069f98a;
extern unsigned short DAT_006dc7e0;
int FUN_0040d760(void);

void FUN_0040d7b0(void)
{
    int local_8;

    DAT_006dc7e0 = 0;
    FUN_0040d760();
    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        (&DAT_0069f98a)[local_8 * 0xe78] = 0;
    }
}
