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

unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part)
{
    unsigned char *result;

    switch(component) {
    case 0:
        result = (&PTR_s_DVS_Blue_0071dc80)[param_4];
        *part = (unsigned int)chassis[team][seat].part[0];
        break;
    case 1:
        result = (&PTR_s_238mm_0071d610)[param_4];
        *part = (unsigned int)chassis[team][seat].part[1];
        break;
    case 2:
        result = (&PTR_DAT_0071d6d0)[param_4];
        *part = (unsigned int)chassis[team][seat].part[2];
        break;
    case 3:
        result = (&PTR_s_Eibach_0071d7c0)[param_4];
        *part = (unsigned int)chassis[team][seat].part[3];
        break;
    case 4:
        result = (&PTR_s_Dynamax_0071d440)[param_4];
        *part = (unsigned int)chassis[team][seat].part[4];
        break;
    case 5:
        result = (&PTR_s_Fourtrax_100_0071dba0)[param_4];
        *part = (unsigned int)chassis[team][seat].part[5];
        break;
    case 6:
        result = (&PTR_s_Schek_100_0071d530)[param_4];
        *part = (unsigned int)chassis[team][seat].part[6];
        break;
    case 8:
        result = PTR_s_Schek_100_0071d530;
        *part = (unsigned int)chassis[team][seat].part[7];
        break;
    case 7:
        result = (&PTR_s_Revol_0071d8a8)[param_4];
        *part = (unsigned int)chassis[team][seat].part[8];
        break;
    case 9:
        result = PTR_s_Schek_100_0071d530;
        *part = (unsigned int)chassis[team][seat].part[9];
        break;
    case 10:
        result = (&PTR_s_Tank_100__0071e110)[param_4];
        *part = (unsigned int)chassis[team][seat].part[10];
        break;
    case 0xb:
        *part = (unsigned int)chassis[team][seat].part[11];
        result = (&PTR_DAT_0071d940)[param_4];
        break;
    case 0xc:
        *part = (unsigned int)chassis[team][seat].part[12];
        result = (&PTR_s_Standard_0071dd50)[param_4];
        break;
    case 0xd:
        *part = (unsigned int)chassis[team][seat].part[13];
        result = (&PTR_s_Single_0071ddf8)[param_4];
        break;
    case 0xe:
        *part = (unsigned int)chassis[team][seat].part[14];
        result = (&PTR_s_Single_0071dea0)[param_4];
        break;
    case 0xf:
        *part = (unsigned int)chassis[team][seat].part[15];
        result = (&PTR_s_Very_High_0071df40)[param_4];
        break;
    case 0x10:
        *part = (unsigned int)chassis[team][seat].part[16];
        result = (&PTR_DAT_0071dfc0)[param_4];
        break;
    case 0x11:
        *part = (unsigned int)chassis[team][seat].part[17];
        result = (&PTR_DAT_0071e058)[param_4];
        break;
    case 0x12:
        *part = (unsigned int)chassis[team][seat].part[18];
        result = (&PTR_s_Conventional_0071e1a0)[param_4];
        break;
    }
    return result;
}
