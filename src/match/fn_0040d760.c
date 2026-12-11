// MATCH: exact
// Oracle function at virtual address 0x0040d760. Workflow: docs/MATCHING.md

extern short DAT_006dc7e0;
extern unsigned char DAT_0069eb32[];
extern char DAT_006daf00[];
void FUN_00403460(char *, void *, int, char);

void FUN_0040d760()
{
    FUN_00403460("compicon.edy", DAT_006daf00, 0x400, DAT_0069eb32[DAT_006dc7e0 * 3704]);
}
