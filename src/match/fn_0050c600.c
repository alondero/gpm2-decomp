// MATCH: exact
// Oracle function at virtual address 0x0050c600.

#include "car.h"
#include "team.h"

typedef int code();

extern int network_player;
extern int network_mode;
extern short DAT_00651596;
extern short DAT_00651b0c;
extern char DAT_0066d3b6;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2a;
int FUN_00407550(void);
int FUN_004112e0(void);
unsigned int FUN_00487130(void);
int FUN_004875c0(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int FUN_00489dd0(unsigned int param_1, int param_2);
int FUN_004a2100(code *param_1);
int FUN_004a8f30(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_0050c940(int param_1, short param_2);
int FUN_0050ca80();

void FUN_0050c600(void)
{
    unsigned int local_10;
    unsigned int local_c;
    int local_8;

    DAT_0066d40a = 0;
    DAT_0067db2a = 1;
    if (FUN_004112e0() != 0) {
        FUN_004a2100(FUN_00407550);
    }
    DAT_00651596 = 0x23;
    DAT_00651b0c = DAT_00651596;
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        if ((teams[cars[local_8].team].control == 1) &&
            (cars[local_8].best_minutes == 9999) &&
            (cars[local_8].status < 8)) {
            if (!((cars[local_8].state != 0x87) &&
                (cars[local_8].state != 0x82) &&
                (cars[local_8].lap < cars[local_8].field_020))) {
            }
            else {
                if (!((cars[local_8].state != 8) &&
                    (cars[local_8].state != 0x85))) {
                }
                else {
                    if (!(DAT_0066d3b6 < 2)) {
                        FUN_0050ca80(local_8, FUN_00487130(), 0);
                    }
                    if (cars[local_8].fuel_laps < 5) {
                        cars[local_8].fuel_laps = 5;
                    }
                    FUN_00489aa0(cars[local_8].seat,
                        (int)cars[local_8].team);
                    FUN_00489dd0(cars[local_8].seat,
                        (int)cars[local_8].team);
                    FUN_0050c940(local_8, local_8 * 6 + 0x14);
                }
            }
        }
    }
    FUN_004a8f30(1);
    FUN_004875c0();
    if (((network_mode != 0) && (network_player == 0)) && ((DAT_0066e508 & 8) == 0)) {
        local_10 = 8;
        local_c = 0;
        send_packet(0x1d, 0, 0xfd, 0, &local_10, 8);
    }
}
