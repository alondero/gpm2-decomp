// MATCH: exact
// Oracle function at virtual address 0x004ee2b0.

#define WIN32_LEAN_AND_MEAN
#define fgets fgets_hidden
#define fopen fopen_hidden
#define strcat strcat_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include <stdio.h>
#undef fgets
#undef fopen
#undef strcat
#undef strcmp
#undef strcpy

extern unsigned int DAT_005b03e8;
extern unsigned char DAT_00715008;
extern unsigned char DAT_0071b1e8;
extern unsigned char DAT_0071b1f0;
extern unsigned char DAT_0071b1f4;
extern char s__FLI_snd_0071b1f8[];
int FUN_004ee3d0(void);
int fgets();
int fopen();
int strcat();
int strcmp();
int strcpy();

unsigned int FUN_004ee2b0(char *param_1)
{
    struct frame {
        char path[200];
        char line[80];
    } f;

    if (((param_1 == (char *)0x0) || (*param_1 == 0)) ||
        (strcmp(param_1, &DAT_0071b1e8) == 0)) {
        if (param_1 == (char *)0x0) {
        }
        DAT_005b03e8 = 0;
        return 1;
    }
    DAT_005b03e8 = fopen(param_1, &DAT_0071b1f0);
    if (DAT_005b03e8 == 0) {
        strcpy(f.path, &DAT_00715008);
        strcat(f.path, param_1);
        DAT_005b03e8 = fopen(f.path, &DAT_0071b1f4);
        if (DAT_005b03e8 == 0) {
            return 0;
        }
    }
    fgets(f.line, 0x4e, DAT_005b03e8);
    if (strcmp(f.line, s__FLI_snd_0071b1f8) != 0) {
        return 0;
    }
    FUN_004ee3d0();
    return 1;
}
