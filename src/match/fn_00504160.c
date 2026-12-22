// MATCH: exact
// Oracle function at virtual address 0x00504160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_006515b0;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_006dd3f0;
extern char s__s_DataFile_tmp_0071b918[];
int FUN_004415c0(unsigned int param_1, unsigned int param_2);
int FUN_005068a0(unsigned int param_1, LPCSTR param_2, unsigned char param_3);
int sprintf();

void FUN_00504160(unsigned int param_1, int param_2, unsigned int param_3)
{
    struct {
        CHAR output[24];
        int outer;
        int result;
        HFILE file;
        CHAR *cursor;
        char path[100];
        int inner;
    } f;

    sprintf(f.path, s__s_DataFile_tmp_0071b918, &DAT_006dd3f0);
    f.file = _lcreat(f.path, 0);
    _lwrite(f.file, (LPCCH)&param_2, 4);
    _lwrite(f.file, &DAT_0069eb30 + param_2 * 0xe78, 0xe78);
    _lwrite(f.file, &DAT_006515b0 + param_2 * 0x62, 0x62);
    _lwrite(f.file, &DAT_006b4780 + param_2 * 0x1b0, 0x90);
    _lwrite(f.file, &DAT_006b4780 + param_2 * 0x1b0 + 0x90, 0x90);
    _lwrite(f.file, &DAT_006b4780 + param_2 * 0x1b0 + 0x120, 0x90);
    f.cursor = f.output;
    for (f.outer = 0; f.outer < 4; f.outer = f.outer + 1) {
        f.result = FUN_004415c0(f.outer + 4, param_2);
        *f.cursor = (CHAR)f.result;
        f.cursor = f.cursor + 1;
        switch(f.outer) {
        case 0:
            for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
                *f.cursor = (&DAT_006b3d4c)[f.result * 0x13 * 4 + f.inner * 2];
                f.cursor = f.cursor + 1;
            }
            break;
        case 1:
            for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
                *f.cursor = (&DAT_006ac4fc)[f.result * 0x13 * 4 + f.inner * 2];
                f.cursor = f.cursor + 1;
            }
            break;
        case 2:
            for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
                *f.cursor = (&DAT_006ad16c)[f.result * 0x13 * 4 + f.inner * 2];
                f.cursor = f.cursor + 1;
            }
            break;
        case 3:
            for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
                *f.cursor = (&DAT_0069d25e)[f.inner * 2 + f.result * 0x4e];
                f.cursor = f.cursor + 1;
            }
        default:
            break;
        }
    }
    _lwrite(f.file, f.output, 0x18);
    _lclose(f.file);
    FUN_005068a0(param_1, f.path, param_3);
}
