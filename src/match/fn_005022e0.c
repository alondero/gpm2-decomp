// MATCH: exact
// Oracle function at virtual address 0x005022e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_006515b0;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b4780;

void FUN_005022e0(LPCSTR name)
{
    struct frame {
        unsigned char buffer [24];
        unsigned char *buffer_2;
        int assistant;
        int i;
        unsigned int local_c;
        HFILE file;
    } f;

    f.file = _lopen(name, 0);
    if (f.file != -1) {
        _lread(f.file, &f.local_c, 4);
        _lread(f.file, &teams[f.local_c], 0xe78);
        _lread(f.file, &DAT_006515b0 + f.local_c * 0x62, 0x62);
        _lread(f.file, chassis[f.local_c], 0x90);
        _lread(f.file, (LPVOID)(((char *)chassis[f.local_c]) + 0x90), 0x90);
        _lread(f.file, (LPVOID)(((char *)chassis[f.local_c]) + 0x120), 0x90);
        _lread(f.file, f.buffer, 0x18);
        f.buffer_2 = f.buffer;
        for (f.i = 0; f.i < 4; f.i = f.i + 1) {
            f.local_c = (unsigned int)*f.buffer_2;
            f.buffer_2 = f.buffer_2 + 1;
            switch(f.i) {
            case 0:
                for (f.assistant = 0; f.assistant < 5; f.assistant = f.assistant + 1) {
                    designers[f.local_c].assistants[f.assistant] = (unsigned short)*f.buffer_2;
                    f.buffer_2 = f.buffer_2 + 1;
                }
                break;
            case 1:
                for (f.assistant = 0; f.assistant < 5; f.assistant = f.assistant + 1) {
                    engineers[f.local_c].assistants[f.assistant] = (unsigned short)*f.buffer_2;
                    f.buffer_2 = f.buffer_2 + 1;
                }
                break;
            case 2:
                for (f.assistant = 0; f.assistant < 5; f.assistant = f.assistant + 1) {
                    mechanics[f.local_c].assistants[f.assistant] = (unsigned short)*f.buffer_2;
                    f.buffer_2 = f.buffer_2 + 1;
                }
                break;
            case 3:
                for (f.assistant = 0; f.assistant < 5; f.assistant = f.assistant + 1) {
                    commercial_managers[f.local_c].assistants[f.assistant] = (unsigned short)*f.buffer_2;
                    f.buffer_2 = f.buffer_2 + 1;
                }
                break;
            }
        }
        _lclose(f.file);
    }
}
