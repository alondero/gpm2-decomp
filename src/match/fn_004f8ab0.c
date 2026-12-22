// MATCH: exact
// Oracle function at virtual address 0x004f8ab0.

extern char DAT_0058ab30[];
extern int DAT_005b0204;
extern int memcpy();

int remember_window_place(int kind, int buffer)
{
    int the_result;
    int i;

    the_result = DAT_005b0204;
    for (i = 0; (DAT_005b0204 + 0) > i; i++) {
        if (*(int *)(DAT_0058ab30 + i * 0x14) == kind) {
            the_result = i;
            break;
        }
    }
    *(int *)(DAT_0058ab30 + the_result * 0x14) = kind;
    memcpy((int)(DAT_0058ab30 + the_result * 0x14 + 4), buffer, 0x10);
    if ((DAT_005b0204 + 0) == the_result) {
        DAT_005b0204++;
        if (DAT_005b0204 == 7) {
            DAT_005b0204 = 0;
        }
    }
    return the_result;
}
