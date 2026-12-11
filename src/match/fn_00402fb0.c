// MATCH: exact
// Oracle function at virtual address 0x00402fb0. Workflow: docs/MATCHING.md

extern int DAT_006dd4f4;
extern char DAT_006e8f00[];
void FUN_00402f30();

void FUN_00402fb0(void)
{
    int pp;
    int jj;
    int ii;

    pp = DAT_006dd4f4;
    for (ii = 0xa; ii < 0xf6; ii++) {
        for (jj = 0; jj < 0x27e; jj++) {
            *(char *)pp = (char)ii;
            pp++;
        }
        pp += 2;
    }
    for (ii = 0xa; ii < 0xe8; ii++) {
        for (jj = 0; jj < 0x27e; jj++) {
            *(char *)pp = (char)ii;
            pp++;
        }
        pp += 2;
    }
    FUN_00402f30(DAT_006e8f00, DAT_006dd4f4, 0, 0xff);
    FUN_00402f30(DAT_006e8f00, DAT_006dd4f4, 2, 0xff);
    FUN_00402f30(DAT_006e8f00, DAT_006dd4f4, 6, 0xff);
    FUN_00402f30(DAT_006e8f00, DAT_006dd4f4, 0x47, 0xff);
    FUN_00402f30(DAT_006e8f00, DAT_006dd4f4, 0x1ca, 0xff);
}
