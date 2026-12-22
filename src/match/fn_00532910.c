// MATCH: exact
// Oracle function at virtual address 0x00532910.

extern int race_list_timer_id;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_race_list_timer()
{
    KillTimer(0, race_list_timer_id);
}
