// MATCH: exact
// Oracle function at virtual address 0x004b3f80.

extern char DAT_005cafe0;
extern char DAT_00715008;
extern char DAT_007191f0;
extern char s_gpm2_spchexc__007194e4[];
extern char s_spchexc__007194d8[];
int strcat();
int strcpy();

void FUN_004b3f80(char *param_1)
{
    char local_64[100];

    if (DAT_007191f0 == 1) {
        strcpy(local_64, s_spchexc__007194d8);
        local_64[8] = 0;
    }
    else {
        strcpy(local_64, &DAT_00715008);
        local_64[3] = 0;
        strcat(local_64, s_gpm2_spchexc__007194e4);
    }
    strcat(local_64, param_1);
    strcpy(&DAT_005cafe0, local_64);
    return;
}
