// MATCH: exact
// Oracle function at virtual address 0x00537a20. Workflow: docs/MATCHING.md

extern char DAT_0054ccb0[];
extern char DAT_0071c810[];
int strcmp();

int FUN_00537a20()
{
    int pp;
    int mm;

    for (mm = 0; mm < 0xd; mm++) {
        for (pp = 0; pp < 4; pp++) {
            if (strcmp((char *)&((short *)DAT_0054ccb0)[pp * 35] + 0x18,&DAT_0071c810[mm * 10]) == 0) {
                break;
            }
        }
        if (pp == 4) {
            return mm;
        }
    }
}
