// MATCH: exact
// Oracle function at virtual address 0x004c59e0.

extern int DAT_00638ba8;
extern unsigned char DAT_00645dda;
extern char DAT_00647460[];
extern char DAT_0069cbb0[];
extern short DAT_0069cebc;
struct block_26 { char bytes[26]; };

void FUN_004c59e0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        char local_1c[28];
    } _f;
#pragma pack(pop)

    _f.local_20 = 0;
    _f.local_24 = 0;
    if (DAT_00645dda > 0x1a) {
        DAT_00645dda = 0x1a;
    }
    for (; _f.local_20 < 0x27; _f.local_20++) {
        if (*(short *)(_f.local_20 * 0x606 + DAT_00638ba8 + 0x24) == param_1) {
            for (_f.local_24 = 0; _f.local_24 < 0x27; _f.local_24++) {
                if ((*(short *)(_f.local_24 * 0x606 + DAT_00638ba8 + 0xc) + 0) > *(short *)(_f.local_20 * 0x606 + DAT_00638ba8 + 0xc) && *(unsigned char *)(_f.local_24 * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                    (*(short *)(_f.local_24 * 0x606 + DAT_00638ba8 + 0xc))--;
                }
            }
            for (_f.local_24 = 0; DAT_0069cebc - 1 > _f.local_24; _f.local_24++) {
                if (*(short *)(DAT_0069cbb0 + _f.local_24 * 0x1a) == _f.local_20) {
                    *(struct block_26 *)_f.local_1c = *(struct block_26 *)(DAT_0069cbb0 + _f.local_24 * 0x1a);
                    *(struct block_26 *)(DAT_0069cbb0 + _f.local_24 * 0x1a) = *(struct block_26 *)(DAT_0069cbb0 + (_f.local_24 + 1) * 0x1a);
                    *(struct block_26 *)(DAT_0069cbb0 + (_f.local_24 + 1) * 0x1a) = *(struct block_26 *)_f.local_1c;
                }
            }
            *(short *)(_f.local_20 * 0x606 + DAT_00638ba8 + 0xc) = DAT_00645dda - 1;
            *(short *)(_f.local_20 * 0x606 + DAT_00638ba8 + 6) = 0x82;
            *(char *)(DAT_00647460 + _f.local_20) = 0x46;
        }
    }
}
