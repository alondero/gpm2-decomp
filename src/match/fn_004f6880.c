// MATCH: exact
// Oracle function at virtual address 0x004f6880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s_racepan2_pcx_0071b358[];
extern char s_racepan2_pcx_0071b368[];
int no_key_action(void);
unsigned int load_page_picture(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int save_screen(void);
int show_page(unsigned int param_1);
int FUN_004a1450(void);
int FUN_004a1880(void);
int FUN_004f69f0(void);
int FUN_004f6ac0(void);
int FUN_004f6ce0(void);
unsigned int FUN_004f78a0(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int send_race_action(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004f6880(void)
{
    struct {
        int cache_second;
        int cache_first;
        int first[4];
        int second[4];
    } f;

    f.first[0] = 0x80000000;
    f.first[1] = 0x80000000;
    f.first[2] = 0x13a;
    f.first[3] = 0xe2;
    f.second[0] = 0x80000000;
    f.second[1] = 0x80000000;
    f.second[2] = 0x13a;
    f.second[3] = 0xe2;
    LoadStringA(app_instance, 0x25ef, &text_buffer, 0xff);
    f.cache_first = (int)&text_buffer;
    if (FUN_004f78a0(3, f.first, f.cache_first, 0x24, FUN_004f69f0, no_key_action, 0) != 0) {
        send_race_action(0, 0, 0xc, 1, network_player);
        load_page_picture(s_racepan2_pcx_0071b358, 0, 0, 0x280, 0x1cc, 0x14);
        FUN_004a1880();
        save_screen();
        show_page(0);
    }
    LoadStringA(app_instance, 0x25f0, &text_buffer, 0xff);
    f.cache_second = (int)&text_buffer;
    if (FUN_004f78a0(7, f.second, f.cache_second, 0x24, FUN_004f6ac0, no_key_action, 0) != 0) {
        send_race_action(0, 0, 0xc, 5, network_player);
        load_page_picture(s_racepan2_pcx_0071b368, 0, 0, 0x280, 0x1cc, 0x14);
        FUN_004a1450();
        FUN_004f6ce0();
        save_screen();
        show_page(0);
    }
}
