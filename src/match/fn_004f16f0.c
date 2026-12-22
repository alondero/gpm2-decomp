// MATCH: exact
// Oracle function at virtual address 0x004f16f0.

extern short DAT_00645d02;
extern short DAT_0069eb24;
extern char DAT_0069eb35;
extern char DAT_0069eb37;
extern char DAT_0069eb38;

int FUN_004f16f0(int param_1)
{
    int result;

    if (((int)(short)DAT_00645d02 == 10) && ((int)(short)DAT_0069eb24 == 0)) {
        if ((int)(unsigned char)(&DAT_0069eb37)[param_1 * 0xe78] > 1) {
            result = (unsigned int)(unsigned char)(&DAT_0069eb35)[param_1 * 0xe78] + 0;
        }
        else {
            result = (unsigned int)(unsigned char)(&DAT_0069eb38)[param_1 * 0xe78];
        }
    }
    else {
        result = (unsigned int)(unsigned char)(&DAT_0069eb35)[param_1 * 0xe78];
    }
    return result;
}
