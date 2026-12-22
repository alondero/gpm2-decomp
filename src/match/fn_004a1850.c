// MATCH: exact
// Oracle function at virtual address 0x004a1850.

void FUN_004f6460();
void FUN_004f5500();
void restore_window();

void FUN_004a1850()
{
    int aa;

    aa = 0;
    FUN_004f6460();
    FUN_004f5500();
    restore_window(0);
    return;
}
