// MATCH: exact
// Oracle function at virtual address 0x004d65c0. Workflow: docs/MATCHING.md

void FUN_00506c40();
void FUN_004d6600();

void FUN_004d65c0()
{
    int aa;

    aa = 4;
    FUN_00506c40(0xfc, 0, 0xfe, 0, &aa, 4);
    FUN_004d6600();
}
