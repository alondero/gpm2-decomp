// MATCH: exact
// Oracle function at virtual address 0x004abed0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00651480;
extern unsigned char DAT_0066dc37;

void FUN_004abed0(void)
{
    struct frame {
        int valid;
        int scores [39];
        int inner;
        int outer;
        int temp;
        int order [39];
    } f;

    for (f.outer = 0; f.outer < 0x27; f.outer = f.outer + 1) {
        f.order[f.outer] = f.outer;
        if ((*(unsigned char *)(f.outer * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) ||
            ((unsigned int)*(unsigned char *)(f.outer * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37 + 0x14)) {
            f.valid = 1;
        }
        else {
            f.valid = 0;
        }
        if (!f.valid) {
            f.scores[f.outer] = -3;
        }
        else {
            f.scores[f.outer] = (int)*(short *)(f.outer * 0x606 + 4 + DAT_00638ba8);
        }
    }
    for (f.outer = 0; f.outer < 0x26; f.outer = f.outer + 1) {
        for (f.inner = 0; f.inner < 0x26; f.inner = f.inner + 1) {
            if (f.scores[f.inner] < f.scores[f.inner + 1]) {
                f.temp = f.scores[f.inner + 1];
                f.scores[f.inner + 1] = f.scores[f.inner];
                f.scores[f.inner] = f.temp;
                f.temp = f.order[f.inner + 1];
                f.order[f.inner + 1] = f.order[f.inner];
                f.order[f.inner] = f.temp;
                continue;
            }
        }
    }
    for (f.outer = 0; f.outer < 0x1a; f.outer = f.outer + 1) {
        *(short *)(&DAT_00651480 + f.outer * 2) = (short)f.order[f.outer];
    }
}
