// MATCH: exact
// Oracle function at virtual address 0x00508210.

extern int connecting_timer_proc;
extern int connecting_timer_id;
void ask_other_players();
void connection_question_answered(int, int *);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void __stdcall repeat_connection_question(int param_1, int param_2, int param_3, int param_4)
{
    int question[6];

    KillTimer(0, connecting_timer_id);
    question[4] = 1;
    ask_other_players(0xfe, 0, question, connection_question_answered);
    connecting_timer_id = SetTimer(0, 1, 0x7d0, connecting_timer_proc);
}
