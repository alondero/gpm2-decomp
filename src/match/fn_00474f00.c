// MATCH: exact
// Oracle function at virtual address 0x00474f00.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0069ec14;
extern char DAT_0069ec18;
extern char DAT_0069ec1c;
extern char DAT_0069ec20;
extern char DAT_0069ec2c;
extern char DAT_006adb21;
extern char DAT_006adb22;
extern char DAT_006adb24;
extern char DAT_006adb34;

void FUN_00474f00(unsigned int param_1)
{
    struct {
        int adjusted;
        int index;
        int unused;
        int factor;
    } local;

    local.index = 0;
    local.unused = 0;
    *(unsigned int *)(&DAT_0069ec14 + param_1 * 0xe78) = 0;
    *(unsigned int *)(&DAT_0069ec18 + param_1 * 0xe78) = 0;
    *(unsigned int *)(&DAT_0069ec1c + param_1 * 0xe78) = 0;
    for (; local.index < 0x4e; local.index = local.index + 1) {
        if ((unsigned char)(&DAT_006adb21)[local.index * 0xae] == param_1) {
            local.factor = 0;
            *(unsigned int *)
                (&DAT_0069ec14 +
                (unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78) = 0;
            if (((&DAT_0069ec20)
                [(unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78] & 4) == 4) {
                local.factor = 0x1b - (char)(&DAT_006adb34)[local.index * 0xae] * 2;
                local.adjusted = (*(int *)(&DAT_006adb24 + local.index * 0xae) * local.factor) / 100 / 16;
                if (local.adjusted < 10000) {
                    local.adjusted = 10000;
                }
                *(int *)(&DAT_0069ec14 +
                    (unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                    (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78) =
                    *(int *)(&DAT_0069ec14 +
                    (unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                    (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78) + local.adjusted;
            }
            if (((&DAT_0069ec20)
                [(unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78] & 2) == 2) {
                local.factor = 7 - (char)(&DAT_006adb34)[local.index * 0xae];
                local.adjusted = (*(int *)(&DAT_006adb24 + local.index * 0xae) * local.factor) / 100 / 16;
                if (local.adjusted < 5000) {
                    local.adjusted = 5000;
                }
                *(int *)(&DAT_0069ec14 +
                    (unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                    (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78) =
                    *(int *)(&DAT_0069ec14 +
                    (unsigned int)(unsigned char)(&DAT_006adb22)[local.index * 0xae] * 4 +
                    (unsigned int)(unsigned char)(&DAT_006adb21)[local.index * 0xae] * 0xe78) + local.adjusted;
            }
        }
    }
    *(int *)(&DAT_0069ec2c + param_1 * 0xe78) =
        (*(int *)(&DAT_0069ec18 + param_1 * 0xe78) * 1) + (*(int *)(&DAT_0069ec14 + param_1 * 0xe78) * 1) +
        *(int *)(&DAT_0069ec1c + param_1 * 0xe78) + 0x3d09;
}
