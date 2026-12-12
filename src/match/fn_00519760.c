// MATCH: exact
// Oracle function at virtual address 0x00519760. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
extern unsigned char DAT_00715080;
void FUN_00480420();
void FUN_004875a0();

void FUN_00519760()
{
    if (DAT_0057b2ee != 0) {
        DAT_00715080 = 0xff;
    }
    FUN_00480420();
    if (DAT_0066dc37 == 5 && DAT_0067db2b == 0) {
    } else {
        FUN_004875a0();
    }
}
