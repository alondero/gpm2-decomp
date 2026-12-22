// MATCH: exact
// Oracle function at virtual address 0x0043f840.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern unsigned int DAT_0069c998;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern unsigned char DAT_00717120;
extern unsigned char DAT_00717124;
extern unsigned char DAT_00717128;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
unsigned char * driver_name(int param_1);
int FUN_00412760(void);
int FUN_0043fa00(void);
int FUN_0043fad0(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_0043f840(void)
{
    struct {
        int ff;
        int local_6c;
        char local_68[100];
    } f;

    f.local_6c = 0;
    FUN_00412760();
    LoadStringA(app_instance, 0x3b32, &text_buffer, 0xff);
    f.ff = (int)&text_buffer;
    sprintf(f.local_68, f.ff, driver_name(DAT_0069c998));
    FUN_00405b30(f.local_68, 0x158, 0xca, 8, FUN_0043fa00, FUN_0043fad0);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    for (; f.local_6c < 3; f.local_6c = f.local_6c + 1) {
        switch (f.local_6c) {
        case 0:
            sprintf(f.local_68, &DAT_00717120, drivers[DAT_0069c998].salary);
            break;
        case 1:
            sprintf(f.local_68, &DAT_00717124, drivers[DAT_0069c998].race_bonus);
            break;
        case 2:
            sprintf(f.local_68, &DAT_00717128, drivers[DAT_0069c998].championship_bonus);
            break;
        }
        FUN_0046f4f0(0xa5, f.local_6c * 0x19 + 0x3c, 0xf0, f.local_6c * 0x19 + 0x50, 0, 9, f.local_68, 0);
    }
    FUN_00406770(0);
}
