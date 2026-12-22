// MATCH: exact
// Oracle function at virtual address 0x00431000.

extern unsigned char DAT_0069d252;
extern unsigned char DAT_0069f2a5;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb36;
extern unsigned char DAT_006b3d42;

void FUN_00431000(void)
{
    struct {
        int row;
        int value;
    } f;

    for (f.row = 0; f.row < 0xe; f.row = f.row + 1) {
        f.value = (unsigned int)(unsigned char)(&DAT_0069f2a6)[f.row * 0xe78];
        if (f.value <= 2) {
            (&DAT_0069f2a5)[f.row * 0xe78] = 4;
        }
        else if (f.value <= 9) {
            (&DAT_0069f2a5)[f.row * 0xe78] = 3;
        }
        else {
            (&DAT_0069f2a5)[f.row * 0xe78] = 2;
        }
    }
    for (f.row = 0; f.row < 0x20; f.row = f.row + 1) {
        *(unsigned short *)(&DAT_006b3d42 + f.row * 0x4c) = 4;
        *(unsigned short *)(&DAT_006ac4f2 + f.row * 0x4c) = 4;
        *(unsigned short *)(&DAT_006ad162 + f.row * 0x4c) = 4;
        *(unsigned short *)(&DAT_0069d252 + f.row * 0x4e) = 4;
    }
    for (f.row = 0; f.row < 0x4e; f.row = f.row + 1) {
        f.value = (unsigned int)(unsigned char)(&DAT_0069f2a8)[(unsigned int)(unsigned char)(&DAT_006adb21)[f.row * 0xae] * 0xe78];
        if (f.value < 3) {
            (&DAT_006adb36)[f.row * 0xae] = 4;
        }
        else if (f.value < 7) {
            (&DAT_006adb36)[f.row * 0xae] = 3;
        }
        else {
            (&DAT_006adb36)[f.row * 0xae] = 2;
        }
    }
}
