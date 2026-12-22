// MATCH: exact
// Oracle function at virtual address 0x00402fb0.

extern int framebuffer;
extern char DAT_006e8f00[];
void FUN_00402f30();

void FUN_00402fb0(void)
{
    int pp;
    int jj;
    int ii;

    pp = framebuffer;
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
    FUN_00402f30(DAT_006e8f00, framebuffer, 0, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 2, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 6, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 0x47, 0xff);
    FUN_00402f30(DAT_006e8f00, framebuffer, 0x1ca, 0xff);
}
