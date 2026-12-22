// MATCH: exact
// Oracle function at virtual address 0x004533b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c99c;
extern unsigned char DAT_0069defe;
extern unsigned char text_buffer;
extern int DAT_006e8b04;
extern int app_instance;
extern unsigned char *PTR_s_Brazilian_0071e958;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int sprintf();

void FUN_004533b0(void)
{
    int cc;

    int local_d4;
    UINT local_d0;
    char local_cc [200];

    for (local_d4 = 0, local_d0 = DAT_0069c99c * 3 + 0x8c6; local_d4 < 3; local_d4 = local_d4 + 1) {
        LoadStringA(app_instance, local_d0, &text_buffer, 0xff);
        cc = (int)&text_buffer;
        sprintf(local_cc, cc,
            (&PTR_s_Brazilian_0071e958)[*(short *)(&DAT_0069defe + DAT_006e8b04 * 0x20)]);
        draw_panel_text(local_cc, 0x12, local_d4 * 0x10 + 0x20, 0, 0xdc);
        local_d0 = local_d0 + 1;
    }
}
