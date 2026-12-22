// MATCH: exact
// Oracle function at virtual address 0x0041d970.

#include "control.h"

extern char page_text;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
extern char DAT_00715df8;
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_004a6230(unsigned int prefix, unsigned int amount, int right, unsigned int y, unsigned int font);
int atol();

void FUN_0041d970(int control, int param_2)
{
    struct {
        int left;
        int baseline;
        long value;
        int width;
    } frame;

    frame.left = control * 4 + 0x14;
    frame.baseline = page_controls[control].left;
    frame.value = atol(&page_text + control * 0x32);
    frame.width = (5 - control) * 6;
    switch(staff_kind) {
    case 4:
        frame.value = *(long *)(&DAT_006b3d56 + (5 - control) * 4 + page_subject * 0x4c);
        break;
    case 5:
        frame.value = *(long *)(&DAT_006ac506 + (5 - control) * 4 + page_subject * 0x4c);
        break;
    case 6:
        frame.value = *(long *)(&DAT_006ad176 + (5 - control) * 4 + page_subject * 0x4c);
        break;
    case 7:
        frame.value = *(long *)(&DAT_0069d268 + (5 - control) * 4 + page_subject * 0x4e);
        break;
    }
    text_colour = 0xb;
    FUN_004a6230(&DAT_00715df8, frame.value, page_controls[control].right,
        page_controls[control].top + 2, 0);
    if ((param_2 & 2) != 0) {
        refresh_area(page_controls[control].left,
            page_controls[control].bottom - 0xf,
            page_controls[control].right,
            page_controls[control].bottom + 1);
    }
}
