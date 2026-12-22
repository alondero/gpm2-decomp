// MATCH: exact
// Oracle function at virtual address 0x004b39b0.

extern int DAT_0061b258;
extern int DAT_005caf60;
extern unsigned short game_options;
extern int main_window;
void FUN_004b3770();

void FUN_004b39b0()
{
    DAT_0061b258 = 0;
    DAT_005caf60 = 0;
    if ((game_options & 1) != 0) {
        FUN_004b3770(0, main_window, "none");
    }
}
