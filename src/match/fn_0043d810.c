// MATCH: exact
// Oracle function at virtual address 0x0043d810.

#include "control.h"
#include "team.h"

extern int panel_x;
extern int DAT_0069c994;
extern int panel_y;
extern int DAT_00697430;
extern int app_instance;
extern char text_buffer[];
extern int panel_flags;
extern int panel_control_count;
void FUN_00411d80(char *, int);
void FUN_00405b30(int, int, int, int, int, int);
void FUN_0043da90(void);
void FUN_0043dcb0(void);
void FUN_00449fb0(int);
void FUN_004066f0(int, int, int, int, int);
void FUN_00406770(int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_0043d810(void)
{
    struct frame {
        int string;
        int x;
        int y;
    } f;

    f.x = panel_x + 0x19;
    f.y = panel_y + 0x37;
    FUN_00411d80("custom.pcx", 0x14);
    DAT_00697430 = teams[DAT_0069c994].logo;
    LoadStringA(app_instance, 0x118a, text_buffer, 0xff);
    f.string = (int)text_buffer;
    FUN_00405b30(f.string, 0x160, 0x140, 8, (int)FUN_0043da90, (int)FUN_0043dcb0);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags |= 0x20;
    FUN_00449fb0(2);
    f.x = panel_x + 0x19;
    f.y = panel_y + 0x37;

    FUN_004066f0(1, f.x, f.y, f.x + 0x130, f.y + 0x26);
    FUN_004066f0(1, f.x, f.y + 0x26, f.x + 0x130, f.y + 0x4c);
    FUN_004066f0(1, f.x, f.y + 0x4c, f.x + 0x130, f.y + 0x72);
    FUN_004066f0(1, f.x, f.y + 0x72, f.x + 0x130, f.y + 0x98);
    FUN_004066f0(1, f.x, f.y + 0x98, f.x + 0x130, f.y + 0xbe);

    FUN_004066f0(1, f.x, f.y, f.x + 0x130, f.y + 0x26);
    panel_controls[panel_control_count - 1].key = 0x4025;
    FUN_004066f0(1, f.x, f.y + 0x26, f.x + 0x130, f.y + 0x4c);
    panel_controls[panel_control_count - 1].key = 0x4027;
    FUN_004066f0(1, f.x, f.y + 0x4c, f.x + 0x130, f.y + 0x72);
    panel_controls[panel_control_count - 1].key = 0x4026;
    FUN_004066f0(1, f.x, f.y + 0x72, f.x + 0x130, f.y + 0x98);
    panel_controls[panel_control_count - 1].key = 0x4028;
    FUN_00406770(0);
}
