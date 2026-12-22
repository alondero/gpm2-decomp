// MATCH: exact
// Oracle function at virtual address 0x004e5330.

#include "team.h"

extern unsigned int network_mode;
extern int DAT_005be7c0;
extern unsigned char team_names;
extern unsigned short current_year;
extern unsigned char *manager_names;
int FUN_004e5490(void);
int FUN_004e5540(unsigned short *data);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int _strdate();
int strcpy();

void FUN_004e5330(int other_team)
{
    struct Record {
        unsigned short id;
        char name[20];
        char team[20];
        unsigned short value1;
        unsigned short value2;
        unsigned short value3;
        char date[10];
        unsigned char valid;
    } *record;

    FUN_004e5490();
    record = (struct Record *)&DAT_005be7c0 + 15;
    record->id = current_year;
    strcpy(record->name, &team_names + (unsigned int)teams[other_team].name * 0x14);
    strcpy(record->team, (&manager_names)[teams[other_team].manager]);
    record->value1 = (unsigned short)teams[other_team].position;
    record->value2 = teams[other_team].points;
    record->value3 = (unsigned short)teams[other_team].season_wins;
    record->valid = 1;
    _strdate(record->date);
    if (network_mode != 0) {
        send_packet(0x69, 0, 0xfe, 0, record, 0x3c);
    }
    FUN_004e5540(record);
}
