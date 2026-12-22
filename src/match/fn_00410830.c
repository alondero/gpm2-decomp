// MATCH: exact
// Oracle function at virtual address 0x00410830.

extern int active_control;
extern short page_context;
void next_event();
void FUN_004cf1e0();

void best_team_vote_page_action()
{
    if (active_control != 0) {
        if (page_context == 10) {
            next_event();
        } else {
            FUN_004cf1e0();
        }
    }
}
