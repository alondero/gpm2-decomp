// MATCH: exact
// Oracle function at virtual address 0x004f7710.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern int DAT_0071b33c;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int text_width(int param_1, unsigned int param_2);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_0049d8e0(void);
int FUN_0049dce0(void);
int FUN_0049fc90(void);
int FUN_004a1450(void);
int FUN_004f58c0(int param_1);

void FUN_004f7710(void)
{
    int local_10[4];

    local_10[3] = FUN_004f58c0(6);
    if (((local_10[3] != -1) && (*(int *)(&DAT_0058abc8 + DAT_0071b33c * 0x555a) != 0)) &&
        (*(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) != 0)) {
        restore_area(0, 0, 0x13a, 0xe2);
        FUN_004a1450();
        FUN_00427b70(0x1a, 0x22, 0x108, 0x8a, 0xb);
        if (((session_type == 1) || (session_type == 3)) || (session_type == 4)) {
            LoadStringA((&app_instance)[0], session_type + 0x261, &text_buffer, 0xff);
            local_10[1] = (int)&text_buffer;
            local_10[2] = text_width(local_10[1], 10);
            text_colour = 10;
            LoadStringA(app_instance, session_type + 0x261, &text_buffer, 0xff);
            local_10[0] = (int)&text_buffer;
            draw_text(local_10[0], 0x9d - local_10[2] / 2, 0x5a, 10);
        }
        else {
            FUN_0049d8e0();
            if (session_type == 2) {
                FUN_0049dce0();
            }
            else {
                FUN_0049fc90();
            }
        }
    }
}
