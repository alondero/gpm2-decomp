// MATCH: exact
// Oracle function at virtual address 0x004ef360.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int DAT_0069c994;
extern int DAT_006dc704;
extern short player_team;
extern char text_colour;
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern char s_okadvice_edy_0071b288[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00451710(void);
int FUN_004ef440(void);
int FUN_004eff60(void);
int FUN_004f0f90(void);
int FUN_004f2070(void);

void FUN_004ef360(unsigned int param_1)
{
    DAT_006dc704 = DAT_006e8ed0;
    text_colour = 0xb;
    load_file(s_okadvice_edy_0071b288, DAT_006dc704, 0x2940);
    DAT_0069c994 = (int)player_team;
    switch(param_1) {
    case 0:
        DAT_006e8b04 = (unsigned int)teams[player_team].engine;
        FUN_00451710();
        break;
    case 1:
        FUN_004eff60();
        break;
    case 2:
        FUN_004ef440();
        break;
    case 3:
        FUN_004f0f90();
        break;
    case 4:
        FUN_004f2070();
        break;
    }
}
