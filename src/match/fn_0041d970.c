// MATCH: exact
// Oracle function at virtual address 0x0041d970.

#include "control.h"

extern char DAT_00690a10;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715df8;
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004a6230(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int atol();

void FUN_0041d970(int param_1, int param_2)
{
    struct {
        int left;
        int baseline;
        long value;
        int width;
    } frame;

    frame.left = param_1 * 4 + 0x14;
    frame.baseline = page_controls[param_1].left;
    frame.value = atol(&DAT_00690a10 + param_1 * 0x32);
    frame.width = (5 - param_1) * 6;
    switch(DAT_006e9328) {
    case 4:
        frame.value = *(long *)(&DAT_006b3d56 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
        break;
    case 5:
        frame.value = *(long *)(&DAT_006ac506 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
        break;
    case 6:
        frame.value = *(long *)(&DAT_006ad176 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
        break;
    case 7:
        frame.value = *(long *)(&DAT_0069d268 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4e);
        break;
    }
    DAT_006dd4f8 = 0xb;
    FUN_004a6230(&DAT_00715df8, frame.value, page_controls[param_1].right,
        page_controls[param_1].top + 2, 0);
    if ((param_2 & 2) != 0) {
        FUN_0044d670(page_controls[param_1].left,
            page_controls[param_1].bottom - 0xf,
            page_controls[param_1].right,
            page_controls[param_1].bottom + 1);
    }
}
