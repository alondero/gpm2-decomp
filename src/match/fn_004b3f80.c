// MATCH: exact
// Oracle function at virtual address 0x004b3f80.

extern char DAT_005cafe0;
extern char media_folder;
extern char DAT_007191f0;
extern char s_gpm2_spchexc__007194e4[];
extern char s_spchexc__007194d8[];
int strcat();
int strcpy();

void set_speech_path(char *text)
{
    char the_text[100];

    if (DAT_007191f0 == 1) {
        strcpy(the_text, s_spchexc__007194d8);
        the_text[8] = 0;
    }
    else {
        strcpy(the_text, &media_folder);
        the_text[3] = 0;
        strcat(the_text, s_gpm2_spchexc__007194e4);
    }
    strcat(the_text, text);
    strcpy(&DAT_005cafe0, the_text);
    return;
}
