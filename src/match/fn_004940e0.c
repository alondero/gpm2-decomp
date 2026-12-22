// MATCH: exact
// Oracle function at virtual address 0x004940e0.

#include "car.h"
#include "team.h"

extern int network_mode;
extern short DAT_00638cf0;
extern unsigned char DAT_00638d00;
extern unsigned short DAT_0066e508;
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
unsigned int FUN_0051ef20(int param_1);

unsigned int FUN_004940e0(unsigned int param_1)
{
    int local_c;
    int local_8;

    if ((FUN_0051ef20(param_1) != 0) && (cars[param_1].field_018 == 0)) {
        local_8 = (unsigned int)teams[cars[param_1].team].livery
            * 0x10 + (int)cars[param_1].heading;
        if ((DAT_0066e508 & 0x10) != 0) {
            if (cars[param_1].team != DAT_00638cf0) {
                local_c = 0;
                local_8 = cars[param_1].heading + 0x50;
                if ((network_mode != 0) &&
                    (teams[cars[param_1].team].control == 1)) {
                    local_c = 4;
                }
            }
            else {
                local_c = cars[param_1].seat + 1;
            }
        }
        if ((cars[param_1].track_position & 3) != 0) {
            draw_picture(local_8, (int)cars[param_1].x,
                (int)cars[param_1].y, 8, 8, &DAT_00638d00);
        }
        else {
            draw_picture(local_8, (int)cars[param_1].x,
                (int)cars[param_1].y, 8, 8, &DAT_00638d00 + 0x36b0);
        }
        if ((DAT_0066e508 & 0x10) != 0) {
            switch(local_c) {
            case 1:
                FUN_00407de0((int)cars[param_1].x,
                    (int)cars[param_1].y,
                    cars[param_1].x + 7,
                    cars[param_1].y + 7, 0xe0, 0xe0, 0);
                break;
            case 2:
                FUN_00407de0((int)cars[param_1].x,
                    (int)cars[param_1].y,
                    cars[param_1].x + 7,
                    cars[param_1].y + 7, 0xdc, 0xdc, 0);
                break;
            case 3:
                FUN_00407de0((int)cars[param_1].x,
                    (int)cars[param_1].y,
                    cars[param_1].x + 7,
                    cars[param_1].y + 7, 0xb, 0xb, 0);
                break;
            case 4:
                FUN_00407de0((int)cars[param_1].x,
                    (int)cars[param_1].y,
                    cars[param_1].x + 7,
                    cars[param_1].y + 7, 0x16, 0x16, 0);
                break;
            }
        }
        return 1;
    }
    else {
        return 0;
    }
}
