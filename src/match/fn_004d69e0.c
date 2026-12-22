// MATCH: exact
// Oracle function at virtual address 0x004d69e0.

extern int network_players;
extern int DAT_005c9490;
extern char DAT_005c94a0;
extern char DAT_005c94a4;
extern int page_draw;
int show_page(unsigned int flags);
int FUN_004d6290(void);
int FUN_004d62f0(void);
int FUN_004d6460(int param_1, int redraw);
int FUN_004d64d0(int param_1, unsigned char param_2);
int FUN_004d6600(void);
int FUN_004d66d0(int player, unsigned int param_2);
int FUN_004d6d80(void);
int memcpy();

void FUN_004d69e0(int *buffer)
{
    int value;

    if (*buffer == 1) {
        buffer = buffer + 1;
        value = *buffer;
        buffer = buffer + 1;
        FUN_004d6460(value, 1);
        *(int *)(&DAT_005c94a0 + value * 0xc) = *buffer;
        buffer = buffer + 1;
        *(int *)(&DAT_005c94a4 + value * 0xc) = *buffer;
        buffer = buffer + 1;
        for (value = 0; (network_players + 0) > value; value = value + 1) {
            FUN_004d64d0(value, 1);
        }
        FUN_004d6d80();
    }
    else if (*buffer == 2) {
        buffer = buffer + 1;
        DAT_005c9490 = *buffer;
        buffer = buffer + 1;
        memcpy(&DAT_005c94a0, buffer, 0x30);
        if (page_draw == FUN_004d62f0) {
            show_page(0);
        }
        else {
            FUN_004d6290();
        }
    }
    else if (*buffer == 3) {
        buffer = buffer + 1;
        value = *buffer;
        buffer = buffer + 1;
        FUN_004d66d0(value, *buffer);
    }
    else if (*buffer == 4) {
        FUN_004d6600();
    }
}
