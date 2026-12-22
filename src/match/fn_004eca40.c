// MATCH: exact
// Oracle function at virtual address 0x004eca40.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned char DAT_005b0ab0;
extern unsigned char DAT_005b0bd0;
extern unsigned int page_choice_1;
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void FUN_004eca40(void)
{
    struct {
        unsigned char table[80];
        int pad;
        int local_c;
        int local_8;
    } s;

    s.local_8 = 0;
    page_choice_1 = 0;
    for (s.local_c = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        if (teams[s.local_c].control != 2) {
            s.table[page_choice_1 * 6 + 4] = (unsigned char)s.local_c;
            *(unsigned int *)(s.table + page_choice_1 * 6) =
                0xffffff - (unsigned int)teams[s.local_c].points;
            page_choice_1 = page_choice_1 + 1;
        }
    }
    qsort(s.table, page_choice_1, 6, compare_unsigned);
    for (s.local_c = 0; s.local_c < ((int)page_choice_1 + 0); s.local_c = s.local_c + 1) {
        *(unsigned char **)(&DAT_005b0bd0 + s.local_c * 4) =
            &teams[(unsigned int)s.table[s.local_c * 6 + 4]];
        (&DAT_005b0ab0)[s.local_c] = s.table[s.local_c * 6 + 4];
    }
}
