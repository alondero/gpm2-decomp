// MATCH: exact
// Oracle function at virtual address 0x004c3a60.

extern short engine_capacity;
extern short last_engine_capacity;
extern char newest_legal_part;
extern char next_legal_part;
extern short minimum_weight;
extern short banned_driver_aids;
extern short next_banned_driver_aids;
extern short next_engine_capacity;
extern short next_minimum_weight;
extern int changed_rules;
extern char races_in_season;
extern short race_index;
extern char season_number;
int add_event(unsigned char kind, unsigned char team, unsigned char next);

void apply_new_rules(void)
{
    int the_loop;
    int the_mask;

    the_mask = 0;
    the_mask = ((unsigned int)(unsigned short)banned_driver_aids + 0) ^ (unsigned int)(unsigned short)next_banned_driver_aids;
    banned_driver_aids = next_banned_driver_aids;
    for (the_loop = 0; the_loop < 0x13; the_loop = the_loop + 1) {
        if ((*(char *)((int)&newest_legal_part + the_loop) + 0) != (&next_legal_part)[the_loop]) {
            the_mask = the_mask | 1 << (the_loop + 9);
        }
        *(unsigned char *)((int)&newest_legal_part + the_loop) = (&next_legal_part)[the_loop];
    }
    if (next_engine_capacity != engine_capacity) {
        the_mask = the_mask | 0x20000000;
        last_engine_capacity = engine_capacity;
        engine_capacity = next_engine_capacity;
    }
    if ((minimum_weight + 0) != next_minimum_weight) {
        the_mask = the_mask | 0x10000000;
        minimum_weight = next_minimum_weight;
    }
    changed_rules = the_mask;
    if ((changed_rules != 0) &&
        (((unsigned int)(unsigned char)season_number != 9) || ((int)(unsigned char)races_in_season > race_index + 1))) {
        add_event(1, 0, 1, 1, the_mask, 0xffffffff);
    }
}
