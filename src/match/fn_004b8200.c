// MATCH: exact
// Oracle function at virtual address 0x004b8200.

extern int current_music;
extern int DAT_0061b258;
extern int main_window;
int sprintf();
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void FUN_004b8200()
{
    char text[200];

    sprintf(text, "S-ON:restart_sound=%d    last_music_index=%d", DAT_0061b258, current_music);
    SetWindowTextA(main_window, text);
}
