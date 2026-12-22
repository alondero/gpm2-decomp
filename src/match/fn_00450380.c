// MATCH: exact
// Oracle function at virtual address 0x00450380.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define tolower tolower_hidden
#include <windows.h>
#undef strcpy
#undef tolower
#include "control.h"

extern int unused_0;
extern unsigned char DAT_00690a10;
int FUN_00404210(unsigned char param_1);
int strcpy();
int tolower();

void FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6)
{
    struct {
        int width;
        int total;
        char *cursor;
    } local;

    local.total = 0;
    local.width = page_controls[param_1].right - page_controls[param_1].left;
    local.cursor = param_2;
    page_controls[param_1].flags = param_6;
    if (((param_3 != 0) && (param_4 != 0)) && ((param_3 & 0x4000) == 0)) {
        param_3 = tolower((int)param_2[param_4 - 1]);
    }
    page_controls[param_1].key = param_3;
    page_controls[param_1].field_30 = 0;
    page_controls[param_1].field_34 = 0;
    if (local.cursor != (char *)0x0) {
        while (*local.cursor != 0) {
            param_4 = param_4 - 1;
            if (param_4 == 0) {
                page_controls[param_1].field_30 = FUN_00404210(*local.cursor) - 1;
                page_controls[param_1].field_34 = local.total;
            }
            local.total = local.total + FUN_00404210(*local.cursor++);
        }
    }
    page_controls[param_1].text_x =
        (page_controls[param_1].left * 1) + ((local.width - local.total) >> 1);
    page_controls[param_1].field_14 = param_5;
    if (page_controls[param_1].field_14 != 0) {
        if ((page_controls[param_1].type != -0x8000) &&
            (page_controls[param_1].type != 0x11)) {
            page_controls[param_1].right = page_controls[param_1].left + 0x3c;
            page_controls[param_1].bottom = page_controls[param_1].top + 0x2c;
            page_controls[param_1].field_38 = page_controls[param_1].left + 0x3c;
        }
        if (param_5 < 0) {
            page_controls[param_1].field_20 = param_5;
            page_controls[param_1].field_24 = param_5 - 1;
        }
        else {
            page_controls[param_1].field_20 = param_5 - 1;
            page_controls[param_1].field_24 = param_5;
        }
        page_controls[param_1].field_14 = 1;
    }
    strcpy(&DAT_00690a10 + param_1 * 0x32, param_2);
}
