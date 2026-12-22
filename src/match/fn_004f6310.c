// MATCH: exact
// Oracle function at virtual address 0x004f6310.

extern unsigned int network_player;
int no_key_action(void);
int helicopter_view_title(char *text);
int draw_helicopter_view(void);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void open_helicopter_view(void)
{
    unsigned char text [200];

    helicopter_view_title(text);
    send_race_action(0, 0, 0xc, 4, network_player);
    open_window(1, 0, text, 3, draw_helicopter_view, no_key_action, no_key_action);
}
