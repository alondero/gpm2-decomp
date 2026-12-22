// MATCH: exact
// Oracle function at virtual address 0x0040d760.

#include "team.h"

extern short DAT_006dc7e0;
extern char DAT_006daf00[];
void FUN_00403460(char *, void *, int, char);

void FUN_0040d760()
{
    FUN_00403460("compicon.edy", DAT_006daf00, 0x400, teams[DAT_006dc7e0].logo);
}
