// MATCH: exact
// Oracle function at virtual address 0x0050beb0. Workflow: docs/MATCHING.md

extern char DAT_0066dc37;
void FUN_004f4b30();
void FUN_0050bf00();
void FUN_0050add0();

void FUN_0050beb0()
{
    unsigned char pp;

    FUN_004f4b30();
    pp = DAT_0066dc37;
    DAT_0066dc37++;
    if (pp >= 5) {
        FUN_0050bf00();
    } else {
        FUN_0050add0(0);
    }
}
