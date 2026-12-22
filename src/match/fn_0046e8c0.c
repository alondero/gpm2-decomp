// MATCH: exact
// Oracle function at virtual address 0x0046e8c0.

unsigned int FUN_004ce400(unsigned int team, unsigned int seat, int component);
unsigned int FUN_004ce4c0(int component);

unsigned int FUN_0046e8c0(unsigned int team, unsigned int seat, int component)
{
    if (FUN_004ce4c0(component) == 0) {
        return 0;
    }
    if (component == 0xf) {
        return FUN_004ce400(team, seat, component);
    }
    return 1;
}
