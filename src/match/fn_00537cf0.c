// MATCH: exact
// Oracle function at virtual address 0x00537cf0. Workflow: docs/MATCHING.md

extern char DAT_006bec10[];
extern char DAT_006be750[];
extern char DAT_006e8b10[];
extern char DAT_006dfa30[];
int strcpy(char *,char *);

void FUN_00537cf0()
{
    strcpy(DAT_006bec10 + 0x0,"Hudson GX");
    strcpy(DAT_006bec10 + 0x24,"Aston Renwick");
    strcpy(DAT_006bec10 + 0x48,"Pace");
    strcpy(DAT_006bec10 + 0x6c,"Kawamura");
    strcpy(DAT_006bec10 + 0x90,"Fast Track");
    strcpy(DAT_006bec10 + 0xb4,"None");
    strcpy(DAT_006be750 + 0x0,"Elite");
    strcpy(DAT_006be750 + 0x24,"SteelTech");
    strcpy(DAT_006be750 + 0x48,"MSW");
    strcpy(DAT_006be750 + 0x6c,"Steiner");
    strcpy(DAT_006be750 + 0x90,"Auto Parts");
    strcpy(DAT_006be750 + 0xb4,"None");
    strcpy(DAT_006e8b10 + 0x0,"Mach");
    strcpy(DAT_006e8b10 + 0x24,"Phoenix");
    strcpy(DAT_006e8b10 + 0x48,"Aghini");
    strcpy(DAT_006e8b10 + 0x6c,"Five Star");
    strcpy(DAT_006e8b10 + 0x90,"Gauntlet");
    strcpy(DAT_006e8b10 + 0xb4,"None");
    strcpy(DAT_006dfa30 + 0x0,"A1 Security");
    strcpy(DAT_006dfa30 + 0x24,"Data Force");
    strcpy(DAT_006dfa30 + 0x48,"Silva");
    strcpy(DAT_006dfa30 + 0x6c,"Champion");
    strcpy(DAT_006dfa30 + 0x90,"Sentry");
    strcpy(DAT_006dfa30 + 0xb4,"None");
}
