// MATCH: exact
// Oracle function at virtual address 0x004f1c20.

int FUN_004f0df0(char);

int FUN_004f1c20(char tyre_supplier)
{
    int aa;

    aa = FUN_004f0df0(tyre_supplier);
    return (4 - aa) * 2 + 0x10;
}
