// MATCH: exact
// Oracle function at virtual address 0x00414700.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy

extern char DAT_00692f7c;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004087b0(int param_1);
unsigned int FUN_0042ae80(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int strchr();
int strcpy();

void FUN_00414700(unsigned int param_1, int param_2, int param_3)
{
    struct {
        int ff;
        int first;
        int iVar1;
        int iVar1c;
        char buf[200];
        int local_c;
        int local_8;
    } s;

    s.first = FUN_004417d0(param_1, param_2) - 1;
    s.iVar1 = *(int *)(&DAT_00692f7c + (param_2 + 4) * 0x40) + 3;
    s.iVar1c = s.iVar1;
    s.local_c = (int)DAT_006dd4f8;
    s.local_8 = s.first;
    if (param_3 != 0) {
        FUN_0049d850(s.iVar1c, 0x192, 100, 0x10);
    }
    DAT_006dd4f8 = 0xb;
    s.local_8 = 0xffffffff;
    s.local_8 = FUN_0042ae80(param_1, param_2);
    if (s.local_8 == -1) {
        LoadStringA(DAT_006f7348, 0x21ff, &DAT_006e8a00, 0xff);
        s.ff = (int)&DAT_006e8a00;
        FUN_004039a0(s.ff, s.iVar1c, 0x192, 0);
    }
    else {
        if (strchr((char *)FUN_004087b0(s.local_8), 0x20) == (char *)0x0) {
            strcpy(s.buf, (char *)FUN_004087b0(s.local_8));
        }
        else {
            strcpy(s.buf, strchr((char *)FUN_004087b0(s.local_8), 0x20) + 1);
        }
        FUN_004039a0(s.buf, s.iVar1c, 0x192, 0);
    }
    DAT_006dd4f8 = (unsigned char)s.local_c;
    if (param_3 != 0) {
        FUN_0044d6a0(s.iVar1c, 0x192, 100, 0x10);
    }
}
