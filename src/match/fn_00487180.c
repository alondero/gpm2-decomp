// MATCH: exact
// Oracle function at virtual address 0x00487180.

#include "testing.h"

typedef struct {
    char pad_0000[0x0006];
    short state_0006;
    char pad_0008[0x0014];
    short word_001c;
    short word_001e;
    char pad_0020[0x0002];
    short driver_0022;
    short team_0024;
    unsigned char seat_0026;
    char pad_0027[0x0001];
    short word_0028;
    char pad_002a[0x0034];
    unsigned char byte_005e;
    unsigned char byte_005f;
    unsigned char byte_0060;
    unsigned char byte_0061;
    char pad_0062[0x0002];
    short word_0064;
    char pad_0066[0x0012];
    short word_0078;
    char pad_007a[0x058c];
} Car487180;

typedef struct {
    short word_0000;
    short word_0002;
    char pad_0004[0x001a];
    short word_001e;
    char pad_0020[0x0042];
} Session487180;

typedef struct {
    short word_0000;
    short word_0002;
    short word_0004;
    short word_0006;
    short word_0008;
    short word_000a;
    short word_000c;
} Timing487180;

extern Car487180 *DAT_00638ba8;
extern Timing487180 DAT_00651250[];
extern Session487180 DAT_006515b6[];
extern short car_count;
extern short player_team;
int find_driver();
int car_cannot_start();

void set_up_session_cars()
{
    int pp;
    int i;

    i = 0;
    DAT_006515b6[player_team].word_0000 = 3;
    DAT_006515b6[player_team].word_0002 = DAT_006515b6[player_team].word_0000;
    DAT_006515b6[player_team].word_001e = 0;
    car_count = 0x27;
    for (; i < 0x27; i++) {
        DAT_00638ba8[i].team_0024 = i / 3;
        DAT_00638ba8[i].seat_0026 = i % 3;
        DAT_00638ba8[i].driver_0022 = find_driver(DAT_00638ba8[i].team_0024, DAT_00638ba8[i].seat_0026) - 1;
        DAT_00638ba8[i].word_0028 = 0;
        DAT_00638ba8[i].word_0064 = 0;
        DAT_00638ba8[i].word_0078 = 0;
        DAT_00638ba8[i].byte_005e = 0xff;
        DAT_00638ba8[i].byte_005f = 0xff;
        DAT_00638ba8[i].byte_0060 = 0xff;
        DAT_00638ba8[i].byte_0061 = 0xff;
        DAT_00638ba8[i].word_001c = 0x5a;
        pp = 0;
        if (DAT_00638ba8[i].team_0024 == test_results[0].team) {
            pp = 1;
        } else if (DAT_00638ba8[i].team_0024 == test_results[1].team) {
            pp = 1;
        } else if (DAT_00638ba8[i].team_0024 == test_results[2].team) {
            pp = 1;
        } else if (DAT_00638ba8[i].team_0024 == test_results[3].team) {
            pp = 1;
        }
        if (pp == 0 || car_cannot_start(i) == 0) {
            DAT_00638ba8[i].state_0006 = 0x8e;
        } else {
            DAT_00638ba8[i].state_0006 = 0x8d;
        }
        DAT_00651250[i].word_0000 = DAT_00638ba8[i].driver_0022;
        DAT_00651250[i].word_0002 = DAT_00638ba8[i].team_0024;
        DAT_00651250[i].word_0004 = 0;
        DAT_00651250[i].word_0006 = 0;
        DAT_00651250[i].word_0008 = 0;
        DAT_00651250[i].word_000a = 0;
        DAT_00651250[i].word_000c = 0;
    }
}
