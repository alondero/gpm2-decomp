// MATCH: exact
// Oracle function at virtual address 0x00453250.

extern int DAT_0068040c;
extern int page_choice_3;
extern short player_team;
extern int page_subject;
extern int panel_control;
int close_panel(unsigned char flags);
unsigned int FUN_004523e0(int team, unsigned int engine);
int FUN_00452f10(unsigned int engine, int redraw);
int show_engine_reply_panel(void);
int show_engine_terms_panel(void);

void next_engine_panel_action(void)
{
    int engine;

    switch (panel_control) {
    case 1:
        close_panel(4);
        page_choice_3 = FUN_004523e0((int)player_team, page_subject);
        if (page_choice_3 < 0) {
            show_engine_terms_panel();
        }
        else {
            show_engine_reply_panel();
        }
        break;
    case 0:
        close_panel(0);
        page_subject = DAT_0068040c;
        break;
    default:
        engine = page_subject;
        page_subject = panel_control - 2;
        FUN_00452f10(engine, 1);
        FUN_00452f10(page_subject, 1);
        break;
    }
}
