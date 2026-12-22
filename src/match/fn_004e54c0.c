// MATCH: exact
// Oracle function at virtual address 0x004e54c0.

extern unsigned short DAT_005be7ea;
extern unsigned short DAT_005be7ec;
extern unsigned short DAT_005be7ee;
extern unsigned char DAT_005be7fa;
extern unsigned short DAT_005beb80;

void FUN_004e54c0(void)
{
    int local_8;

    DAT_005beb80 = 0;
    for (local_8 = 0; local_8 <= 0xf; local_8 = local_8 + 1) {
        (&DAT_005be7ea)[local_8 * 0x1e] = 0xff;
        (&DAT_005be7ec)[local_8 * 0x1e] = 0;
        (&DAT_005be7ee)[local_8 * 0x1e] = 0;
        (&DAT_005be7fa)[local_8 * 0x3c] = 0;
    }
}
