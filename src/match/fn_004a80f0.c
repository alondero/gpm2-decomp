// MATCH: exact
// Oracle function at virtual address 0x004a80f0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "car.h"
#include "chassis.h"

extern char car_incident;
int FUN_005115b0(int param_1, int param_2, int param_3);
int rand();

void FUN_004a80f0(void)
{
#pragma pack(push, 1)
    struct {
        int flag;
        int counter;
        int random;
        char *row;
    } f;
#pragma pack(pop)

    for (f.counter = 0; f.counter < 0x27; f.counter = f.counter + 1) {
        if ((cars[f.counter].status == 5) ||
            (cars[f.counter].status == 0x19)) {
            f.flag = 1;
        }
        else {
            f.flag = 0;
        }
        if ((f.flag) && ((&car_incident)[f.counter] != 0)) {
            f.row = &chassis[cars[f.counter].team][0].part[(unsigned int)cars[f.counter].seat * 0x90 * 1];
            switch((&car_incident)[f.counter]) {
            case 4:
                do {
                    f.random = (rand() * 0x13) / 0x7fff;
                } while (FUN_005115b0((int)cars[f.counter].team,
                    cars[f.counter].seat, f.random) == 0);
                *(short *)(f.row + f.random * 2 + 0x2e) = 0;
                break;
            case 5:
                *(short *)(f.row + 0x34) = 0;
                break;
            case 7:
                *(short *)(f.row + 0x2e) = 0;
                break;
            case 8:
                *(short *)(f.row + 0x3c) = 0;
                break;
            case 9:
                *(short *)(f.row + 0x32) = 0;
                break;
            case 0xf:
                *(short *)(f.row + 0x36) = 0;
                break;
            }
        }
    }
}
