// MATCH: exact
// Oracle function at virtual address 0x004e80b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_005b0c90;
extern unsigned int DAT_005b42f4;
extern unsigned char DAT_005bb142;
extern unsigned int DAT_005bb144;
extern unsigned int DAT_005bb148;
extern unsigned int control_pictures;
extern unsigned char DAT_0071afe4;
extern unsigned short _DAT_005b42f0;
extern char s_general_edy_0071afd8[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int write_news_story(unsigned int param_1, unsigned int story, int driver, unsigned int team);
int draw_news_flash_page(void);
int news_flash_page_action(void);

void show_news_flash_page(unsigned char story, unsigned int param_2, unsigned int param_3)
{
    DAT_005b42f4 = param_3;
    DAT_005bb142 = story;
    DAT_005bb148 = param_2;
    _DAT_005b42f0 = 0;
    write_news_story(&DAT_005b0c90, story, 0, 0);
    DAT_005bb144 = &DAT_005b0c90;
    load_file(s_general_edy_0071afd8, control_pictures, 0x14a0);
    open_page(draw_news_flash_page, news_flash_page_action, no_key_action);
    add_control(1, &DAT_0071afe4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
