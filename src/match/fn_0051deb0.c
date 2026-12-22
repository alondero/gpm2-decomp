// MATCH: exact
// Oracle function at virtual address 0x0051deb0.

extern short coverage_follows_focus;
extern short tv_coverage_teams[];
extern unsigned char coverage_flags[];
extern int DAT_0069eb3b[];
void add_hotspot();

void reset_tv_coverage(void)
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
        tv_coverage_teams[i] = mm;
    }
    i = 0;
    for (; i < 0x27; i++) {
        coverage_flags[i] = 7;
    }
    coverage_follows_focus = 1;
}
