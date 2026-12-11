// MATCH: exact
// Oracle function at virtual address 0x004b8200. Workflow: docs/MATCHING.md

extern int DAT_005caf60;
extern int DAT_0061b258;
extern int DAT_006e932c;
int sprintf();
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void FUN_004b8200()
{
    char aa[200];

    sprintf(aa, "S-ON:restart_sound=%d    last_music_index=%d", DAT_0061b258, DAT_005caf60);
    SetWindowTextA(DAT_006e932c, aa);
}
