// MATCH: exact
// Oracle function at virtual address 0x004cf1e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_0042cc20(void);
int FUN_0043b8a0(void);
int FUN_00444910(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004a3d60(void);
int FUN_004ab610(void);
int FUN_004ce500(void);
int FUN_004cf360(void);
unsigned int FUN_00504cf0(void);

void FUN_004cf1e0(void)
{
    struct {
        char *second_string;
        char *first_string;
        int index;
    } local;

    if (DAT_0057b2ee != 0) {
        for (local.index = 0; local.index < 4; local.index = local.index + 1) {
            (&DAT_0069eb3b)[local.index * 0xe78] = 0;
        }
        DAT_0069c99c = 0;
        FUN_00504cf0();
    }
    (&DAT_0069eb3b)[DAT_0069c998 * 0xe78] = 0;
    if (DAT_0069c99c == 0x16) {
        LoadStringA(DAT_006f7348, 0x1b59, &DAT_006e8a00, 0xff);
        local.first_string = (char *)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 7000, &DAT_006dace0, 0xff);
        local.second_string = (char *)&DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, local.second_string, local.first_string, 4) == 6) {
            (&DAT_0069f2a4)[DAT_0069c998 * 0xe78] = 0;
            (&DAT_0069eb3b)[DAT_0069c998 * 0xe78] = 1;
        }
    }
    if (FUN_004ab610() == 0) {
        FUN_0042cc20();
        FUN_0043b8a0();
    }
    else {
        DAT_0069c998 = FUN_004cf360();
        if (DAT_0069c998 != -1) {
            FUN_004ce500();
        }
        else {
            FUN_00444910();
            FUN_004a3d60();
        }
    }
}
