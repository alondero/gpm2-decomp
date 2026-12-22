// MATCH: exact
// Oracle function at virtual address 0x004e54c0.

extern unsigned short DAT_005be7ea;
extern unsigned short DAT_005be7ec;
extern unsigned short DAT_005be7ee;
extern unsigned char DAT_005be7fa;
extern unsigned short high_score_count;

void clear_high_scores(void)
{
    int i;

    high_score_count = 0;
    for (i = 0; i <= 0xf; i = i + 1) {
        (&DAT_005be7ea)[i * 0x1e] = 0xff;
        (&DAT_005be7ec)[i * 0x1e] = 0;
        (&DAT_005be7ee)[i * 0x1e] = 0;
        (&DAT_005be7fa)[i * 0x3c] = 0;
    }
}
