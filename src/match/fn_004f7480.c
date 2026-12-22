// MATCH: exact
// Oracle function at virtual address 0x004f7480.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s_racepan_pcx_0071b378[];
int no_key_action(void);
unsigned int load_page_picture(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int save_screen(void);
int show_page(unsigned int param_1);
int FUN_004f7540(void);
unsigned int FUN_004f78a0(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int send_race_action(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004f7480(void)
{
    struct {
        unsigned int text;
        unsigned int local_14;
        unsigned int local_10;
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.local_14 = 0x80000000;
    s.local_10 = 0x80000000;
    s.local_c = 0x13a;
    s.local_8 = 0xe2;
    LoadStringA(app_instance, 0x25f1, &text_buffer, 0xff);
    s.text = (unsigned int)&text_buffer;
    if (FUN_004f78a0(5, &s.local_14, s.text, 0x24, FUN_004f7540, no_key_action, 0) != 0) {
        send_race_action(0, 0, 0xc, 3, network_player);
        load_page_picture(s_racepan_pcx_0071b378, 0, 0, 0x280, 0x1cc, 0x14);
        save_screen();
        show_page(0);
    }
}
