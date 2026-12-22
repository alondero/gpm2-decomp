// MATCH: exact
// Oracle function at virtual address 0x004d2150.

extern int DAT_0057b2e6;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006adb1e;
int FUN_004ce7e0(void);

void FUN_004d2150(void)
{
    DAT_0069c998 = DAT_0057b2e6;
    if (DAT_006adb1e == '\n') {
        DAT_0069c99c = 0x19;
    }
    else if (*(unsigned int *)(&DAT_0069f4ec + DAT_0069c998 * 0xe78) <= 0) {
        DAT_0069c99c = 0x18;
    }
    else {
        DAT_0069c99c = 0x39;
    }
    FUN_004ce7e0();
}
