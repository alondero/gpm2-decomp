// MATCH: exact
// Oracle function at virtual address 0x00412720. Workflow: docs/MATCHING.md

extern int DAT_006dd4f4;
extern int DAT_0067d820;
int memcpy();

void FUN_00412720()
{
    int aa;
    int nn;

    aa = DAT_006dd4f4;
    nn = DAT_0067d820;
    memcpy(nn, aa, 0x47b80);
}
