// MATCH: exact
// Oracle function at virtual address 0x005115b0.

int FUN_004ce400();

int FUN_005115b0(int team, int seat, int component)
{
    if (component == 9 || component == 8 || component == 0xa || component == 0x10) {
        return 0;
    } else {
        return FUN_004ce400(team, seat, component);
    }
}
