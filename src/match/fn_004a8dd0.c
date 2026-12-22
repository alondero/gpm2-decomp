// MATCH: exact
// Oracle function at virtual address 0x004a8dd0.

extern char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern unsigned char DAT_006b4794;
extern unsigned char part_count;
int FUN_00459eb0(int param_1, int param_2);
unsigned char * part_name(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned char * newest_part(int param_1, int param_2);

int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3)
{
    struct frame {
        int counter;
        int valid;
        int lap;
        unsigned int bits;
    } f;

    f.bits = (unsigned int)*(unsigned short *)(&DAT_006b4794 + (param_2 * 0x90 + sizeof(char) - 1) + param_1 * 0x1b0) & banned_driver_aids;
    if (f.bits != 0) {
        f.valid = 0;
    }
    else {
        f.valid = 1;
    }
    for (f.counter = 0; f.counter < 0x13; f.counter = f.counter + 1) {
        part_name(param_1, param_2, f.counter, 0, &f.lap);
        if ((unsigned char)(&part_count)[f.counter] - 1 == f.lap) {
            f.lap = newest_part(param_1, f.counter);
        }
        if (*(char *)((int)&newest_legal_part + f.counter) < f.lap) {
            f.valid = 0;
            f.bits = f.bits | 1 << (f.counter + 9);
        }
    }
    if (FUN_00459eb0(param_1, param_2) < minimum_weight) {
        f.bits = f.bits | 0x10000000;
        f.valid = 0;
    }
    *param_3 = f.bits;
    return f.valid;
}
