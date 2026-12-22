// MATCH: exact
// Oracle function at virtual address 0x0051deb0.

extern short DAT_00645fe4;
extern short DAT_0066d3c0[];
extern unsigned char DAT_0066e4e0[];
extern int DAT_0069eb3b[];
void add_hotspot();

void FUN_0051deb0(void)
{
    int p;
    int mm;
    int i;

    i = 0;
    for (; i < 3; i++) {
        mm = 0;
        add_hotspot(0, 0x52, i * 21 + 0x78, 0x258, 0x14);
        p = 0;
        for (; p < 0xd; p++) {
            if (*(unsigned char *)&DAT_0069eb3b[p * 926] == 1) {
                mm |= 1 << p;
            }
        }
        DAT_0066d3c0[i] = mm;
    }
    i = 0;
    for (; i < 0x27; i++) {
        DAT_0066e4e0[i] = 7;
    }
    DAT_00645fe4 = 1;
}
