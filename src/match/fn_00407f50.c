// MATCH: exact
// Oracle function at virtual address 0x00407f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef unsigned long SIZE_T;

extern unsigned char text_buffer;
extern unsigned int buffer_handles;
extern unsigned char title_buffer;
extern unsigned int app_instance;
int lock_buffers(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int allocate_buffers(void)
{
    int counter_9;
    int sizes_8[14];
    int the_title;
    int this_caption;

    counter_9 = 0;
    sizes_8[0] = 0x47b80;
    sizes_8[1] = 0xce40;
    sizes_8[2] = 0xa4cc;
    sizes_8[3] = 0xf610;
    sizes_8[4] = 0x9790;
    sizes_8[5] = 64000;
    sizes_8[6] = 0x6780;
    sizes_8[7] = 0xd480;
    sizes_8[8] = 62000;
    sizes_8[9] = 62000;
    sizes_8[10] = 60000;
    sizes_8[0xb] = 62000;
    sizes_8[0xc] = 62000;
    sizes_8[0xd] = 0;
    for (; counter_9 < 0xe; counter_9 = counter_9 + 1) {
        if (sizes_8[counter_9] != 0) {
            (&buffer_handles)[counter_9] = GlobalAlloc(0, sizes_8[counter_9]);
            if ((&buffer_handles)[counter_9] == 0) {
                while (0 < counter_9) {
                    counter_9 = counter_9 - 1;
                    GlobalFree((HGLOBAL)(&buffer_handles)[counter_9]);
                }
                LoadStringA(app_instance, 0x12f8, &title_buffer, 0xff);
                the_title = (int)&title_buffer;
                LoadStringA(app_instance, 0x12f7, &text_buffer, 0xff);
                this_caption = (int)&text_buffer;
                show_message(0, this_caption, the_title, 0);
                return 0;
            }
        }
        else {
            (&buffer_handles)[counter_9] = 0;
        }
    }
    lock_buffers();
    return 1;
}
