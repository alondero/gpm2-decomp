// MATCH: exact
// Oracle function at virtual address 0x00462c10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char text_buffer;
extern short player_team;
extern int app_instance;
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int sprintf();

void FUN_00462c10(unsigned int param_1)
{
    struct {
        int address;
        int value;
        char buffer[100];
    } local_6c;

    local_6c.value = (int)teams[player_team].line_share[0].overall;
    FUN_00476150(0x14, 0x7c, 100, 0x10, 100 - teams[player_team].line_share[0].overall, 100, 4);
    LoadStringA(app_instance, 0x1d80, &text_buffer, 0xff);
    local_6c.address = (int)&text_buffer;
    sprintf(local_6c.buffer, local_6c.address, 100 - local_6c.value, local_6c.value);
    FUN_004433b0(local_6c.buffer, 0x14, 0x69, 200, 0);
    if (param_1 != 0) {
        show_area(0x14, 0x69, 200, 0x29);
    }
}
