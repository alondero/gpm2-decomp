// MATCH: exact
// Oracle function at virtual address 0x005397a0.

extern int DAT_005487dc;
extern int DAT_00589f1c;
int FUN_00538510();

int FUN_005397a0(int target, int data, int size)
{
    int pp;
    int mm;

    switch (target) {
    case 0xfc:
        mm = DAT_00589f1c;
        break;
    case 0xfb:
        mm = 0;
        break;
    }
    pp = FUN_00538510(DAT_005487dc, mm, 1, data, size);
    if (pp < 0) {
        return 0;
    }
    return 1;
}
