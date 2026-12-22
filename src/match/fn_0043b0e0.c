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

void restore_original_names(void)
{
    int i;

    for (i = 0; i <= 0x4e; i = i + 1) {
        strcpy(&driver_names + i * 0x15, &DAT_0069e210 + i * 0x15);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&designer_names + i * 0x14, &DAT_006b6350 + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&engineer_names + i * 0x14, &DAT_006b1380 + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&mechanic_names + i * 0x14, &DAT_006b1fb0 + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&commercial_manager_names + i * 0x14, &DAT_006b7180 + i * 0x14);
    }
    for (i = 0; i < 0xe; i = i + 1) {
        strcpy(&team_names + i * 0x14, &DAT_0069e9d0 + i * 0x14);
    }
    for (i = 0; i < 0x10; i = i + 1) {
        strcpy(&engine_names + i * 0x14, &DAT_006b6210 + i * 0x14);
        strcpy(&manufacturer_names + i * 0x14, &DAT_006b3800 + i * 0x14);
    }
    for (i = 0; i < 0xd; i = i + 1) {
        strcpy((&manager_names)[i], &DAT_006b3690 + i * 0x14);
    }
}
