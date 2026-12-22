// MATCH: exact
// Oracle function at virtual address 0x004de580.

extern unsigned char DAT_005beb90;
extern unsigned char DAT_005c80e0;
int abs();

int FUN_004de580(int param_1, int param_2, int param_3, int param_4)
{
    struct {
        int local_c;
        int local_8;
    } s;

    s.local_8 = 0;
    if (param_4 == 1) {
        s.local_8 = *(short *)(&DAT_005c80e0 + param_1 * 2) - 1;
    }
    if ((s.local_8 + 0) == param_3) {
        return -1;
    }
    if (param_2 < 0) {
        param_2 = -param_2;
    }
    s.local_c = param_4 + param_3;
    if (param_4 == 1) {
        for (; (s.local_c + 0) <= s.local_8; s.local_c = s.local_c + 1) {
            if (abs((int)*(short *)(&DAT_005beb90 + s.local_c * 0x2a + param_1 * 0xb7c)) == param_2) {
                return s.local_c;
            }
            else {
            }
        }
    }
    else {
        for (; s.local_c >= 0; s.local_c = s.local_c - 1) {
            if (abs((int)*(short *)(&DAT_005beb90 + s.local_c * 0x2a + param_1 * 0xb7c)) == param_2) {
                return s.local_c;
            }
        }
    }
    return -1;
}
