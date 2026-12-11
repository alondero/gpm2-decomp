// MATCH: exact
// Oracle function at virtual address 0x004b2d90. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
extern int DAT_005caf50;
extern int DAT_0061b238;
int __stdcall waveOutOpen(int, int, int, int, int, int);

void FUN_004b2d90()
{
    waveOutOpen(&DAT_0061b238, 0, &DAT_005caf50, DAT_006e932c, 0, 0x10000);
    return;
}
