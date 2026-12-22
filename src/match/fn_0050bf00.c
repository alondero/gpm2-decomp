// MATCH: exact
// Oracle function at virtual address 0x0050bf00.

int hide_and_fade();
int show_after_session();

void end_race_session()
{
    hide_and_fade(show_after_session, 0);
}
