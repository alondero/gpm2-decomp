// MATCH: exact
// Oracle function at virtual address 0x004a3d60.

extern int page_choice_1;
int FUN_004a3e80();

void FUN_004a3d60()
{
    page_choice_1 = 1;
    FUN_004a3e80();
}
