// MATCH: exact
// Oracle function at virtual address 0x00430c60.

extern unsigned char DAT_0069df06;
extern unsigned short _DAT_0069df06;
extern unsigned short _DAT_0069df46;
extern unsigned short _DAT_0069dfc6;
extern unsigned short _DAT_0069e006;
extern unsigned short _DAT_0069e066;
extern unsigned short _DAT_0069e086;
extern unsigned short _DAT_0069e0a6;

void FUN_00430c60(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        *(unsigned short *)(&DAT_0069df06 + local_8 * 0x20) = 1000;
    }
    _DAT_0069df06 = 0x5dc;
    _DAT_0069dfc6 = 0x578;
    _DAT_0069e066 = 0x514;
    _DAT_0069df46 = 0x514;
    _DAT_0069e086 = 0x514;
    _DAT_0069e0a6 = 0x514;
    _DAT_0069e006 = 0x44c;
}
