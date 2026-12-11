// MATCH: exact
// Oracle function at virtual address 0x00412760. Workflow: docs/MATCHING.md

extern int DAT_006b75f0;
extern int DAT_006dd4f4;
int memcpy();

void FUN_00412760()
{
    int aa;
    int nn;

    aa = DAT_006b75f0;
    nn = DAT_006dd4f4;
    memcpy(nn, aa, 0x47b80);
}
