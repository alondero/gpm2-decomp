// MATCH: exact
// Oracle function at virtual address 0x004eede0.

#define WIN32_LEAN_AND_MEAN
#define strncpy strncpy_hidden
#include <windows.h>
#undef strncpy

extern unsigned int credits_page;
extern unsigned int credits_pages;
extern unsigned char credits_page_lines;
extern unsigned char credits_page_first;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int credits_countdown;
int strncpy();

void find_credits_pages(void)
{
    int text;

    int local_15;
    int count_j;
    int count_k;
    int this_flag;
    char this_text [4];

    count_j = 0;
    count_k = 0;
    local_15 = 0;
    this_flag = 0;
    do {
        LoadStringA(app_instance, count_j + 5000, &text_buffer, 0xff);
        text = (int)&text_buffer;
        strncpy(this_text, text, 3);
        if (this_text[0] == '-') {
            *(int *)(&credits_page_first + count_k * 4) = local_15;
            *(int *)(&credits_page_lines + count_k * 4) = count_j - local_15;
            count_k = count_k + 1;
            local_15 = count_j + 1;
        }
        else if (this_text[0] == '!') {
            this_flag = 1;
        }
        count_j = count_j + 1;
    } while (this_flag == 0);
    credits_pages = count_k;
    credits_page = 0;
    credits_countdown = 0;
}
