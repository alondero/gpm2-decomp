// MATCH: exact
// Oracle function at virtual address 0x004a7780. Written by tools/match_auto.py.

extern int DAT_00638ba8;
extern int DAT_0066e538;
extern int DAT_0066e53c;
extern int DAT_0067d820;
int FUN_004a3cf0();
int FUN_004a3d20();
int calloc();

void FUN_004a7780()
{
    FUN_004a3d20();
    FUN_004a3cf0();
    DAT_00638ba8 = calloc(0x27, 0x606);
    DAT_0066e53c = DAT_00638ba8;
    DAT_0067d820 = calloc(1, 0x47b80);
    DAT_0066e538 = DAT_0067d820;
}
