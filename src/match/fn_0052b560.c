// MATCH: exact
// Oracle function at virtual address 0x0052b560.

#include "team.h"

extern int unused_0;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char text_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control_count;
int FUN_0052b6b0();
int FUN_0052b7e0();
void FUN_00405b30();
void FUN_00405c90();
void FUN_00406630();
void FUN_00406770();
void FUN_004f7d80();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void FUN_0052b560(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    mm = 0;
    DAT_0069c998 = DAT_0069c994;
    LoadStringA(app_instance, 0x277b, (char *)text_buffer, 0xff);
    gg = (int)text_buffer;
    FUN_00405b30(gg, 0x1e2, 0x170, 0, (int)FUN_0052b6b0, (int)FUN_0052b7e0);
    FUN_00405c90(2);
    for (pp = 0; pp < 0x1a; pp++) {
        jj = teams[pp >> 1].race_driver[pp & 1];
        if (jj >= 0) {
            if (jj == DAT_0069c994) {
                DAT_0069c998 = panel_control_count;
            }
            if (mm >= 0xd) {
                ww = (mm - 0xd) * 16;
            } else {
                ww = mm * 16;
            }
            FUN_00406630(jj, (mm < 0xd ? 0x23 : 0xf0) - 0xa, ww + 0x24, 0xc8, 0x10);
            mm++;
        }
    }
    FUN_00406770(0);
    FUN_004f7d80(0, main_window);
}
