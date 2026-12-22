// MATCH: exact
// Oracle function at virtual address 0x0047a1a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
extern char s_spons_bleftarm_edy_007185b8[];
extern char s_spons_brghtarm_edy_007185f0[];
extern char s_spons_car_top1_edy_00718568[];
extern char s_spons_chin1_edy_00718530[];
extern char s_spons_fwings_edy_0071862c[];
extern char s_spons_general_edy_00718654[];
extern char s_spons_legs_gen_edy_00718590[];
extern char s_spons_rearwing_edy_00718554[];
extern char s_spons_shldr_edy_007185cc[];
extern char s_spons_shlderrt_edy_007185dc[];
extern char s_spons_trghtarm_edy_00718604[];
extern char s_spons_rghtwing_edy_00718640[];
extern char s_spons_sidecar_edy_0071857c[];
extern char s_spons_sidecrsh_edy_00718618[];
extern char s_spons_tleftarm_edy_007185a4[];
extern char s_spons_topcrsh_edy_00718540[];
extern char s_spons_visor_edy_00718520[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int strcpy();

void FUN_0047a1a0(int param_1, unsigned int param_2, unsigned int param_3)
{
    char local_40 [60];

    switch(param_1) {
    case 0:
        strcpy(local_40, s_spons_visor_edy_00718520);
        break;
    case 1:
        strcpy(local_40, s_spons_chin1_edy_00718530);
        break;
    case 2:
        strcpy(local_40, s_spons_topcrsh_edy_00718540);
        break;
    case 3:
        strcpy(local_40, s_spons_rearwing_edy_00718554);
        break;
    case 4:
        strcpy(local_40, s_spons_car_top1_edy_00718568);
        break;
    case 5:
        strcpy(local_40, s_spons_sidecar_edy_0071857c);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
        strcpy(local_40, s_spons_legs_gen_edy_00718590);
        break;
    case 0xd:
    case 0x11:
        strcpy(local_40, s_spons_tleftarm_edy_007185a4);
        break;
    case 0xe:
        strcpy(local_40, s_spons_bleftarm_edy_007185b8);
        break;
    case 0xf:
    case 0x10:
        strcpy(local_40, s_spons_shldr_edy_007185cc);
        break;
        strcpy(local_40, s_spons_shlderrt_edy_007185dc);
        break;
    case 0x12:
        strcpy(local_40, s_spons_brghtarm_edy_007185f0);
        break;
        strcpy(local_40, s_spons_trghtarm_edy_00718604);
        break;
    case 0x13:
        strcpy(local_40, s_spons_sidecrsh_edy_00718618);
        break;
    case 0x14:
    case 0x15:
        strcpy(local_40, s_spons_fwings_edy_0071862c);
        break;
        strcpy(local_40, s_spons_rghtwing_edy_00718640);
        break;
    default:
        strcpy(local_40, s_spons_general_edy_00718654);
        break;
    }
    load_file_block(local_40, param_3,
        *(int *)(&DAT_00718098 + param_1 * 4) * *(int *)(&DAT_00718040 + param_1 * 4) &
        0xffff, param_2);
}
