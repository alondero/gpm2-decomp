// MATCH: exact
// Oracle function at virtual address 0x0043ae60.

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
char * trim_name(char *param_1, char *param_2);
int strcpy();

void FUN_0043ae60(void)
{
    int local_8;

    for (local_8 = 0; local_8 <= 0x4e; local_8 = local_8 + 1) {
        strcpy(&DAT_0069e210 + local_8 * 0x15, &driver_names + local_8 * 0x15);
        trim_name(&DAT_0069e210 + local_8 * 0x15, &DAT_0069e210 + local_8 * 0x15);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b6350 + local_8 * 0x14, &designer_names + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b1380 + local_8 * 0x14, &engineer_names + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b1fb0 + local_8 * 0x14, &mechanic_names + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b7180 + local_8 * 0x14, &commercial_manager_names + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        strcpy(&DAT_0069e9d0 + local_8 * 0x14, &team_names + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        strcpy(&DAT_006b6210 + local_8 * 0x14, &engine_names + local_8 * 0x14);
        strcpy(&DAT_006b3800 + local_8 * 0x14, &manufacturer_names + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        strcpy(&DAT_006b3690 + local_8 * 0x14, (&manager_names)[local_8]);
    }
}
