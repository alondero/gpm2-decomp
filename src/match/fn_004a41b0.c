// MATCH: exact
// Oracle function at virtual address 0x004a41b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
typedef struct { unsigned int values[37]; } fixture_record_004a41b0;
extern fixture_record_004a41b0 DAT_006ac440;
extern char DAT_006adb8a;
extern char DAT_006adb8b;
extern char DAT_006b65f0;
extern int DAT_00715078;
int FUN_0040bd00(void);
int FUN_0044ead0(unsigned int param_1);

void FUN_004a41b0(void)
{
    if (DAT_00715078 == 0x61) {
        ++(&DAT_0069cf0e)[(int)(short)DAT_0069eb24];
        if ((int)(short)(&DAT_0069cf0e)[(int)(short)DAT_0069eb24] == 0x14) {
            (&DAT_0069cf0e)[(int)(short)DAT_0069eb24] = 0;
        }
        DAT_006ac440 = *(fixture_record_004a41b0 *)(&DAT_006b65f0 +
            (int)(short)(&DAT_0069cf0e)[DAT_0069c998] * 0x94);
        FUN_0044ead0(0);
    }
    else if (DAT_00715078 == 0x6a) {
        DAT_006adb8b = 3;
        DAT_006adb8a = 3;
    }
    else {
        FUN_0040bd00();
    }
}
