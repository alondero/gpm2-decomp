// MATCH: exact
// Oracle function at virtual address 0x005048f0.

#define WIN32_LEAN_AND_MEAN
#define calloc calloc_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef calloc
#undef strcpy

extern unsigned char DAT_0054e6c0;
extern int DAT_0054e6c4;
extern unsigned char DAT_0055d430;
extern int DAT_0057b2c0;
extern int DAT_0057b2c4;
extern int DAT_0057b2ca;
extern int DAT_0057b2ce;
extern int network_players;
extern int network_mode;
extern int DAT_0057b2f2;
extern int DAT_0057b2f6;
extern int DAT_0057b2fa;
extern int main_window;
extern unsigned char DAT_0071ba00;
extern int _DAT_0054e6c8;
extern int _DAT_0054e6d0;
extern int _DAT_0054e6d4;
extern int _DAT_0054e6d8;
int FUN_00503d30(int *param_1);
int FUN_00504db0(HINSTANCE param_1);
int calloc();
int strcpy();

int FUN_005048f0(unsigned int param_1, unsigned int param_2, unsigned int param_3)
{
    unsigned int *puVar1;
    int bVar4;
    int local_10;

    bVar4 = 0;
    network_players = 0;
    network_mode = 0;
    DAT_0057b2c0 = param_2;
    DAT_0057b2c4 = param_1;
    DAT_0057b2f6 = 0;
    DAT_0057b2f2 = 0;
    DAT_0057b2fa = 0;
    DAT_0057b2ce = param_3;
    puVar1 = calloc(1, 0x8a6);
    if (puVar1 == (unsigned int *)0x0) {
        return 0;
    }
    else {
        DAT_0057b2ca = puVar1;
    }
    *puVar1 = 0;
    *(unsigned int *)((int)puVar1 + 0x7d6) = 0;
    *(unsigned short *)(puVar1 + 0x1fe) = 0;
    *(unsigned int *)((int)puVar1 + 0x7de) = 0;
    *(unsigned int *)((int)puVar1 + 0x7e6) = 1;
    *(unsigned char *)(puVar1 + 1) = 0;
    *(unsigned short *)((int)puVar1 + 0x7f6) = 0x4b00;
    *(unsigned char *)((int)puVar1 + 0x7f2) = 8;
    *(unsigned char *)((int)puVar1 + 0x7f3) = 2;
    *(unsigned char *)(puVar1 + 0x1fd) = 0x4e;
    *(unsigned char *)((int)puVar1 + 0x7f5) = 1;
    *(unsigned int *)((int)puVar1 + 0x7da) = 0;
    *(unsigned int *)((int)puVar1 + 0x83e) = 0;
    *(unsigned int *)((int)puVar1 + 0x842) = 0;
    *(unsigned int *)((int)puVar1 + 0x846) = 0;
    *(unsigned int *)((int)puVar1 + 0x84a) = 0;
    *(unsigned int *)((int)puVar1 + 0x84e) = 0;
    *(unsigned int *)((int)puVar1 + 0x852) = 0;
    *(unsigned int *)((int)puVar1 + 0x856) = 0;
    *(unsigned int *)((int)puVar1 + 0x85a) = 0;
    *(unsigned int *)((int)puVar1 + 0x7fa) = 0;
    *(unsigned int *)((int)puVar1 + 0x83a) = 0xffffff;
    *(unsigned int *)((int)puVar1 + 0x7ea) = 1;
    *(unsigned int *)((int)puVar1 + 0x7ee) = 1;
    *(unsigned int *)((int)puVar1 + 0x876) = main_window;
    *(HANDLE *)((int)puVar1 + 0x86a) = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 1, 1, (LPCSTR)0x0);
    if (*(int *)((int)puVar1 + 0x86a) == 0) {
        CloseHandle(*(HANDLE *)((int)puVar1 + 0x8a2));
        CloseHandle(*(HANDLE *)((int)puVar1 + 0x88e));
        return 0;
    }
    DAT_0054e6c4 = 1;
    _DAT_0054e6c8 = 0x4b00;
    _DAT_0054e6d0 = 0x4e;
    _DAT_0054e6d4 = 8;
    _DAT_0054e6d8 = 1;
    strcpy(&(&DAT_0054e6c0)[0x20], &DAT_0071ba00);
    FUN_00503d30(&DAT_0054e6c0);
    for (local_10 = 0; local_10 < 5; local_10 = local_10 + 1) {
        *(unsigned int *)(&DAT_0055d430 + local_10 * 0x32) = 0;
    }
    if (FUN_00504db0(param_1) != 0) {
        bVar4 = 1;
    }
    return bVar4;
}
