// MATCH: exact
// Oracle function at virtual address 0x00518b30.

extern char car_pictures[];
extern char DAT_00651b80[];
int load_file();

void load_car_pictures()
{
    load_file("tcars16a.edy", car_pictures, 0xd000);
    load_file("tcars16b.edy", (char *)((int)&car_pictures[0] + 0x36b0), 0x36b0);
    load_file("race_30.edy", DAT_00651b80, 0xf578);
}
