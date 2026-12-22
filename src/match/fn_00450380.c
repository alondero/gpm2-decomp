// MATCH: exact
// Oracle function at virtual address 0x00450380.

#include "control.h"

extern int unused_0;
extern unsigned char page_text;
int label_letter_width(unsigned char letter);
int strcpy();
int tolower();

void set_up_control(int control, char *label, unsigned int key, int key_position, int picture, unsigned int flags)
{
    struct {
        int width;
        int total;
        char *cursor;
    } local;

    local.total = 0;
    local.width = page_controls[control].right - page_controls[control].left;
    local.cursor = label;
    page_controls[control].flags = flags;
    if (((key != 0) && (key_position != 0)) && ((key & 0x4000) == 0)) {
        key = tolower((int)label[key_position - 1]);
    }
    page_controls[control].key = key;
    page_controls[control].field_30 = 0;
    page_controls[control].field_34 = 0;
    if (local.cursor != (char *)0x0) {
        while (*local.cursor != 0) {
            key_position = key_position - 1;
            if (key_position == 0) {
                page_controls[control].field_30 = label_letter_width(*local.cursor) - 1;
                page_controls[control].field_34 = local.total;
            }
            local.total = local.total + label_letter_width(*local.cursor++);
        }
    }
    page_controls[control].text_x =
        (page_controls[control].left * 1) + ((local.width - local.total) >> 1);
    page_controls[control].field_14 = picture;
    if (page_controls[control].field_14 != 0) {
        if ((page_controls[control].type != -0x8000) &&
            (page_controls[control].type != 0x11)) {
            page_controls[control].right = page_controls[control].left + 0x3c;
            page_controls[control].bottom = page_controls[control].top + 0x2c;
            page_controls[control].field_38 = page_controls[control].left + 0x3c;
        }
        if (picture < 0) {
            page_controls[control].pressed_picture = picture;
            page_controls[control].picture = picture - 1;
        }
        else {
            page_controls[control].pressed_picture = picture - 1;
            page_controls[control].picture = picture;
        }
        page_controls[control].field_14 = 1;
    }
    strcpy(&page_text + control * 0x32, label);
}
