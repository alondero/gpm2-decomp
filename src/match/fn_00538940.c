// MATCH: exact
// Oracle function at virtual address 0x00538940.

extern int DAT_005487dc;
int FUN_005380d0(int);
void FUN_00538a00();

int close_direct_play_session()
{
    int pp;

    pp = FUN_005380d0(DAT_005487dc);
    FUN_00538a00();
    if (pp < 0) {
        return 0;
    }
    return 1;
}
