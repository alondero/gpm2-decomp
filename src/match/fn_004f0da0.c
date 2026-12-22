// MATCH: exact
// Oracle function at virtual address 0x004f0da0.

int FUN_004f0df0(char);

int FUN_004f0da0(char tyre_supplier)
{
    int pp;

    pp = FUN_004f0df0(tyre_supplier);
    if (pp >= 5) {
        return 0x10;
    } else {
        return (5 - pp) * 2 + 0x10;
    }
}
