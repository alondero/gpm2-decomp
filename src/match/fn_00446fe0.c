// MATCH: exact
// Oracle function at virtual address 0x00446fe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int panel_x;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int DAT_00713cf0;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
extern unsigned char DAT_00717328;
extern unsigned char DAT_0071732c;
extern unsigned char DAT_00717330;
extern char s_abort_edy_0071730c[];
extern char s_custom_pcx_00717300[];
extern char s_resulcar_edy_00717318[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_00447210(void);
int FUN_00447400(void);
int FUN_00450010(int param_1);

void FUN_00446fe0(void)
{
    struct {
        char *text;
        int local_14;
        int limit;
        int saved_y;
        int saved_x;
        int *out;
    } s;

    s.local_14 = 0;
    s.out = (int *)DAT_00713cf0;
    s.limit = 3;
    for (; s.local_14 < 0xd; s.local_14 = s.local_14 + 1) {
        *s.out = (unsigned int)teams[s.local_14].livery;
        s.out = s.out + 1;
    }
    DAT_0069c998 = 0xffffffff;
    DAT_0069c99c = 0;
    FUN_00411d80(s_custom_pcx_00717300, 0x14);
    DAT_006dc704 = DAT_006e8ed0;
    load_file(s_abort_edy_0071730c, DAT_006dc704, 0x3de0);
    load_file(s_resulcar_edy_00717318, graphics_buffer, 0xd200);
    LoadStringA(app_instance, 0x1270, &text_buffer, 0xff);
    s.text = &text_buffer;
    FUN_00405b30(s.text, 0x184, 0x100, 0, FUN_00447210, FUN_00447400);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    s.saved_x = panel_x;
    s.saved_y = panel_y;
    panel_y = 0;
    panel_x = panel_y;
    FUN_00405f00(0, &DAT_00717328, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_00405f00(0, &DAT_0071732c, 500, 0x199, 2, 0x401b, 1, 3, 0);
    FUN_00405f00(0, &DAT_00717330, 0x1ae, 0x199, 2, 0x61, 1, 5, 0);
    FUN_00450010(panel_control_count - 1);
    panel_x = s.saved_x;
    panel_y = s.saved_y;
    s.local_14 = 0;
    for (; s.local_14 < 0xd; s.local_14 = s.local_14 + 1) {
        FUN_004066f0(s.local_14, 0x14, s.local_14 * 0x1e + 0x41, 0x140, s.local_14 * 0x1e + 0x5f);
    }
    FUN_00406770(0);
}
