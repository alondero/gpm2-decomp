// MATCH: exact
// Oracle function at virtual address 0x00481050.

extern unsigned int current_music;
extern unsigned short race_flags;
extern unsigned short game_options;
extern unsigned int DAT_007191ec;
int FUN_004810e0(void);

void FUN_00481050(void)
{
    if (!(((((int)current_music >= 0x27) && ((int)current_music <= 0x2e)) || (DAT_007191ec != 0)) && ((game_options & 0x100) != 0))) {
        if ((race_flags & 8) != 0) {
        }
        else {
            FUN_004810e0();
        }
    }
    else {
        if ((((int)current_music >= 0x27) && ((int)current_music <= 0x2e))) {
            FUN_004810e0();
        }
    }
}
