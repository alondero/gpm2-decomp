// MATCH: exact
// Oracle function at virtual address 0x004a0b20.

extern int DAT_00638ba8;
extern short DAT_0066d26a;
extern short DAT_0066d3b4;

void FUN_004a0b20(int param_1, unsigned short *param_2)
{
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } s;

    if (DAT_0066d26a - 1 == param_1) {
        s.local_c = 0;
    }
    else {
        s.local_c = param_1 + 1;
    }
    if (param_1 == 0) {
        s.local_1c = DAT_0066d26a - 1;
    }
    else {
        s.local_1c = param_1 - 1;
    }
    s.local_18 = 0x7fff;
    s.local_8 = -0x7fff;
    for (s.local_10 = 0; s.local_10 < (&DAT_0066d26a)[0]; s.local_10 = s.local_10 + 1) {
        if (s.local_10 != param_1) {
            s.local_14 = (int)*(short *)(s.local_10 * 0x606 + 4 + DAT_00638ba8) -
                (int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8);
            if (s.local_14 < 0) {
                s.local_14 = s.local_14 + DAT_0066d3b4;
            }
            if (s.local_18 > (s.local_14 + 0)) {
                s.local_18 = s.local_14;
                s.local_c = s.local_10;
            }
            if (s.local_8 < (s.local_14 + 0)) {
                s.local_8 = s.local_14;
                s.local_1c = s.local_10;
            }
        }
    }
    *param_2 = (short)s.local_c;
    param_2[1] = (short)s.local_1c;
}
