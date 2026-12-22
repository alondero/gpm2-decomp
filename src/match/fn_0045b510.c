// MATCH: exact
// Oracle function at virtual address 0x0045b510.

extern unsigned char DAT_0069f16c;
extern unsigned char DAT_00715f80;
unsigned char * FUN_004c9950(int param_1, int param_2);

int FUN_0045b510(int param_1, int param_2, int param_3)
{
    struct {
        int skill;
        int part;
        int result;
    } f;

    f.result = 0;
    f.part = (unsigned int)(unsigned char)(&DAT_0069f16c)[param_3 + param_2 * 0x10 + param_1 * 0xe78];
    if ((unsigned int)(unsigned char)(&DAT_00715f80)[param_2] - 1 == f.part) {
        f.skill = FUN_004c9950(param_1, param_2);
        if ((unsigned int)(unsigned char)(&DAT_00715f80)[param_2] - 1 == f.skill) {
            ++f.skill;
        }
        f.result = (f.skill * 100) / (int)(unsigned int)(unsigned char)(&DAT_00715f80)[param_2];
        f.result = f.result + 5;
    }
    else {
        if (param_3 != 0) {
            f.result = ((param_3 + 1) * 100) /
                (int)(unsigned int)(unsigned char)(&DAT_00715f80)[param_2];
        }
        else {
            if (param_3 == 0) {
                f.result = 1;
            }
        }
    }
    if (100 < f.result) {
        f.result = 100;
    }
    return f.result;
}
