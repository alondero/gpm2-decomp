// MATCH: exact
extern int network_player;
extern int race_list_owner;
extern int active_control;
void FUN_00532910();
void race_list_page_action();

void __stdcall FUN_00532930(int a, int b, int c, int d)
{
    FUN_00532910();
    race_list_owner = network_player;
    active_control = 1;
    race_list_page_action();
}
