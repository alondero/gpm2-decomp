// MATCH: exact
// Oracle function at virtual address 0x00516460.

extern int DAT_0071be78;
extern int network_mode;
extern int network_player;
extern short player_team;
extern signed char session_started;
extern int DAT_0071875c;
extern unsigned char DAT_0067d9c6;
extern unsigned char session_type;
extern unsigned short race_flags;
extern int page_choice_1;
extern int page_choice_3;
extern short focus_car;
extern unsigned char DAT_0066d268;
extern unsigned char DAT_00715080;
void FUN_00531520(int);
void FUN_00533b50();
void FUN_005166c0();
void FUN_005165f0();
void FUN_00481790();
int FUN_004449a0(int);
void FUN_00518b90();
void FUN_0050add0(int);
void FUN_005131c0(int, int, int);

void FUN_00516460()
{
    int result;

    DAT_0071be78 = 0;
    if (network_mode != 0 && network_player != 0) {
        FUN_00531520(player_team);
    }
    if (network_mode != 0) {
        if (session_started != 0 || DAT_0071875c == 0) {
            FUN_00533b50();
            FUN_005166c0();
        } else {
            DAT_0067d9c6 = 1;
            FUN_005165f0();
        }
    } else {
        if (session_type == 5 && session_started != 0) {
            FUN_00481790();
            return;
        }
        if ((race_flags & 8) == 0 &&
            (session_type == 4 || session_type == 5) &&
            session_started == 0 &&
            FUN_004449a0(page_choice_1) == 0) {
            focus_car = page_choice_3;
            FUN_00518b90();
            FUN_0050add0(0);
            return;
        }
        result = FUN_004449a0(page_choice_1);
        if (result == 0 || session_started != 0) {
            FUN_005166c0();
        } else {
            DAT_0066d268 = 1;
            DAT_00715080 = 0;
            page_choice_1 = result;
            FUN_005131c0(page_choice_1, 0, 1);
        }
    }
}
