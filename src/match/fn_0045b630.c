// MATCH: exact
// Oracle function at virtual address 0x0045b630.

#include "chassis.h"

extern unsigned char *PTR_DAT_0071d6d0;
extern unsigned char *PTR_DAT_0071d940;
extern unsigned char *PTR_DAT_0071dfc0;
extern unsigned char *PTR_DAT_0071e058;
extern unsigned char *PTR_s_238mm_0071d610;
extern unsigned char *PTR_s_Conventional_0071e1a0;
extern unsigned char *PTR_s_DVS_Blue_0071dc80;
extern unsigned char *PTR_s_Dynamax_0071d440;
extern unsigned char *PTR_s_Eibach_0071d7c0;
extern unsigned char *PTR_s_Fourtrax_100_0071dba0;
extern unsigned char *PTR_s_Revol_0071d8a8;
extern unsigned char *PTR_s_Schek_100_0071d530;
extern unsigned char *PTR_s_Single_0071ddf8;
extern unsigned char *PTR_s_Single_0071dea0;
extern unsigned char *PTR_s_Standard_0071dd50;
extern unsigned char *PTR_s_Tank_100__0071e110;
extern unsigned char *PTR_s_Very_High_0071df40;

unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5)
{
    unsigned char *local_8;

    switch(param_3) {
    case 0:
        local_8 = (&PTR_s_DVS_Blue_0071dc80)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[0];
        break;
    case 1:
        local_8 = (&PTR_s_238mm_0071d610)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[1];
        break;
    case 2:
        local_8 = (&PTR_DAT_0071d6d0)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[2];
        break;
    case 3:
        local_8 = (&PTR_s_Eibach_0071d7c0)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[3];
        break;
    case 4:
        local_8 = (&PTR_s_Dynamax_0071d440)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[4];
        break;
    case 5:
        local_8 = (&PTR_s_Fourtrax_100_0071dba0)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[5];
        break;
    case 6:
        local_8 = (&PTR_s_Schek_100_0071d530)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[6];
        break;
    case 8:
        local_8 = PTR_s_Schek_100_0071d530;
        *param_5 = (unsigned int)chassis[param_1][param_2].part[7];
        break;
    case 7:
        local_8 = (&PTR_s_Revol_0071d8a8)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[8];
        break;
    case 9:
        local_8 = PTR_s_Schek_100_0071d530;
        *param_5 = (unsigned int)chassis[param_1][param_2].part[9];
        break;
    case 10:
        local_8 = (&PTR_s_Tank_100__0071e110)[param_4];
        *param_5 = (unsigned int)chassis[param_1][param_2].part[10];
        break;
    case 0xb:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[11];
        local_8 = (&PTR_DAT_0071d940)[param_4];
        break;
    case 0xc:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[12];
        local_8 = (&PTR_s_Standard_0071dd50)[param_4];
        break;
    case 0xd:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[13];
        local_8 = (&PTR_s_Single_0071ddf8)[param_4];
        break;
    case 0xe:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[14];
        local_8 = (&PTR_s_Single_0071dea0)[param_4];
        break;
    case 0xf:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[15];
        local_8 = (&PTR_s_Very_High_0071df40)[param_4];
        break;
    case 0x10:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[16];
        local_8 = (&PTR_DAT_0071dfc0)[param_4];
        break;
    case 0x11:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[17];
        local_8 = (&PTR_DAT_0071e058)[param_4];
        break;
    case 0x12:
        *param_5 = (unsigned int)chassis[param_1][param_2].part[18];
        local_8 = (&PTR_s_Conventional_0071e1a0)[param_4];
        break;
    }
    return local_8;
}
