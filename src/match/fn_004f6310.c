// MATCH: exact
// Oracle function at virtual address 0x004f6310.

extern unsigned int network_player;
int no_key_action(void);
int FUN_004f6370(char *param_1);
int FUN_004f6650(void);
unsigned int FUN_004f78a0(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int send_race_action(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004f6310(void)
{
    unsigned char local_cc [200];

    FUN_004f6370(local_cc);
    send_race_action(0, 0, 0xc, 4, network_player);
    FUN_004f78a0(1, 0, local_cc, 3, FUN_004f6650, no_key_action, no_key_action);
}
