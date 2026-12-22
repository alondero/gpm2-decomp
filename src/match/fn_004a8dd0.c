// MATCH: exact
// Oracle function at virtual address 0x004a8dd0.

extern char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern unsigned char DAT_006b4794;
extern unsigned char part_count;
int chassis_parts_score(int team, int seat);
unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part);
unsigned char * newest_part(int team, int component);

int car_is_legal(int team, int seat, unsigned int *problems)
{
    struct frame {
        int counter;
        int valid;
        int lap;
        unsigned int bits;
    } f;

    f.bits = (unsigned int)*(unsigned short *)(&DAT_006b4794 + (seat * 0x90 + sizeof(char) - 1) + team * 0x1b0) & banned_driver_aids;
    if (f.bits != 0) {
        f.valid = 0;
    }
    else {
        f.valid = 1;
    }
    for (f.counter = 0; f.counter < 0x13; f.counter = f.counter + 1) {
        part_name(team, seat, f.counter, 0, &f.lap);
        if ((unsigned char)(&part_count)[f.counter] - 1 == f.lap) {
            f.lap = newest_part(team, f.counter);
        }
        if (*(char *)((int)&newest_legal_part + f.counter) < f.lap) {
            f.valid = 0;
            f.bits = f.bits | 1 << (f.counter + 9);
        }
    }
    if (chassis_parts_score(team, seat) < minimum_weight) {
        f.bits = f.bits | 0x10000000;
        f.valid = 0;
    }
    *problems = f.bits;
    return f.valid;
}
