// MATCH: exact
extern int DAT_0054dfa8;
extern int DAT_0054dfd0;
extern int DAT_0054e128;
void stop_race_list_timer();
void __stdcall race_list_timer(int a, int b, int c, int d);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_race_list_timer(int arg)
{
    DAT_0054dfa8 = arg;
    stop_race_list_timer();
    DAT_0054dfd0 = (int)race_list_timer;
    DAT_0054e128 = SetTimer(0, 0, 0x2710, DAT_0054dfd0);
}
