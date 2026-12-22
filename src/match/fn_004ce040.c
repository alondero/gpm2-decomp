// MATCH: exact
// Oracle function at virtual address 0x004ce040.

#include "track.h"
#include "team.h"

extern unsigned char DAT_006b2e32;
unsigned int FUN_0047e350(int team, unsigned int param_2);
int FUN_0047e590(int team, int param_2, int param_3);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);

void FUN_004ce040(void)
{
    struct {
        int team;
        int i;
        int j;
        int iVar1;
    } s;

    for (s.team = 0; s.team < 0xd; s.team = s.team + 1) {
        if (teams[s.team].control == 1) {
            for (s.j = 0; s.j < 0x1a; s.j = s.j + 1) {
                if (*(short *)(&DAT_006b2e32 + s.j * 0x1a) == current_track.country) {
                    if (FUN_0047e350(s.team, s.j, 1) == 1) {
                        for (s.i = 0; s.i < 0x16; s.i = s.i + 1) {
                            if (teams[s.team].sponsor[s.i] == 0xff) {
                                s.iVar1 = FUN_0047e590(s.team, s.j, s.i) / 0x14;
                                s.iVar1 = s.iVar1 * 1000;
                                s.iVar1 = s.iVar1 / 1000;
                                if (1000 < s.iVar1) {
                                    send_mail(s.team, 0, 4, 0, s.j, s.i, s.iVar1, 1, 0xffffffff);
                                    s.i = 0x1e;
                                    s.j = 0x1a;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
