// MATCH: exact
// Oracle function at virtual address 0x0052e2d0.

#include "car.h"

extern int network_player;
extern int network_players;
extern int network_mode;
extern int DAT_00638ba8;
extern unsigned char DAT_0064604f;
extern char DAT_00662c80;
extern unsigned char session_type;
int FUN_004a0a20(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_0052e2d0(void)
{
    struct frame {
        int local_174;
        unsigned char local_170;
        unsigned char local_16f [351];
        unsigned char *local_10;
        int local_c;
        unsigned char *local_8;
    } f;

    f.local_10 = f.local_16f;
    if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
        f.local_170 = 0;
        for (f.local_174 = 0; f.local_174 < 0x1a; f.local_174 = f.local_174 + 1) {
            f.local_c = FUN_004a0a20(f.local_174);
            if (cars[f.local_c].position == f.local_174) {
                f.local_8 = &DAT_00662c80 +
                    f.local_c * 0x438 +
                    ((unsigned int)cars[f.local_c].lap - 1) * 3 * 4;
                *f.local_10 = (unsigned char)f.local_c;
                f.local_10 = f.local_10 + 1;
                *f.local_10 = *(unsigned char *)(f.local_c * 0x606 + 0x1a + DAT_00638ba8);
                f.local_10 = f.local_10 + 1;
                *f.local_10 = cars[f.local_c].lap;
                f.local_10 = f.local_10 + 1;
                if ((*(short *)(f.local_8 + 4) == *(short *)(f.local_8 + 6)) &&
                    ((*(short *)(f.local_8 + 4) == 0 && (1 < cars[f.local_c].lap))))
                {
                    *f.local_10 = 0x85;
                    f.local_10 = f.local_10 + 1;
                }
                else {
                    *f.local_10 = *(unsigned char *)(f.local_c * 0x606 + 6 + DAT_00638ba8);
                    f.local_10 = f.local_10 + 1;
                }
                *f.local_10 = f.local_8[2];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8[4];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8[6];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = f.local_8[8];
                f.local_10 = f.local_10 + 1;
                *f.local_10 = (char)(*(short *)(f.local_8 + 8) >> 8);
                f.local_10 = f.local_10 + 1;
                f.local_170++;
            }
            else {
                goto first_scan_done;
            }
        }
    first_scan_done:
        for (f.local_174 = 1; (network_players + 0) > f.local_174; f.local_174 = f.local_174 + 1) {
            if ((((unsigned int)DAT_0064604f + 0) & (1 << *(&f.local_174))) != 0) {
                send_packet(0x43, 0, f.local_174, 0, &f.local_170, (int)f.local_10 - (int)&f.local_170);
            }
        }
    }
}
