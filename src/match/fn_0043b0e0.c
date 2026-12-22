// MATCH: exact
// Oracle function at virtual address 0x0043b0e0.

extern unsigned char mechanic_names;
extern unsigned char team_names;
extern unsigned char DAT_0069e210;
extern unsigned char engine_names;
extern unsigned char DAT_0069e9d0;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char DAT_006b1380;
extern unsigned char driver_names;
extern unsigned char DAT_006b1fb0;
extern unsigned char commercial_manager_names;
extern unsigned char DAT_006b3690;
extern unsigned char DAT_006b3800;
extern unsigned char manufacturer_names;
extern unsigned char DAT_006b6210;
extern unsigned char DAT_006b6350;
extern unsigned char DAT_006b7180;
extern unsigned char *manager_names;
int strcpy();

void FUN_0043b0e0(void)
{
    int local_8;

    for (local_8 = 0; local_8 <= 0x4e; local_8 = local_8 + 1) {
        strcpy(&driver_names + local_8 * 0x15, &DAT_0069e210 + local_8 * 0x15);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&designer_names + local_8 * 0x14, &DAT_006b6350 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&engineer_names + local_8 * 0x14, &DAT_006b1380 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&mechanic_names + local_8 * 0x14, &DAT_006b1fb0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&commercial_manager_names + local_8 * 0x14, &DAT_006b7180 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        strcpy(&team_names + local_8 * 0x14, &DAT_0069e9d0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        strcpy(&engine_names + local_8 * 0x14, &DAT_006b6210 + local_8 * 0x14);
        strcpy(&manufacturer_names + local_8 * 0x14, &DAT_006b3800 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        strcpy((&manager_names)[local_8], &DAT_006b3690 + local_8 * 0x14);
    }
}
