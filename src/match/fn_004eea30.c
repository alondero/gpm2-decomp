// MATCH: exact
// Oracle function at virtual address 0x004eea30.

extern int DAT_005b03e0;
void free_memory_dc();

void FUN_004eea30()
{
    if (DAT_005b03e0 != 0) {
        free_memory_dc(DAT_005b03e0);
    }
}
