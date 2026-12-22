// MATCH: exact
// Oracle function at virtual address 0x004c4720.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char event_index;
extern unsigned char DAT_005ca184;
extern unsigned int control_pictures;
extern unsigned char DAT_007198f8;
extern unsigned char DAT_007198fc;
extern char s_scruits_edy_007198ec[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_fia_notice_page(void);
int fia_notice_page_action(void);

void show_fia_notice_page(void)
{
    unsigned char cVar1;

    cVar1 = (&DAT_005ca184)[(unsigned int)event_index * 0x2c];
    load_file(s_scruits_edy_007198ec, control_pictures, 0x2940);
    open_page(draw_fia_notice_page, fia_notice_page_action, no_key_action);
    add_control(0, &DAT_007198f8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (cVar1 == 2) {
        add_control(0, &DAT_007198fc, 500, 0x199, 0, 0x61, 0, 3, 0);
    }
    show_page(0);
}
