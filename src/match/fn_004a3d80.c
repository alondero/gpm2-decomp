// MATCH: exact
// Oracle function at virtual address 0x004a3d80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int DAT_0066d108;
extern unsigned int DAT_0067d824;
extern unsigned int page_choice_1;
int FUN_004a3e10(void);
int show_race_announcement_page(void);
int FUN_00502670();
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int FUN_00509ed0(void);

void FUN_004a3d80(void)
{
    struct {
        unsigned char packet[16];
        int timeout;
        int unused;
    } f;

    if ((network_mode != 0) && (network_player != 0) && (page_choice_1 == 0)) {
        DAT_0066d108 = (void *)FUN_004a3e10;
        DAT_0067d824 = SetTimer((HWND)0, 0, 5000, DAT_0066d108);
        FUN_00509ed0();
        f.timeout = 0x32;
        FUN_00506b90(0xfc, 0, f.packet, (void *)FUN_00502670);
    }
    else {
        show_race_announcement_page();
    }
}
