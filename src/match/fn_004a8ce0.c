// MATCH: exact
// Oracle function at virtual address 0x004a8ce0.

#include "team.h"

extern unsigned int page_choice_1;
int find_driver(unsigned int param_1, unsigned int param_2);
int stop_time_limit(void);
int FUN_004a3d80(void);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
int clear_events(void);
int add_event(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int start_events(void);

void FUN_004a8ce0(int param_1)
{
    struct {
        int part;
        int offer;
        int result;
    } f;

    f.result = 1;
    f.offer = 0;
    clear_events();
    if ((unsigned int)teams[param_1].absent == 0) {
        for (f.part = 0; f.part < 3; f.part = f.part + 1) {
            if (FUN_004a8dd0(param_1, f.part, (unsigned int *)&f.offer) == 0) {
                if (find_driver(param_1, f.part) != 0) {
                    add_event(10, param_1, 2, 10, f.part, f.offer, 0xffffffff);
                    f.result = 0;
                }
            }
        }
    }
    if (f.result != 0) {
        stop_time_limit();
        page_choice_1 = 0;
        FUN_004a3d80();
    }
    else {
        start_events();
    }
}
