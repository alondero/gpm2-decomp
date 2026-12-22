// MATCH: exact
// Oracle function at virtual address 0x004a8dd0.

extern char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern unsigned char DAT_006b4794;
extern unsigned char part_count;
int chassis_parts_score(int team, int seat);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned char * newest_part(int team, int component);

int car_is_legal(int team, int seat, unsigned int *problems)
{
    unsigned int the_bits;
    int the_lap;
    int the_valid;
    int the_counter;

    the_bits = (unsigned int)*(unsigned short *)(&DAT_006b4794 + (seat * 0x90 + sizeof(char) - 1) + team * 0x1b0) & banned_driver_aids;
    if (the_bits != 0) {
        the_valid = 0;
    }
    else {
        the_valid = 1;
    }
    for (the_counter = 0; the_counter < 0x13; the_counter = the_counter + 1) {
        part_name(team, seat, the_counter, 0, &the_lap);
        if ((unsigned char)(&part_count)[the_counter] - 1 == the_lap) {
            the_lap = newest_part(team, the_counter);
        }
        if (*(char *)((int)&newest_legal_part + the_counter) < the_lap) {
            the_valid = 0;
            the_bits = the_bits | 1 << (the_counter + 9);
        }
    }
    if (chassis_parts_score(team, seat) < minimum_weight) {
        the_bits = the_bits | 0x10000000;
        the_valid = 0;
    }
    *problems = the_bits;
    return the_valid;
}
