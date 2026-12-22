// MATCH: exact
// Oracle function at virtual address 0x004a3e80.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_00589fa2;
extern unsigned char DAT_00645dd7;
extern unsigned char DAT_0064604f;
extern unsigned char DAT_00647460;
extern unsigned char DAT_0066d1b4;
extern unsigned short DAT_0066d26a;
extern unsigned short DAT_0066e508;
extern unsigned int DAT_0069c994;
extern short DAT_0069eb24;
extern unsigned char DAT_006b4756;
extern unsigned int DAT_006be738;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071505c;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00718a9c;
extern unsigned char DAT_00718aa0;
extern unsigned char DAT_00718aa4;
extern char s_Backup_Gps_00718aa8[];
extern char s_Grand_Prix_Manager_2_00715030[];
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004a3e30(void);
int FUN_004a41b0(void);
int FUN_004a42c0(void);
int FUN_004a4c90(void);
int FUN_004a7780(void);
int FUN_004ac150(int param_1, char *param_2);
int FUN_004b3530(int param_1);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00531b40(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00538980(int param_1);
int memset();

void FUN_004a3e80(void)
{
    struct {
        char *backup_text;
        int row_y;
        int loop;
    } frame;

    frame.loop = 0;
    if ((DAT_0057b2ee != 0) && (DAT_0069c994 == 0)) {
        DAT_0066e508 = 0;
        memset(&DAT_0066d1b4, 0, 4);
        FUN_004a7780();
        FUN_004a3e30();
        FUN_00538980(1);
    }
    DAT_00645dd7 = 0;
    memset(&DAT_00647460, 0, 0x27);
    DAT_0066d26a = 0;
    DAT_006dc704 = DAT_006be738;
    if (DAT_0069c994 == 0) {
        if ((DAT_0069eb24 & 1) != 0) {
            FUN_004b3530(5, 0);
        }
        else {
            FUN_004b3530(6, 0);
        }
    }
    DAT_00589fa2 = 1;
    if (DAT_0071505c != 0) {
        FUN_0044e0e0(FUN_004a42c0, FUN_004a4c90, FUN_004a41b0);
    }
    else {
        FUN_0044e0e0(FUN_004a42c0, FUN_004a4c90, FUN_00407550);
    }
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) && (DAT_0069c994 == 0)) {
        FUN_0044ead0(0);
        FUN_00506c40(0x7f, 0, 0xfc, 0, &DAT_0069c994, 1);
    }
    else {
        FUN_0044e240(0, &DAT_00718a9c, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        if (DAT_0069c994 == 0) {
            FUN_0044e240(0, &DAT_00718aa0, 500, 0x199, 2, 0x401b, 1, 9, 0);
            if (DAT_0057b2ee != 0) {
                FUN_00450010(DAT_0071760c - 1);
                FUN_00450010(DAT_0071760c - 2);
            }
            for (frame.loop = 0; frame.loop < 5; frame.loop = frame.loop + 1) {
                if (3 <= frame.loop) {
                    frame.row_y = (frame.loop - 3) * 0x30 + 0xdc;
                }
                else {
                    frame.row_y = frame.loop * 0x30 + 0xdc;
                }
                FUN_0044e240(0, &DAT_00718aa4, ((frame.loop < 3) - 1 & 0xb8) + 0x88, frame.row_y, 0x3c,
                    0, 0, ((((unsigned int)(((int)(unsigned int)DAT_006b4756 >> (char)frame.loop) & 1U) < 1) ? -1 : 0) & 0xfffffffe) + 3, 0);
            }
        }
        FUN_0044ead0(0);
        if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && (DAT_0069c994 == 0)) {
            FUN_004ac150(1, s_Backup_Gps_00718aa8);
            LoadStringA(DAT_006f7348, 0x3b4d, &DAT_006dace0, 0xff);
            frame.backup_text = &DAT_006dace0;
            FUN_00531b40(0xfe, DAT_006e932c, frame.backup_text, s_Grand_Prix_Manager_2_00715030, 0);
            for (frame.loop = 0; frame.loop < 8; frame.loop = frame.loop + 1) {
                (&DAT_0064604f)[frame.loop] = 0;
            }
        }
    }
}
