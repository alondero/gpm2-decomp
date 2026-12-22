// MATCH: exact
// Oracle function at virtual address 0x0047b0f0.

#include "team.h"

extern char DAT_006b2e30;
extern char DAT_006b2e34;
extern char DAT_006b2e36;
extern char DAT_006b2e42;
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int memcpy();

void sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races)
{
    unsigned char data [28];

    teams[team].sponsor[slot] = (unsigned char)sponsor;
    teams[team].sponsor_value[slot] = amount;
    teams[team].sponsor_races_left[slot] = (unsigned char)races;
    teams[team].sponsor_races[slot] = (unsigned char)races;
    teams[team].field_2c2[slot] = 0;
    teams[team].sponsor_count++;

    teams[team].sponsor_income = teams[team].sponsor_income + amount;
    *(short *)(&DAT_006b2e34 + sponsor * 0x1a) = (short)team;
    *(int *)(&DAT_006b2e36 + sponsor * 0x1a) = *(int *)(&DAT_006b2e36 + sponsor * 0x1a) + amount;
    *(int *)(&DAT_006b2e42 + sponsor * 0x1a) = *(int *)(&DAT_006b2e42 + sponsor * 0x1a) - amount;
    data[0] = (unsigned char)sponsor;
    memcpy(data + 2, &DAT_006b2e30 + sponsor * 0x1a, 0x1a);
    send_packet(0x4e, 0, 0xfe, 0, data, 0x1c);
    send_mail(team, 0, 3, sponsor, slot, amount, races);
}
