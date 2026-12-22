// MATCH: exact
// Oracle function at virtual address 0x0042a010.

#include "team.h"

extern short DAT_006dc7e0;
extern char DAT_006e9328;
extern int DAT_00715ca4;
extern char s_Malcolm_Dugdale_00715f54[];
int FUN_00424860(void);
int strcpy();

void FUN_0042a010(void)
{
    strcpy((char *)(((char *)&teams[DAT_006dc7e0]) + 0x3c6), s_Malcolm_Dugdale_00715f54);
    teams[DAT_006dc7e0].contracts[0].ability = 0;
    DAT_006e9328 = 4;
    DAT_00715ca4 = 0;
    FUN_00424860();
}
