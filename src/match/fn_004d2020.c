// MATCH: exact
// Oracle function at virtual address 0x004d2020.

extern unsigned char DAT_0069f16c[];
extern int DAT_005c9570[][0x1a];

void FUN_004d2020(void)
{
    int ii;
    int jj;

    for (ii = 0; ii < 0x13; ii++) {
        for (jj = 0; jj < 0x10; jj++) {
            if ((unsigned char)DAT_0069f16c[(ii << 4) + jj] != DAT_005c9570[ii][jj]) {
            }
        }
    }
}
