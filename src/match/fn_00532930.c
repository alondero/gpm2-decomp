// MATCH: exact
extern int network_player;
extern int DAT_00589fa4;
extern int active_control;
void FUN_00532910();
void FUN_00519670();

void __stdcall FUN_00532930(int a, int b, int c, int d)
{
    FUN_00532910();
    DAT_00589fa4 = network_player;
    active_control = 1;
    FUN_00519670();
}
