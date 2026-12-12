// MATCH: exact
// Oracle function at virtual address 0x0052b420. Workflow: docs/MATCHING.md

extern int DAT_0069c994;
extern int DAT_0069f621[];
void FUN_0052b4d0();

void FUN_0052b420(int step)
{
    struct {
        int result;
        int value;
        int pp;
    } s;

    s.value = DAT_0069c994;
    for (s.pp = 0; s.pp < 0x1a; s.pp++) {
        s.value += step;
        if (s.value < 0) {
            s.value = 0x26;
        } else if (s.value >= 0x27) {
            s.value = 0;
        }
        s.result = ((signed char *)&DAT_0069f621[(s.value / 3) * 926])[s.value % 3];
        if (s.result >= 0) {
            FUN_0052b4d0(s.result);
            break;
        }
    }
}
