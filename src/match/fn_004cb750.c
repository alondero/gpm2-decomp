// MATCH: exact
// Oracle function at virtual address 0x004cb750.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern int DAT_005c94e0;
extern int DAT_005ca010;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
unsigned char * FUN_004087b0(int param_1);
int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4);
char * FUN_00477ad0(char *param_1, char *param_2);
int sprintf();

void FUN_004cb750(void)
{
    struct head_frame {
        char *local_23c;
        char *local_238;
        char *local_234;
        char *local_230;
        char *local_22c;
        int local_228;
    } ww;
    int jj;
    struct mid_frame {
        unsigned char local_220 [132];
        int local_19c;
        UINT local_198;
        int *local_194;
    } mm;
    char pp [400];
    mm.local_194 = &DAT_005ca010 + 1;
    for (jj = 0; jj < DAT_005ca010; jj = jj + 1) {
        mm.local_19c = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        ww.local_228 = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        switch(mm.local_19c) {
        case 0:
            FUN_00477ad0(&DAT_006b10e0 + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x23fd;
            break;
        case 1:
            FUN_00477ad0(&DAT_006aceb0 + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x23fe;
            break;
        case 2:
            FUN_00477ad0(&DAT_0069dc50 + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x23ff;
            break;
        case 3:
            FUN_00477ad0(&DAT_006b30e0 + ww.local_228 * 0x14, mm.local_220);
            mm.local_198 = 0x2400;
            break;
        }
        LoadStringA(DAT_006f7348, mm.local_198, &DAT_006dace0, 0xff);
        ww.local_22c = &DAT_006dace0;
        sprintf(pp, ww.local_22c, mm.local_220);
        LoadStringA(DAT_006f7348, 0x2201, &DAT_006e8a00, 0xff);
        ww.local_230 = &DAT_006e8a00;
        FUN_0044d8a0(DAT_006e932c, pp, ww.local_230, 0);
    }
    mm.local_194 = &DAT_005c94e0 + 1;
    for (jj = 0; jj < DAT_005c94e0; jj = jj + 1) {
        mm.local_19c = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        ww.local_228 = *mm.local_194;
        mm.local_194 = mm.local_194 + 1;
        LoadStringA(DAT_006f7348, mm.local_19c + 0x134, &DAT_006e8a00, 0xff);
        ww.local_234 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x23a0, &DAT_006dace0, 0xff);
        ww.local_238 = &DAT_006dace0;
        sprintf(pp, ww.local_238, ww.local_234, FUN_004087b0(ww.local_228));
        LoadStringA(DAT_006f7348, 0x2201, &DAT_006e8a00, 0xff);
        ww.local_23c = &DAT_006e8a00;
        FUN_0044d8a0(DAT_006e932c, pp, ww.local_23c, 0);
    }
    DAT_005c94e0 = 0;
    DAT_005ca010 = DAT_005c94e0;
}
