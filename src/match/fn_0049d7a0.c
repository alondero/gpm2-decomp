// MATCH: exact
// Oracle function at virtual address 0x0049d7a0.

extern short track_points;
extern short DAT_00678a00;
extern char DAT_00678a02;

int FUN_0049d7a0(int param_1, int param_2)
{
    int index;

    for (index = 0; index < (int)track_points; index = index + 2) {
        if (((int)(&DAT_00678a00)[index] == param_1) &&
            ((int)*(short *)(&DAT_00678a02 + index * 2) == param_2)) {
            return index;
        }
    }
}
