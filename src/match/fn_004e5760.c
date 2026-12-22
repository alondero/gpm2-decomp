// MATCH: exact
// Oracle function at virtual address 0x004e5760.

#include "team.h"

extern unsigned char team_names;
extern unsigned char *manager_names;
extern char s_Benetton_0071abe0[];
extern char s_Benetton_0071ac18[];
extern char s_Footwork_0071ac50[];
extern char s_Jase_The_Man_0071ac08[];
extern char s_Martin_O_Neil_0071ac24[];
extern char s_Phil_McDonnell_0071abec[];
extern char s_Phil_McDonnell_0071ac5c[];
extern char s_Speed_Team_0071abfc[];
extern char s_Thomas_Kirky_0071ac40[];
extern char s_Williams_0071ac34[];
int add_high_score(int other_team);
int clear_high_scores(void);
int strcpy();

void make_test_high_scores(void)
{
    clear_high_scores();
    teams[0].position = 8;
    teams[0].points = 3;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, s_Benetton_0071abe0);
    strcpy((&manager_names)[teams[0].manager], s_Phil_McDonnell_0071abec);
    add_high_score(0);
    teams[0].position = 0xc;
    teams[0].points = 0;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, s_Speed_Team_0071abfc);
    strcpy((&manager_names)[teams[0].manager], s_Jase_The_Man_0071ac08);
    add_high_score(0);
    teams[0].position = 0xc;
    teams[0].points = 1;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, s_Benetton_0071ac18);
    strcpy((&manager_names)[teams[0].manager], s_Martin_O_Neil_0071ac24);
    add_high_score(0);
    teams[0].position = 9;
    teams[0].points = 1;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, s_Williams_0071ac34);
    strcpy((&manager_names)[teams[0].manager], s_Thomas_Kirky_0071ac40);
    add_high_score(0);
    teams[0].position = 10;
    teams[0].points = 1;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, s_Footwork_0071ac50);
    strcpy((&manager_names)[teams[0].manager], s_Phil_McDonnell_0071ac5c);
    add_high_score(0);
}
