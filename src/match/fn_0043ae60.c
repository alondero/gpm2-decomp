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
char * trim_name(char *name, char *trimmed);
int strcpy();

void keep_original_names(void)
{
    int i;

    for (i = 0; i <= 0x4e; i = i + 1) {
        strcpy(&DAT_0069e210 + i * 0x15, &driver_names + i * 0x15);
        trim_name(&DAT_0069e210 + i * 0x15, &DAT_0069e210 + i * 0x15);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&DAT_006b6350 + i * 0x14, &designer_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&DAT_006b1380 + i * 0x14, &engineer_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&DAT_006b1fb0 + i * 0x14, &mechanic_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&DAT_006b7180 + i * 0x14, &commercial_manager_names + i * 0x14);
    }
    for (i = 0; i < 0xe; i = i + 1) {
        strcpy(&DAT_0069e9d0 + i * 0x14, &team_names + i * 0x14);
    }
    for (i = 0; i < 0x10; i = i + 1) {
        strcpy(&DAT_006b6210 + i * 0x14, &engine_names + i * 0x14);
        strcpy(&DAT_006b3800 + i * 0x14, &manufacturer_names + i * 0x14);
    }
    for (i = 0; i < 0xd; i = i + 1) {
        strcpy(&DAT_006b3690 + i * 0x14, (&manager_names)[i]);
    }
}
