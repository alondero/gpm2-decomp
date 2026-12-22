// MATCH: exact
// Oracle function at virtual address 0x0042a010.

#include "team.h"

extern short player_team;
extern char staff_kind;
extern int DAT_00715ca4;
extern char s_Malcolm_Dugdale_00715f54[];
int show_letter_page(void);
int strcpy();

void show_test_letter(void)
{
    strcpy((char *)(((char *)&teams[player_team]) + 0x3c6), s_Malcolm_Dugdale_00715f54);
    teams[player_team].contracts[0].ability = 0;
    staff_kind = 4;
    DAT_00715ca4 = 0;
    show_letter_page();
}
