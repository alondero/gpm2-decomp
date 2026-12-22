// MATCH: exact
// Oracle function at virtual address 0x004d6190.

extern int network_players;
extern int network_mode;
extern int DAT_005c9490;
extern char DAT_005c94a0;
int FUN_004d6240(void);
int FUN_004d6290(void);
int memcpy();
int rand();

void FUN_004d6190(void)
{
    struct {
        unsigned int local_34;
        unsigned int local_30;
        unsigned int local_2c;
        unsigned int local_28;
        unsigned int local_24;
        unsigned int local_20;
        unsigned int local_1c;
        unsigned int local_18;
        unsigned int local_14;
        unsigned int local_10;
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.local_34 = 0x14;
    s.local_30 = 0x14;
    s.local_2c = 100;
    s.local_28 = 0x25c;
    s.local_24 = 0x14;
    s.local_20 = 100;
    s.local_1c = 0x14;
    s.local_18 = 0x19e;
    s.local_14 = 100;
    s.local_10 = 0x25c;
    s.local_c = 0x19e;
    s.local_8 = 100;
    DAT_005c9490 = (rand() * network_players) / 0x7fff;
    memcpy(&DAT_005c94a0, &s.local_34, 0x30);
    if (network_mode != 0) {
        FUN_004d6240();
    }
    else {
        FUN_004d6290();
    }
}
