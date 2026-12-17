// MATCH: exact
// Oracle function at virtual address 0x004d7160. Workflow: docs/MATCHING.md

extern int DAT_006e8ed0;
extern int DAT_006dc704;
extern unsigned char DAT_00705cf0;
void FUN_0040b0a0();
void FUN_004b3bb0();
void FUN_00403340();
void FUN_004d71a0();

void FUN_004d7160()
{
    FUN_0040b0a0();
    return;
    FUN_004b3bb0();
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340("handfont.edy", (int)&DAT_00705cf0, 0xe000);
    FUN_004d71a0();
}
