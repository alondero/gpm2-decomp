// MATCH: exact
// Oracle function at virtual address 0x00504160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "transport.h"
#include "chassis.h"
#include "team.h"

extern unsigned char DAT_0069d25e;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char game_folder;
extern char s__s_DataFile_tmp_0071b918[];
int find_department_head(unsigned int kind, unsigned int team);
int send_file(unsigned int param_1, LPCSTR name, unsigned char param_3);
int sprintf();

void FUN_00504160(unsigned int param_1, int team, unsigned int param_3)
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

    sprintf(f.path, s__s_DataFile_tmp_0071b918, &game_folder);
    f.file = _lcreat(f.path, 0);
    _lwrite(f.file, (LPCCH)&team, 4);
    _lwrite(f.file, &teams[team], 0xe78);
    _lwrite(f.file, team_transport[team].taken, 0x62);
    _lwrite(f.file, chassis[team], 0x90);
    _lwrite(f.file, chassis[team][1].part, 0x90);
    _lwrite(f.file, chassis[team][2].part, 0x90);
    f.cursor = f.output;
    for (f.outer = 0; f.outer < 4; f.outer = f.outer + 1) {
        f.result = find_department_head(f.outer + 4, team);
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
    send_file(param_1, f.path, param_3);
}
