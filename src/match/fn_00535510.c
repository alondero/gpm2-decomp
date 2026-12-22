// MATCH: exact
// Oracle function at virtual address 0x00535510.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef void *HDDEDATA;

extern int dde_queue[];
extern int DAT_005498f0[];
extern int dde_queue_machine[];
extern int dde_queue_data[];
extern int dde_queue_size[];
extern unsigned char race_speed;
extern unsigned char session_type;
extern int dde_queue_length;
int update_race_panel(unsigned int mask, unsigned int now);
int FUN_00535760(int param_1, int param_2, int param_3, int param_4);
void FUN_00535a00(void);
int FUN_00535b30(int param_1);

void FUN_00535510(int param_1, char *param_2, int param_3)
{
    char *local_4;

    local_4 = param_2 + 1;
    switch(*(int *)(local_4 + 2)) {
    case 0x3b:
    case 0x43:
    case 0x4c:
    case 0x52:
    case 0x8a:
    case 0xfe:
        if (FUN_00535760(param_1, *(int *)(local_4 + 2), (int)param_2, param_3) != 0) {
            return;
        }
        break;
    }
LAB_00535666:
    dde_queue_size[dde_queue_length] = param_3;
    dde_queue_data[dde_queue_length] = (int)param_2;
    dde_queue_machine[dde_queue_length] = param_1;
    DAT_005498f0[dde_queue_length] = *(int *)(local_4 + 2);
    dde_queue[dde_queue_length] = FUN_00535b30(dde_queue_length);
    if (dde_queue[dde_queue_length] != 0) {
        dde_queue_length = dde_queue_length + 1;
        if (dde_queue_length >= 1000) {
            dde_queue_length = dde_queue_length - 1;
        }
        if (0x19 < dde_queue_length) {
            FUN_00535a00();
            if (session_type != 0) {
                race_speed = 8;
                update_race_panel(0x20, 1);
            }
        }
    }
    else {
        FUN_00535a00();
        if (session_type != 0) {
            race_speed = 8;
            update_race_panel(0x20, 1);
        }
    }
}
