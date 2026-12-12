// MATCH: exact
// Oracle function at virtual address 0x005117d0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0065160e[];
void FUN_00511670();

void FUN_005117d0()
{
    struct {
        unsigned char counter;
        unsigned char pad[3];
        unsigned char values[16];
    } aa;

    aa.counter = 0;
    FUN_00511670(6,aa.values);
    for (; aa.counter < 0xd; aa.counter++) {
        DAT_0065160e[aa.values[aa.counter] * 0x62] = aa.counter * 5;
    }
}
