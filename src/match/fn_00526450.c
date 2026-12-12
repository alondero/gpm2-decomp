// MATCH: exact
// Oracle function at virtual address 0x00526450. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern int DAT_00693078;
extern int DAT_006930b4;
extern unsigned char DAT_006dd4f8;
void FUN_0049d850();
int FUN_004087b0();
void FUN_004039a0();
void FUN_0044d6a0(int a1, int a2, int a3, int a4);

void FUN_00526450(int draw)
{
    int text;

    FUN_0049d850(DAT_006930b4 + 0x44,DAT_00693078 + 4,0x76,0x10);
    if (DAT_00645fe0 != 0) {
        DAT_006dd4f8 = 0xb;
    } else {
        DAT_006dd4f8 = 0x64;
    }
    text = FUN_004087b0(*(short *)(DAT_00638ba8 + DAT_00645fe2 * 0x606 + 0x22));
    FUN_004039a0(text,DAT_006930b4 + 0x44,DAT_00693078 + 4,0);
    if (draw != 0) {
        FUN_0044d6a0(DAT_006930b4 + 0x44,DAT_00693078 + 4,0x76,0x10);
    }
}
