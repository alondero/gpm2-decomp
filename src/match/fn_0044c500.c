// MATCH: exact
// Oracle function at virtual address 0x0044c500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006dd3f0;
extern unsigned int panel_control;
extern unsigned char DAT_00717490;
extern char s__s_SaveGame_GPS_00717494[];
int FUN_00406770(unsigned char param_1);
int FUN_00406e20(unsigned char param_1);
int FUN_0043b8a0(void);
int FUN_0044c620();
int FUN_004ac150(int param_1, char *param_2);
unsigned int FUN_00504ca0(void);
int FUN_005068a0(unsigned int param_1, LPCSTR param_2, unsigned char param_3);
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int FUN_00507c60(void);
int sprintf();

void FUN_0044c500(void)
{
    struct frame {
        int values[4];
        unsigned int command;
        int unused;
        char text[100];
    } f;

    switch (panel_control) {
    case 0:
        FUN_00507c60();
        f.command = 2;
        f.values[0] = DAT_0069c994;
        FUN_00506b90(0xfc, 0, f.values, (void *)FUN_0044c620);
        break;
    case 1:
        FUN_00406e20(4);
        FUN_00504ca0();
        FUN_0043b8a0();
        break;
    case 2:
        if (((FUN_004ac150(8, &DAT_00717490) == 0) && (network_mode != 0)) && (network_player == 0)) {
            sprintf(f.text, s__s_SaveGame_GPS_00717494, &DAT_006dd3f0);
            FUN_004ac150(1, f.text);
            FUN_005068a0(0xfe, f.text, 0x20);
        }
        break;
    default:
        DAT_0069c994 = panel_control - 3;
        FUN_00406770(0);
        break;
    }
}
