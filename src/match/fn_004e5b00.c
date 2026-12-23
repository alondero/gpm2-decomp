// MATCH: exact
// Oracle function at virtual address 0x004e5b00.

#include "text.h"
#include "news.h"
#include "engine.h"
#include "driver.h"
#include "team.h"

extern char news_page_stories[];
extern char news_page_teams[];
extern int page_choice_1;
extern char team_names[];
extern unsigned char season_number;
extern char manufacturer_names[];
extern char text_buffer[];
extern int app_instance;
extern short current_year;
extern char manager_names[];
extern char component_names[];
extern int driver_name();
extern int trim_name();
extern int money_text();
extern int add_story();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void write_news_story(int list, int story, int driver, int team)
{
#pragma pack(push, 1)
    struct {
        int trimmed;
        int trimmed_2;
        char trimmed_3[92];
        int team;
        int local_29c;
        int trimmed_4;
        int local_294;
        char trimmed_5[72];
        struct news_story new_story;
        char trimmed_6[60];
        char trimmed_7[72];
        char picture[32];
        struct news_story *story;
        char text_3[92];
        char trimmed_8[72];
        int flags;
        int other_team;
        int amount;
    } _f;
#pragma pack(pop)

    _f.team = driver;
    _f.other_team = team;
    _f.flags = 0;
    if (_f.team < 0xd) {
        trim_name((int)(team_names + teams[_f.team].name * 0x14), (int)_f.trimmed_8);
        _f.trimmed = (int)_f.trimmed_8;
        trim_name(*(int *)(manager_names + teams[_f.team].manager * 4), (int)_f.trimmed_6);
    }
    if (team < 0xd) {
        trim_name((int)(team_names + teams[team].name * 0x14), (int)_f.trimmed_7);
        _f.trimmed_4 = (int)_f.trimmed_7;
    }
    trim_name(driver_name(_f.team), (int)_f.trimmed_5);
    _f.trimmed_2 = (int)_f.trimmed_5;
    switch (story) {
    case 0x1a:
        sprintf((int)_f.text_3, load_text(0x10cc));
        if (rand() * 2 / 0x7fff == 0) {
            strcpy((int)_f.picture, "imgd355.pcx");
        }
        else {
            strcpy((int)_f.picture, "imgd361.pcx");
        }
        break;
    case 0x36:
        sprintf((int)_f.text_3, load_text(0x276d));
        strcpy((int)_f.picture, "img28.pcx");
        break;
    case 1:
        sprintf((int)_f.text_3, load_text(0x10cd), current_year);
        strcpy((int)_f.picture, "img87.pcx");
        break;
    case 2:
        sprintf((int)_f.text_3, load_text(0x10ce), _f.trimmed_2);
        strcpy((int)_f.picture, "img72.pcx");
        _f.flags = 3;
        break;
    case 3:
        sprintf((int)_f.text_3, load_text(0x10cf), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 4:
        sprintf((int)_f.text_3, load_text(0x10d0), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img24.pcx");
        break;
    case 5:
        sprintf((int)_f.text_3, load_text(0x10d1), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img77.pcx");
        break;
    case 6:
        sprintf((int)_f.text_3, load_text(0x10d2), _f.trimmed_2, team);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 0x30:
        sprintf((int)_f.text_3, load_text(0x273e), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 0x31:
        sprintf((int)_f.text_3, load_text(0x273f), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 0x32:
        sprintf((int)_f.text_3, load_text(0x2740), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 0x33:
        sprintf((int)_f.text_3, load_text(0x2741), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 7:
        sprintf((int)_f.text_3, load_text(0x10d3), _f.trimmed);
        strcpy((int)_f.picture, "img63.pcx");
        break;
    case 8:
        sprintf((int)_f.text_3, load_text(0x10d4), _f.trimmed);
        strcpy((int)_f.picture, "img63.pcx");
        break;
    case 9:
        sprintf((int)_f.text_3, load_text(0x10d5), _f.trimmed_2);
        strcpy((int)_f.picture, "img77.pcx");
        _f.flags = 3;
        break;
    case 0x34:
        sprintf((int)_f.text_3, load_text(0x2743), _f.trimmed_2, (int)_f.trimmed_7);
        strcpy((int)_f.picture, "img25.pcx");
        _f.flags = 3;
        break;
    case 0x35:
        sprintf((int)_f.text_3, load_text(0x2744), _f.trimmed_2, (int)_f.trimmed_7);
        strcpy((int)_f.picture, "img25.pcx");
        _f.flags = 3;
        break;
    case 0xa:
        sprintf((int)_f.text_3, load_text(0x10d6), _f.trimmed_2);
        strcpy((int)_f.picture, "img72.pcx");
        _f.flags = 3;
        break;
    case 0xb:
        sprintf((int)_f.text_3, load_text(0x10d7), _f.trimmed);
        _f.flags = 1;
        strcpy((int)_f.picture, "img77.pcx");
        break;
    case 0xc:
        sprintf((int)_f.text_3, load_text(0x10d8), _f.trimmed);
        strcpy((int)_f.picture, "img24.pcx");
        _f.flags = 1;
        break;
    case 0xd:
        trim_name((int)(manufacturer_names + engines[*(unsigned char *)(news_page_teams + page_choice_1 * 3)].name * 0x14), (int)_f.trimmed_3);
        sprintf((int)_f.text_3, load_text(0x10d9), (int)_f.trimmed_3);
        strcpy((int)_f.picture, "img28.pcx");
        break;
    case 0xe:
        sprintf((int)_f.text_3, load_text(0x10da), _f.trimmed);
        strcpy((int)_f.picture, "img78.pcx");
        break;
    case 0xf:
        sprintf((int)_f.text_3, load_text(0x10db), _f.trimmed);
        strcpy((int)_f.picture, "img74.pcx");
        break;
    case 0x10:
        switch (_f.other_team & 3) {
        case 0:
            sprintf((int)_f.text_3, load_text(0x10dc), _f.trimmed);
            break;
        case 1:
            sprintf((int)_f.text_3, load_text(0x10dd), _f.trimmed);
            break;
        default:
            sprintf((int)_f.text_3, load_text(0x10de), _f.trimmed);
            break;
        }
        sprintf((int)_f.picture, "13%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x11:
        sprintf((int)_f.text_3, load_text(0x10df), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img28.pcx");
        break;
    case 0x12:
        sprintf((int)_f.text_3, load_text(0x10e0), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 0x37:
        sprintf((int)_f.text_3, load_text(0x2774));
        strcpy((int)_f.picture, "img31.pcx");
        break;
    case 0x38:
        sprintf((int)_f.text_3, load_text(0x2781), _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img72.pcx");
        break;
    case 0x13:
        sprintf((int)_f.text_3, load_text(0x10e1), _f.trimmed);
        sprintf((int)_f.picture, "13%c%c.pcx", teams[driver].livery + 0x41, teams[driver].livery + 0x61);
        break;
    case 0x14:
        sprintf((int)_f.text_3, load_text(0x10e2), _f.trimmed_2);
        strcpy((int)_f.picture, "img72.pcx");
        _f.flags = 3;
        break;
    case 0x15:
        if (drivers[driver].absence_races <= 1 || drivers[driver].absence_races > 0xc8) {
            drivers[driver].absence_races = 2;
        }
        if (_f.other_team == 0) {
            sprintf((int)_f.text_3, load_text(0x23b4), _f.trimmed_2, drivers[driver].absence_races);
        }
        else {
            if (_f.other_team == 0x64) {
                sprintf((int)_f.text_3, load_text(0xc84), _f.trimmed_2);
            }
            else {
                sprintf((int)_f.text_3, load_text(0x10e3), _f.trimmed_2, drivers[driver].absence_races - 1);
            }
        }
        strcpy((int)_f.picture, "img25.pcx");
        _f.flags = 3;
        break;
    case 0x16:
        sprintf((int)_f.text_3, load_text(0x10f4), (int)_f.trimmed_6, _f.trimmed);
        strcpy((int)_f.picture, "imgd317.pcx");
        break;
    case 0x17:
        sprintf((int)_f.text_3, load_text(0x10f5), _f.trimmed, (int)_f.trimmed_6);
        strcpy((int)_f.picture, "img16.pcx");
        break;
    case 0x18:
        sprintf((int)_f.text_3, load_text(0x10f6), _f.trimmed);
        strcpy((int)_f.picture, "img87.pcx");
        break;
    case 0x19:
        sprintf((int)_f.text_3, load_text(0x10f7), (int)_f.trimmed_6);
        strcpy((int)_f.picture, "img87.pcx");
        break;
    case 0x1f:
        sprintf((int)_f.text_3, load_text(0x10f7), _f.trimmed_2);
        strcpy((int)_f.picture, "img72.pcx");
        _f.flags = 3;
        break;
    case 0x1b:
        sprintf((int)_f.text_3, load_text(0x10f8), _f.trimmed);
        strcpy((int)_f.picture, "img74.pcx");
        break;
    case 0x1c:
        sprintf((int)_f.text_3, load_text(0x10f9), _f.trimmed);
        strcpy((int)_f.picture, "img16.pcx");
        break;
    case 0x1d:
        sprintf((int)_f.text_3, load_text(0x10fa), _f.trimmed);
        strcpy((int)_f.picture, "img28.pcx");
        break;
    case 0x20:
        sprintf((int)_f.text_3, load_text(0x10fc));
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x2a:
        sprintf((int)_f.text_3, load_text(0x271c));
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x2b:
        sprintf((int)_f.text_3, load_text(0x271d));
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x2c:
        sprintf((int)_f.text_3, load_text(0x271e), _f.trimmed, *(int *)(component_names + team * 4));
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x21:
        sprintf((int)_f.text_3, load_text(0x10fd), _f.trimmed);
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x1e:
        sprintf((int)_f.text_3, load_text(0x2393), _f.trimmed);
        strcpy((int)_f.picture, "imgd377.pcx");
        break;
    case 0x22:
        if (season_number == 0) {
            sprintf((int)_f.text_3, load_text(0x1101), _f.trimmed);
            strcpy((int)_f.picture, "img12501.pcx");
        }
        else {
            if ((short)teams[_f.team].history[season_number - 1].position > (short)teams[_f.team].history[season_number].position) {
                sprintf((int)_f.text_3, load_text(0x1100), _f.trimmed);
                strcpy((int)_f.picture, "img78.pcx");
            }
            else {
                if ((short)teams[_f.team].history[season_number - 1].position == (short)teams[_f.team].history[season_number].position) {
                    sprintf((int)_f.text_3, load_text(0x2745), _f.trimmed);
                    strcpy((int)_f.picture, "img63.pcx");
                }
                else {
                    if ((short)teams[_f.team].history[season_number - 1].position < (short)teams[_f.team].history[season_number].position) {
                        sprintf((int)_f.text_3, load_text(0x1102), _f.trimmed);
                        strcpy((int)_f.picture, "img88.pcx");
                    }
                }
            }
        }
        break;
    case 0x23:
        sprintf((int)_f.text_3, load_text(0x2742), _f.trimmed);
        sprintf((int)_f.picture, "13%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x24:
        sprintf((int)_f.text_3, load_text(0x10f6), _f.trimmed);
        sprintf((int)_f.picture, "leaves%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x25:
        sprintf((int)_f.text_3, load_text(0x25f3), _f.trimmed, _f.trimmed_4);
        strcpy((int)_f.picture, "img32.pcx");
        _f.flags = 1;
        break;
    case 0x26:
        sprintf((int)_f.text_3, load_text(0x25f4), _f.trimmed);
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x28:
        sprintf((int)_f.text_3, load_text(0x25f5), _f.trimmed, _f.trimmed_4);
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x27:
        _f.amount = team * 0x3e8;
        sprintf((int)_f.text_3, load_text(0x25f6), _f.trimmed, money_text(_f.amount));
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x2d:
        sprintf((int)_f.text_3, load_text(0x273b));
        strcpy((int)_f.picture, "imgd367.pcx");
        break;
    case 0x2e:
        sprintf((int)_f.text_3, load_text(0x273d), current_year + 1);
        strcpy((int)_f.picture, "img80.pcx");
        _f.flags = 1;
        break;
    case 0x2f:
        sprintf((int)_f.text_3, load_text(0x273c));
        strcpy((int)_f.picture, "imgd316.pcx");
        break;
    default:
        sprintf((int)_f.text_3, "Story %d not implemented!", *(unsigned char *)(news_page_stories + page_choice_1 * 3));
    }
    _f.story = (struct news_story *)&_f.new_story;
    strcpy((int)_f.story->text, (int)_f.text_3);
    strcpy((int)_f.story->picture, (int)_f.picture);
    _f.story->field_dc = _f.local_294;
    _f.story->field_de = _f.local_29c;
    _f.story->kind = story;
    _f.story->subject = driver;
    _f.story->other_subject = team;
    _f.story->flags = _f.flags;
    add_story(list, _f.story);
}
