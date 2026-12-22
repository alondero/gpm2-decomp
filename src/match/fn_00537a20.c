// MATCH: exact
// Oracle function at virtual address 0x00537a20.

extern char DAT_0054ccb0[];
extern char DAT_0071c810[];
int strcmp();

int FUN_00537a20()
{
    int i;
    int j;

    for (j = 0; j < 0xd; j++) {
        for (i = 0; i < 4; i++) {
            if (strcmp((char *)&((short *)DAT_0054ccb0)[i * 35] + 0x18, &DAT_0071c810[j * 10]) == 0) {
                break;
            }
        }
        if (i == 4) {
            return j;
        }
    }
}
