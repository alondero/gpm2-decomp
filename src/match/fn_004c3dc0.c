// MATCH: exact
// Oracle function at virtual address 0x004c3dc0.

extern char DAT_005ca098;
extern char event_count;
extern char event_index;
void release_input();
void next_event();

void start_events()
{
    release_input();
    event_count = DAT_005ca098;
    *(int *)&DAT_005ca098 = 0;
    event_index = 0xff;
    next_event();
}
