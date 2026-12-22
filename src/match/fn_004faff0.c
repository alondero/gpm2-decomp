// MATCH: exact
// Oracle function at virtual address 0x004faff0.

#include "track.h"
#include "team.h"

extern char page_text;
extern short player_team;
extern char DAT_0071b600;
int draw_control(int control, unsigned int flags);
int draw_training_area(int redraw);
int sprintf();

void training_area_chosen(char param_1)
{
    if (param_1 != -1) {
        teams[player_team].training_area = param_1;
        draw_training_area(1);
        if (param_1 == 4) {
            sprintf((char *)&page_text + 0x1c2, &DAT_0071b600, (unsigned int)session_track.laps);
            draw_control(9, 0);
        }
    }
}
