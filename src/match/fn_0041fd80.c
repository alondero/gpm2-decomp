// MATCH: exact
// Oracle function at virtual address 0x0041fd80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "staff.h"

extern char DAT_006b3d28;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern int control_pictures;
extern int DAT_006e8b04;
extern int page_button_pictures;
extern char DAT_006e9328;
extern char DAT_00715e10;
extern char DAT_00715e14;
extern char DAT_00715e18;
extern char DAT_00715e1c;
extern char DAT_00715e20;
extern char DAT_00715e24;
extern char DAT_00715e28;
extern char DAT_00715e2c;
extern char DAT_00715e30;
extern char DAT_00715e34;
extern char DAT_00715e38;
extern char DAT_00715e3c;
extern char DAT_00715e40;
extern char DAT_00715e44;
extern char DAT_00715e48;
extern char DAT_00715e4c;
extern char DAT_00715e50;
extern int control_count;
extern char s_persbutt_edy_00715e00[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int FUN_004203c0(void);
int FUN_00422a10(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_page(unsigned int param_1);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_0041fd80(void)
{
    char local_88 [132];

    control_pictures = page_button_pictures;
    load_file(s_persbutt_edy_00715e00, control_pictures, 0x5280);
    DAT_006b3d28 = 1;
    DAT_006b742c = 0xf4;
    open_page(FUN_004203c0, FUN_00422a10, ignore_key);
    add_control(0, &DAT_00715e10, 0x21f, 0x195, 2, 0x400d, 1, 5, 0);
    switch(DAT_006e9328) {
    case 4:
        sprintf(local_88, &DAT_00715e14, designers[DAT_006e8b04].salary);
        FUN_0046f600(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e18, designers[DAT_006e8b04].contract_length);
        FUN_0046f600(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e1c, designers[DAT_006e8b04].race_bonus);
        FUN_0046f600(0x21a, 0x138, 0x264, 0x148, 0, 8, local_88, 0x100);
        sprintf(local_88, &DAT_00715e20, designers[DAT_006e8b04].championship_bonus);
        FUN_0046f600(0x21a, 0x14c, 0x264, 0x15c, 0, 8, local_88, 0x100);
        break;
    case 5:
        sprintf(local_88, &DAT_00715e24, engineers[DAT_006e8b04].salary);
        FUN_0046f600(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e28, engineers[DAT_006e8b04].contract_length);
        FUN_0046f600(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e2c, engineers[DAT_006e8b04].race_bonus);
        FUN_0046f600(0x21a, 0x138, 0x264, 0x148, 0, 8, local_88, 0x100);
        sprintf(local_88, &DAT_00715e30, engineers[DAT_006e8b04].championship_bonus);
        FUN_0046f600(0x21a, 0x14c, 0x264, 0x15c, 0, 8, local_88, 0x100);
        break;
    case 6:
        sprintf(local_88, &DAT_00715e34, mechanics[DAT_006e8b04].salary);
        FUN_0046f600(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e38, mechanics[DAT_006e8b04].contract_length);
        FUN_0046f600(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e3c, mechanics[DAT_006e8b04].race_bonus);
        FUN_0046f600(0x21a, 0x138, 0x264, 0x148, 0, 8, local_88, 0x100);
        sprintf(local_88, &DAT_00715e40, mechanics[DAT_006e8b04].championship_bonus);
        FUN_0046f600(0x21a, 0x14c, 0x264, 0x15c, 0, 8, local_88, 0x100);
        break;
    case 7:
        sprintf(local_88, &DAT_00715e44, commercial_managers[DAT_006e8b04].salary);
        FUN_0046f600(0x225, 0x104, 0x264, 0x114, 0, 9, local_88, 0x100);
        sprintf(local_88, &DAT_00715e48, commercial_managers[DAT_006e8b04].contract_length);
        FUN_0046f600(0x247, 0x11c, 0x264, 300, 0, 2, local_88, 0x100);
        sprintf(local_88, &DAT_00715e4c, (unsigned int)commercial_managers[DAT_006e8b04].commission);
        FUN_0046f600(0x21a, 0x138, 0x264, 0x148, 0, 2, local_88, 0x100);
        add_hotspot(0, 0xd7, 0xb2, 1, 1);
        break;
    }
    add_control(0, &DAT_00715e50, 0x1d9, 0x195, 2, 0, 1, 7, 0);
    DAT_006ba6e4 = control_count;
    show_page(0);
}
