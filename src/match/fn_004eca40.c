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
        int team;
        int local_8;
    } s;

    s.local_8 = 0;
    page_choice_1 = 0;
    for (s.team = 0; s.team < 0xd; s.team = s.team + 1) {
        if (teams[s.team].control != 2) {
            s.table[page_choice_1 * 6 + 4] = (unsigned char)s.team;
            *(unsigned int *)(s.table + page_choice_1 * 6) =
                0xffffff - (unsigned int)teams[s.team].points;
            page_choice_1 = page_choice_1 + 1;
        }
    }
    qsort(s.table, page_choice_1, 6, compare_unsigned);
    for (s.team = 0; s.team < ((int)page_choice_1 + 0); s.team = s.team + 1) {
        *(unsigned char **)(&DAT_005b0bd0 + s.team * 4) =
            &teams[(unsigned int)s.table[s.team * 6 + 4]];
        (&DAT_005b0ab0)[s.team] = s.table[s.team * 6 + 4];
    }
}
