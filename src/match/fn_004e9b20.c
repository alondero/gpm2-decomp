// MATCH: exact
// Oracle function at virtual address 0x004e9b20.

extern char DAT_0069f2a6;
extern unsigned char DAT_0069f61c;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;

void FUN_004e9b20(void)
{
    int local_14c;
    int local_148;
    unsigned int auStack_144 [78];
    int local_c;
    int local_8;

    for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
        auStack_144[local_14c] = (unsigned int)*(unsigned short *)(&DAT_0069f61c + local_14c * 0xe78);
    }
    local_148 = 0;
    while (local_148 < 0xd) {
        local_c = 0;
        for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
            if ((int)local_c < (int)auStack_144[local_14c]) {
                local_c = auStack_144[local_14c];
            }
        }
        local_8 = local_148;
        for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
            if (auStack_144[local_14c] == local_c) {
                (&DAT_0069f2a6)[local_14c * 0xe78] = (unsigned char)local_148;
                auStack_144[local_14c] = 0xffffffff;
                local_8 = local_8 + 1;
            }
        }
        local_148 = local_8;
    }
    for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
        auStack_144[local_14c] = (unsigned int)*(unsigned short *)(&DAT_006adb5a + local_14c * 0xae);
    }
    local_148 = 0;
    while (local_148 < 0x4e) {
        local_c = 0;
        for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
            if ((int)local_c < (int)auStack_144[local_14c]) {
                local_c = auStack_144[local_14c];
            }
        }
        local_8 = local_148;
        for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
            if (auStack_144[local_14c] == local_c) {
                (&DAT_006adb58)[local_14c * 0xae] = (unsigned char)local_148;
                auStack_144[local_14c] = 0xffffffff;
                local_8 = local_8 + 1;
            }
        }
        local_148 = local_8;
    }
}
