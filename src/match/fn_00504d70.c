// MATCH: exact
// Oracle function at virtual address 0x00504d70.

extern int link_choice;
extern int link_app;
int write_link_settings();
int tell_players_leaving();
int unregister_chat_class();
int free();

int end_link()
{
    write_link_settings(&link_choice);
    tell_players_leaving();
    unregister_chat_class();
    free(link_app);
    return 1;
}
