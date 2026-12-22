// MATCH: exact
// Oracle function at virtual address 0x004a3cf0.

extern unsigned int DAT_0066e538;
int free();

void FUN_004a3cf0(void)
{
    if (DAT_0066e538 != (void *)0x0) {
        free(DAT_0066e538);
        DAT_0066e538 = (void *)0x0;
    }
}
