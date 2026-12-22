// MATCH: exact
// Oracle function at virtual address 0x0043ae60.

extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e210;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069e9d0;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1380;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b1fb0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3690;
extern unsigned char DAT_006b3800;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_006b6210;
extern unsigned char DAT_006b6350;
extern unsigned char DAT_006b7180;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
char * FUN_00477ad0(char *param_1, char *param_2);
int strcpy();

void FUN_0043ae60(void)
{
    int local_8;

    for (local_8 = 0; local_8 <= 0x4e; local_8 = local_8 + 1) {
        strcpy(&DAT_0069e210 + local_8 * 0x15, &DAT_006b1620 + local_8 * 0x15);
        FUN_00477ad0(&DAT_0069e210 + local_8 * 0x15, &DAT_0069e210 + local_8 * 0x15);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b6350 + local_8 * 0x14, &DAT_006b10e0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b1380 + local_8 * 0x14, &DAT_006aceb0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b1fb0 + local_8 * 0x14, &DAT_0069dc50 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
        strcpy(&DAT_006b7180 + local_8 * 0x14, &DAT_006b30e0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        strcpy(&DAT_0069e9d0 + local_8 * 0x14, &DAT_0069e0f0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        strcpy(&DAT_006b6210 + local_8 * 0x14, &DAT_0069e890 + local_8 * 0x14);
        strcpy(&DAT_006b3800 + local_8 * 0x14, &DAT_006b60d0 + local_8 * 0x14);
    }
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        strcpy(&DAT_006b3690 + local_8 * 0x14, (&PTR_s_Flavio_Briatore_0071d168)[local_8]);
    }
}
