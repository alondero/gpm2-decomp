// MATCH: exact
// Oracle function at virtual address 0x004f6310.

extern unsigned int network_player;
int no_key_action(void);
int FUN_004f6370(char *text);
int FUN_004f6650(void);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int send_race_action(unsigned int param_1, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void FUN_004f6310(void)
{
    unsigned char text [200];

    FUN_004f6370(text);
    send_race_action(0, 0, 0xc, 4, network_player);
    open_window(1, 0, text, 3, FUN_004f6650, no_key_action, no_key_action);
}
