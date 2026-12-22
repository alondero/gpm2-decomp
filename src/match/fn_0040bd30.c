// MATCH: exact
// Oracle function at virtual address 0x0040bd30.

#include "team.h"

extern short page_context;
extern char DAT_0066d410[];
extern int page_choice_1;
extern char team_names[];
extern char DAT_006b4700[];
extern char manufacturer_names[];
extern char DAT_006daf00[];
extern short player_team;
extern char text_colour;
extern int page_subject;
extern char DAT_00715080;
extern char team_bar_shown;
extern char DAT_007156f4[];
extern char DAT_00715700[];
extern char DAT_007157ec[];
extern char DAT_00715820[];
extern char DAT_00715830[];
extern char DAT_00715840[];
extern char DAT_00715860[];
extern char DAT_00715870[];
extern int load_file_block(int, int, int, char);
extern int draw_text();
extern int FUN_00407bb0();
extern int text_width();
extern int draw_picture();
extern int FUN_00409ba0();
extern int FUN_0040d500();
extern int load_team_logo();
extern int FUN_00410870();
extern int load_backdrop();
extern int save_screen();
extern int restore_screen();
extern int FUN_004129e0();
extern int FUN_00450820();
extern int FUN_004f16f0();
extern int FUN_00519640();
extern int memcpy();
extern int strcat();

void draw_page_background(char background)
{
#pragma pack(push, 1)
    struct {
        int old_colour;
        int local_550;
        int x;
        int local_548;
        int local_544;
        int local_540;
        int local_53c;
        int local_538;
        int x_2;
        int local_530;
        int engine;
        char pictures[1024];
        int local_128;
        int team;
        char name;
        char pad_1[259];
        unsigned char local_1c;
        char pad_2[3];
        int x_3;
        int y;
        int local_10;
        int local_c;
        int x_4;
        int y_2;
    } _f;
#pragma pack(pop)

    _f.local_1c = 1;
    _f.local_c = 0;
    _f.x_4 = 0x1e;
    _f.y = 0x186;
    _f.x_2 = 0;
    _f.y_2 = 0;
    _f.team = player_team;
    _f.local_10 = 0;
    _f.local_128 = 0xe0;
    _f.local_530 = 0;
    _f.engine = -1;
    memcpy((int)_f.pictures, (int)DAT_006daf00, 0x400);
    _f.name = 0;
    _f.engine = FUN_004f16f0(player_team);
    switch (background) {
    case 0xc:
        strcat((int)&_f.name, "carint.pcx");
        _f.y = 0x189;
        _f.x_4 = 9;
        _f.team = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0xb:
        strcat((int)&_f.name, "carext.pcx");
        _f.y = 0x189;
        _f.x_4 = 9;
        _f.team = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0xa:
        _f.y = 0x189;
        _f.x_4 = 0x13;
        strcat((int)&_f.name, "bench2.pcx");
        _f.team = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0x5c:
        strcat((int)&_f.name, "carsetup.pcx");
        _f.y = 0x189;
        _f.x_4 = 9;
        _f.team = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0x5d:
        _f.x_4 = 0;
        strcat((int)&_f.name, "drsetup.pcx");
        break;
    case 0x41:
        _f.local_530 = 1;
        strcat((int)&_f.name, "blankbk.pcx");
        break;
    case 0x45:
        strcat((int)&_f.name, "blankbk1.pcx");
        _f.local_530 = 1;
        break;
    case 0x42:
        strcat((int)&_f.name, "site.pcx");
        _f.local_530 = 0;
        break;
    case 0x35:
        strcat((int)&_f.name, "wind.pcx");
        break;
    case 0x5b:
        if (page_context != 0) {
            _f.local_1c = 0;
        }
        if (page_context != 7) {
            _f.local_530 = 1;
        }
        else {
            _f.x_4 = 0x16;
        }
        strcat((int)&_f.name, "mechrep.pcx");
        break;
    case 0x51:
        _f.local_530 = 1;
        strcat((int)&_f.name, "buyparts.pcx");
        _f.local_530 = 1;
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        break;
    case 2:
        strcat((int)&_f.name, "cd2.pcx");
        _f.local_530 = 1;
        _f.y += 2;
        break;
    case 3:
        strcat((int)&_f.name, "ce2.pcx");
        _f.local_530 = 1;
        _f.y += 2;
        break;
    case 4:
        strcat((int)&_f.name, "cm2.pcx");
        _f.local_530 = 1;
        _f.y += 2;
        break;
    case 5:
        strcat((int)&_f.name, "cman2.pcx");
        _f.local_530 = 1;
        _f.y += 2;
        break;
    case 6:
        strcat((int)&_f.name, "perdr.pcx");
        _f.x_4 = -1;
        _f.x_2 = 5;
        _f.y_2 = 0x1ae;
        _f.team = page_subject;
        _f.local_530 = 1;
        _f.engine = FUN_004f16f0(_f.team);
        break;
    case 0x2c:
        _f.x_4 = 0x1e;
        strcat((int)&_f.name, "injured.pcx");
        _f.local_530 = 1;
        break;
    case 8:
        strcat((int)&_f.name, "approdrv.pcx");
        _f.x_4 = 0;
        break;
    case 9:
        strcat((int)&_f.name, "drrenew.pcx");
        _f.x_4 = 0;
        break;
    case 7:
        strcat((int)&_f.name, "approper.pcx");
        _f.x_4 = 0;
        break;
    case 0x20:
        _f.x_4 = 0x75;
        _f.local_530 = 1;
        strcat((int)&_f.name, "peracc.pcx");
        _f.local_1c = 0;
        break;
    case 0x23:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "res_dr.pcx");
        break;
    case 0x24:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "res_tm.pcx");
        break;
    case 0x3c:
        if (page_context == 0xa) {
            _f.local_1c = 0;
            _f.x_4 = 0;
        }
        else {
            _f.local_530 = 1;
        }
        strcat((int)&_f.name, "pastwins.pcx");
        break;
    case 0x21:
        _f.local_1c = 0;
    case 0x22:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "lastrace.pcx");
        break;
    case 0x66:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "lastpit.pcx");
        break;
    case 0x67:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "lastlap.pcx");
        break;
    case 0x68:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "lastpos.pcx");
        break;
    case 0x3b:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "dyearly.pcx");
        break;
    case 0x53:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "dyearly7.pcx");
        break;
    case 0x4b:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "res_dr2.pcx");
        break;
    case 0x4c:
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.x_4 = 0;
        strcat((int)&_f.name, "res_tm2.pcx");
        break;
    case 0x29:
        _f.local_1c = 0;
        _f.local_530 = 1;
        strcat((int)&_f.name, "lifetime.pcx");
        break;
    case 0x3e:
        _f.local_530 = 1;
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        strcat((int)&_f.name, "achieve.pcx");
        break;
    case 0x14:
        _f.local_530 = 1;
        _f.x_4 = 0x24;
        _f.y += 2;
        strcat((int)&_f.name, "rad_des.pcx");
        break;
    case 0x62:
        strcat((int)&_f.name, "rad_proj.pcx");
        _f.x_4 = 0x24;
        _f.y += 2;
        break;
    case 0x15:
        _f.local_530 = 1;
        strcat((int)&_f.name, "rad_mech.pcx");
        break;
    case 0x27:
        _f.local_530 = 1;
        strcat((int)&_f.name, "rad_spy.pcx");
        break;
    case 0x28:
        _f.local_530 = 1;
        strcat((int)&_f.name, "rad_spya.pcx");
        break;
    case 0x43:
        _f.local_530 = 1;
        strcat((int)&_f.name, "wind2.pcx");
        break;
    case 0xd:
        _f.local_530 = 1;
        strcat((int)&_f.name, "spnsrs.pcx");
        break;
    case 0xf:
        _f.y = 0x186;
        _f.x_4 = 5;
        strcat((int)&_f.name, "spondeal.pcx");
        break;
    case 0x33:
        strcat((int)&_f.name, "toyshop.pcx");
        _f.x_4 = 0;
        break;
    case 0x46:
        _f.local_530 = 1;
        strcat((int)&_f.name, "sponcont.pcx");
        break;
    case 0x34:
        strcat((int)&_f.name, "phone.pcx");
        _f.x_4 = 0;
        break;
    case 0x36:
        _f.local_1c = 0;
        strcat((int)&_f.name, "news.pcx");
        _f.x_4 = 0;
        break;
    case 0x37:
        _f.local_1c = 0;
        strcat((int)&_f.name, "news2.pcx");
        _f.x_4 = 0;
        break;
    case 0x32:
        _f.local_1c = 0;
        strcat((int)&_f.name, "transpor.pcx");
        _f.local_530 = 1;
        _f.team = page_choice_1;
        _f.engine = FUN_004f16f0(_f.team);
        load_team_logo();
        break;
    case 0x31:
        strcat((int)&_f.name, "announce.pcx");
        _f.local_1c = 0;
        _f.x_4 = 0;
        break;
    case 0x5e:
        strcat((int)&_f.name, "failure.pcx");
        _f.local_1c = 0;
        _f.x_2 = -1;
        _f.x_4 = _f.x_2;
        break;
    case 0x48:
        strcat((int)&_f.name, "awinner2.pcx");
        _f.x_4 = -1;
        _f.local_1c = 0;
        break;
    case 0x49:
        strcat((int)&_f.name, "awinner.pcx");
        _f.x_4 = -1;
        _f.local_1c = 0;
        break;
    case 0x2e:
        _f.local_1c = 0;
        _f.x_4 = 0x32;
        strcat((int)&_f.name, "scrut.pcx");
        break;
    case 0x6a:
        strcat((int)&_f.name, (int)DAT_007156f4);
        _f.x_4 = 0x32;
        _f.local_530 = 1;
        break;
    case 0x2f:
        _f.x_4 = 0;
        _f.local_1c = 0;
        strcat((int)&_f.name, (int)DAT_00715700);
        break;
    case 0x60:
        _f.local_1c = 0;
        _f.x_4 = 0;
        strcat((int)&_f.name, "carlaps.pcx");
        break;
    case 0x61:
        _f.local_1c = 0;
        _f.x_4 = 0x32;
        _f.y += 2;
        _f.local_530 = 1;
        strcat((int)&_f.name, "cardata.pcx");
        break;
    case 0x11:
        strcat((int)&_f.name, "profloss.pcx");
        _f.local_530 = 1;
        _f.x_4 = 0x32;
        break;
    case 0x18:
        strcat((int)&_f.name, "bank.pcx");
        _f.local_530 = 1;
        break;
    case 0x19:
        strcat((int)&_f.name, "insu.pcx");
        _f.local_530 = 1;
        break;
    case 0x13:
        _f.local_1c = 0;
        _f.x_4 = 0;
        strcat((int)&_f.name, "teamsite.pcx");
        break;
    case 0x1e:
        strcat((int)&_f.name, "desk.pcx");
        break;
    case 0x39:
        strcat((int)&_f.name, "stafflis.pcx");
        _f.team = page_choice_1;
        _f.x_2 = 0x2b;
        _f.x_4 = -1;
        _f.local_530 = 1;
        _f.engine = FUN_004f16f0(_f.team);
        break;
    case 0x30:
        strcat((int)&_f.name, "rulebook.pcx");
        _f.x_4 = 0x32;
        _f.local_530 = 1;
        break;
    case 0x2a:
        strcat((int)&_f.name, "diary.pcx");
        _f.x_4 = 0;
        break;
    case 0x52:
        strcat((int)&_f.name, "diary17.pcx");
        _f.y += 0xa;
        _f.x_4 = 5;
        break;
    case 0x1c:
        strcat((int)&_f.name, "spare.pcx");
        _f.local_530 = 1;
        break;
    case 0x26:
        strcat((int)&_f.name, "fuel.pcx");
        _f.local_530 = 1;
        break;
    case 0x1a:
        strcat((int)&_f.name, "security.pcx");
        _f.local_530 = 1;
        break;
    case 0x1b:
        strcat((int)&_f.name, "tyre.pcx");
        _f.local_530 = 1;
        break;
    case 0x2b:
        _f.local_530 = 1;
        strcat((int)&_f.name, "engine.pcx");
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        break;
    case 0x4f:
        strcat((int)&_f.name, "fialogo.pcx");
        _f.x_4 = -1;
        _f.local_1c = 0;
        break;
    case 0x4a:
        strcat((int)&_f.name, (int)DAT_007157ec);
        _f.x_4 = -1;
        _f.local_1c = 0;
        break;
    case 0x3d:
        strcat((int)&_f.name, "end.pcx");
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x55:
        strcat((int)&_f.name, "im0012_2.pcx");
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x47:
        strcat((int)&_f.name, "im0013_3.pcx");
        _f.x_4 = -1;
        _f.local_1c = 0;
        break;
    case 0x56:
        strcat((int)&_f.name, (int)DAT_00715820);
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x57:
        strcat((int)&_f.name, (int)DAT_00715830);
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x58:
        strcat((int)&_f.name, (int)DAT_00715840);
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x4e:
        strcat((int)&_f.name, "im0019_2.pcx");
        _f.x_4 = -1;
        _f.local_1c = 0;
        break;
    case 0x59:
        strcat((int)&_f.name, (int)DAT_00715860);
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x5a:
        FUN_00410870((int)&_f.name);
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x50:
        strcat((int)&_f.name, (int)DAT_00715870);
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x40:
        strcat((int)&_f.name, "customd.pcx");
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x63:
        strcat((int)&_f.name, "custom.pcx");
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x17:
    case 0x3f:
        strcat((int)&_f.name, "title.pcx");
        _f.x_4 = 0;
        _f.local_1c = 0;
        break;
    case 0x38:
        _f.local_1c = 0;
        _f.x_4 = 0;
        strcat((int)&_f.name, "hoticons.pcx");
        break;
    case 0x2d:
        _f.local_1c = 0;
    case 1:
        strcat((int)&_f.name, (int)DAT_006b4700);
        _f.local_128 = 0xe0;
        _f.local_530 = 1;
        _f.x_4 = 0xa;
        break;
    case 0x1d:
        strcat((int)&_f.name, "opt13.pcx");
        if (page_context == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_530 = 1;
        _f.x_4 = 0x50;
        break;
    case 0x54:
        strcat((int)&_f.name, "testint.pcx");
        _f.local_1c = 0;
        _f.x_4 = 0;
        break;
    case 0x64:
        strcat((int)&_f.name, "tvstudio.pcx");
        _f.local_1c = 0;
        _f.x_4 = 0;
        break;
    case 0x65:
        strcat((int)&_f.name, "tvcover.pcx");
        _f.local_1c = 0;
        _f.x_4 = 0;
        break;
    case 0x69:
        strcat((int)&_f.name, "hiscores.pcx");
        break;
    }
    if ((DAT_00715080 + 0) != background) {
        load_backdrop((int)&_f.name, 0x14);
        if (_f.local_1c != 0) {
            FUN_0040d500();
        }
        switch (background) {
        case 0x2d:
            load_backdrop("build.pcx", 0x34);
            FUN_00450820();
            break;
        case 0x43:
            *(short *)&_f.local_548 = teams[player_team].chassis_percent;
            _f.local_544 = 0;
            _f.local_540 = 0;
            _f.local_53c = (_f.local_548 & 0xffff) * 0x1fc / 0x64 + 0x28;
            _f.local_538 = 0x1cc;
            FUN_00409ba0(0xe, 0x30, 0xb4, 0x91, 0x700);
            FUN_004129e0("cars\\10.pcx", (int)&_f.local_544, 0x14);
            break;
        case 0x50:
        case 0x55:
            draw_picture(0, 0x222, 0x14, 0x40, 0x20, (int)DAT_0066d410);
            break;
        case 0x21:
            FUN_00519640();
            break;
        }
        save_screen();
        DAT_00715080 = background;
    }
    else {
        restore_screen();
    }
    if (_f.x_4 != 0) {
        _f.local_550 = 0;
        _f.x = _f.x_4;
        if (_f.x_2 == 0) {
            _f.x_2 = _f.x_4;
        }
        if (_f.y_2 == 0) {
            _f.y_2 = _f.y + 0x25;
        }
        if (background != 0xd && background != 0x46 && _f.x_4 > 0x140) {
            _f.local_550 = 2;
            _f.x_4 -= 0x20;
        }
        if (_f.x_2 != -1) {
            _f.old_colour = text_colour;
            text_colour = 0xa;
            if ((_f.local_550 & 2) != 0) {
                draw_text((int)(team_names + teams[_f.team].name * 0x14), _f.x_2 + 2 - text_width((int)(team_names + teams[_f.team].name * 0x14), 9), _f.y_2 + 2, 9);
            }
            else {
                _f.x_3 = draw_text((int)(team_names + teams[_f.team].name * 0x14), _f.x_2 + 2, _f.y_2 + 2, 9);
            }
            text_colour = (char)_f.local_128;
            if ((_f.local_550 & 2) != 0) {
                draw_text((int)(team_names + teams[_f.team].name * 0x14), _f.x_2 - text_width((int)(team_names + teams[_f.team].name * 0x14), 9), _f.y_2, 9);
            }
            else {
                _f.x_3 = draw_text((int)(team_names + teams[_f.team].name * 0x14), _f.x_2, _f.y_2, 9);
            }
            if (_f.local_530 != 0) {
                if (_f.engine == -1) {
                    _f.engine = teams[_f.team].engine;
                }
                _f.x_3 += 0xe;
                if (_f.engine < 0x10) {
                    text_colour = 0xa;
                    draw_text((int)(manufacturer_names + _f.engine * 0x14), _f.x_3 + 2, _f.y_2 + 2, 9);
                    text_colour = 0xdc;
                    draw_text((int)(manufacturer_names + _f.engine * 0x14), _f.x_3, _f.y_2, 9);
                }
            }
            text_colour = (char)_f.old_colour;
        }
        if (_f.x_4 > 0) {
            if ((player_team + 0) != _f.team) {
                load_file_block("compicon.edy", (int)_f.pictures, 0x400, teams[_f.team].logo);
            }
            draw_picture(0, _f.x_4, _f.y, 0x20, 0x20, (int)_f.pictures);
        }
    }
    if (_f.local_1c == 1) {
        team_bar_shown = 1;
        FUN_00407bb0(player_team, 4);
    }
    else {
        team_bar_shown = 0;
    }
}
