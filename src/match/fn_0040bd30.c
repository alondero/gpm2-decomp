// MATCH: exact
// Oracle function at virtual address 0x0040bd30.

#include "team.h"

extern short DAT_00645d02;
extern char DAT_0066d410[];
extern int page_choice_1;
extern char team_names[];
extern char DAT_006b4700[];
extern char manufacturer_names[];
extern char DAT_006daf00[];
extern short player_team;
extern char text_colour;
extern int DAT_006e8b04;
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

void draw_page_background(char param_1)
{
#pragma pack(push, 1)
    struct {
        int local_554;
        int local_550;
        int local_54c;
        int local_548;
        int local_544;
        int local_540;
        int local_53c;
        int local_538;
        int local_534;
        int local_530;
        int local_52c;
        char local_528[1024];
        int local_128;
        int local_124;
        char local_120;
        char pad_1[259];
        unsigned char local_1c;
        char pad_2[3];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1c = 1;
    _f.local_c = 0;
    _f.local_8 = 0x1e;
    _f.local_14 = 0x186;
    _f.local_534 = 0;
    _f.local_4 = 0;
    _f.local_124 = player_team;
    _f.local_10 = 0;
    _f.local_128 = 0xe0;
    _f.local_530 = 0;
    _f.local_52c = -1;
    memcpy((int)_f.local_528, (int)DAT_006daf00, 0x400);
    _f.local_120 = 0;
    _f.local_52c = FUN_004f16f0(player_team);
    switch (param_1) {
    case 0xc:
        strcat((int)&_f.local_120, "carint.pcx");
        _f.local_14 = 0x189;
        _f.local_8 = 9;
        _f.local_124 = page_choice_1;
        if (DAT_00645d02 == 5 || DAT_00645d02 == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0xb:
        strcat((int)&_f.local_120, "carext.pcx");
        _f.local_14 = 0x189;
        _f.local_8 = 9;
        _f.local_124 = page_choice_1;
        if (DAT_00645d02 == 5 || DAT_00645d02 == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0xa:
        _f.local_14 = 0x189;
        _f.local_8 = 0x13;
        strcat((int)&_f.local_120, "bench2.pcx");
        _f.local_124 = page_choice_1;
        if (DAT_00645d02 == 5 || DAT_00645d02 == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0x5c:
        strcat((int)&_f.local_120, "carsetup.pcx");
        _f.local_14 = 0x189;
        _f.local_8 = 9;
        _f.local_124 = page_choice_1;
        if (DAT_00645d02 == 5 || DAT_00645d02 == 7) {
            _f.local_1c = 0;
        }
        break;
    case 0x5d:
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "drsetup.pcx");
        break;
    case 0x41:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "blankbk.pcx");
        break;
    case 0x45:
        strcat((int)&_f.local_120, "blankbk1.pcx");
        _f.local_530 = 1;
        break;
    case 0x42:
        strcat((int)&_f.local_120, "site.pcx");
        _f.local_530 = 0;
        break;
    case 0x35:
        strcat((int)&_f.local_120, "wind.pcx");
        break;
    case 0x5b:
        if (DAT_00645d02 != 0) {
            _f.local_1c = 0;
        }
        if (DAT_00645d02 != 7) {
            _f.local_530 = 1;
        }
        else {
            _f.local_8 = 0x16;
        }
        strcat((int)&_f.local_120, "mechrep.pcx");
        break;
    case 0x51:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "buyparts.pcx");
        _f.local_530 = 1;
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        break;
    case 2:
        strcat((int)&_f.local_120, "cd2.pcx");
        _f.local_530 = 1;
        _f.local_14 += 2;
        break;
    case 3:
        strcat((int)&_f.local_120, "ce2.pcx");
        _f.local_530 = 1;
        _f.local_14 += 2;
        break;
    case 4:
        strcat((int)&_f.local_120, "cm2.pcx");
        _f.local_530 = 1;
        _f.local_14 += 2;
        break;
    case 5:
        strcat((int)&_f.local_120, "cman2.pcx");
        _f.local_530 = 1;
        _f.local_14 += 2;
        break;
    case 6:
        strcat((int)&_f.local_120, "perdr.pcx");
        _f.local_8 = -1;
        _f.local_534 = 5;
        _f.local_4 = 0x1ae;
        _f.local_124 = DAT_006e8b04;
        _f.local_530 = 1;
        _f.local_52c = FUN_004f16f0(_f.local_124);
        break;
    case 0x2c:
        _f.local_8 = 0x1e;
        strcat((int)&_f.local_120, "injured.pcx");
        _f.local_530 = 1;
        break;
    case 8:
        strcat((int)&_f.local_120, "approdrv.pcx");
        _f.local_8 = 0;
        break;
    case 9:
        strcat((int)&_f.local_120, "drrenew.pcx");
        _f.local_8 = 0;
        break;
    case 7:
        strcat((int)&_f.local_120, "approper.pcx");
        _f.local_8 = 0;
        break;
    case 0x20:
        _f.local_8 = 0x75;
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "peracc.pcx");
        _f.local_1c = 0;
        break;
    case 0x23:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "res_dr.pcx");
        break;
    case 0x24:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "res_tm.pcx");
        break;
    case 0x3c:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
            _f.local_8 = 0;
        }
        else {
            _f.local_530 = 1;
        }
        strcat((int)&_f.local_120, "pastwins.pcx");
        break;
    case 0x21:
        _f.local_1c = 0;
    case 0x22:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "lastrace.pcx");
        break;
    case 0x66:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "lastpit.pcx");
        break;
    case 0x67:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "lastlap.pcx");
        break;
    case 0x68:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "lastpos.pcx");
        break;
    case 0x3b:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "dyearly.pcx");
        break;
    case 0x53:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "dyearly7.pcx");
        break;
    case 0x4b:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "res_dr2.pcx");
        break;
    case 0x4c:
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "res_tm2.pcx");
        break;
    case 0x29:
        _f.local_1c = 0;
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "lifetime.pcx");
        break;
    case 0x3e:
        _f.local_530 = 1;
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        strcat((int)&_f.local_120, "achieve.pcx");
        break;
    case 0x14:
        _f.local_530 = 1;
        _f.local_8 = 0x24;
        _f.local_14 += 2;
        strcat((int)&_f.local_120, "rad_des.pcx");
        break;
    case 0x62:
        strcat((int)&_f.local_120, "rad_proj.pcx");
        _f.local_8 = 0x24;
        _f.local_14 += 2;
        break;
    case 0x15:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "rad_mech.pcx");
        break;
    case 0x27:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "rad_spy.pcx");
        break;
    case 0x28:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "rad_spya.pcx");
        break;
    case 0x43:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "wind2.pcx");
        break;
    case 0xd:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "spnsrs.pcx");
        break;
    case 0xf:
        _f.local_14 = 0x186;
        _f.local_8 = 5;
        strcat((int)&_f.local_120, "spondeal.pcx");
        break;
    case 0x33:
        strcat((int)&_f.local_120, "toyshop.pcx");
        _f.local_8 = 0;
        break;
    case 0x46:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "sponcont.pcx");
        break;
    case 0x34:
        strcat((int)&_f.local_120, "phone.pcx");
        _f.local_8 = 0;
        break;
    case 0x36:
        _f.local_1c = 0;
        strcat((int)&_f.local_120, "news.pcx");
        _f.local_8 = 0;
        break;
    case 0x37:
        _f.local_1c = 0;
        strcat((int)&_f.local_120, "news2.pcx");
        _f.local_8 = 0;
        break;
    case 0x32:
        _f.local_1c = 0;
        strcat((int)&_f.local_120, "transpor.pcx");
        _f.local_530 = 1;
        _f.local_124 = page_choice_1;
        _f.local_52c = FUN_004f16f0(_f.local_124);
        load_team_logo();
        break;
    case 0x31:
        strcat((int)&_f.local_120, "announce.pcx");
        _f.local_1c = 0;
        _f.local_8 = 0;
        break;
    case 0x5e:
        strcat((int)&_f.local_120, "failure.pcx");
        _f.local_1c = 0;
        _f.local_534 = -1;
        _f.local_8 = _f.local_534;
        break;
    case 0x48:
        strcat((int)&_f.local_120, "awinner2.pcx");
        _f.local_8 = -1;
        _f.local_1c = 0;
        break;
    case 0x49:
        strcat((int)&_f.local_120, "awinner.pcx");
        _f.local_8 = -1;
        _f.local_1c = 0;
        break;
    case 0x2e:
        _f.local_1c = 0;
        _f.local_8 = 0x32;
        strcat((int)&_f.local_120, "scrut.pcx");
        break;
    case 0x6a:
        strcat((int)&_f.local_120, (int)DAT_007156f4);
        _f.local_8 = 0x32;
        _f.local_530 = 1;
        break;
    case 0x2f:
        _f.local_8 = 0;
        _f.local_1c = 0;
        strcat((int)&_f.local_120, (int)DAT_00715700);
        break;
    case 0x60:
        _f.local_1c = 0;
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "carlaps.pcx");
        break;
    case 0x61:
        _f.local_1c = 0;
        _f.local_8 = 0x32;
        _f.local_14 += 2;
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "cardata.pcx");
        break;
    case 0x11:
        strcat((int)&_f.local_120, "profloss.pcx");
        _f.local_530 = 1;
        _f.local_8 = 0x32;
        break;
    case 0x18:
        strcat((int)&_f.local_120, "bank.pcx");
        _f.local_530 = 1;
        break;
    case 0x19:
        strcat((int)&_f.local_120, "insu.pcx");
        _f.local_530 = 1;
        break;
    case 0x13:
        _f.local_1c = 0;
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "teamsite.pcx");
        break;
    case 0x1e:
        strcat((int)&_f.local_120, "desk.pcx");
        break;
    case 0x39:
        strcat((int)&_f.local_120, "stafflis.pcx");
        _f.local_124 = page_choice_1;
        _f.local_534 = 0x2b;
        _f.local_8 = -1;
        _f.local_530 = 1;
        _f.local_52c = FUN_004f16f0(_f.local_124);
        break;
    case 0x30:
        strcat((int)&_f.local_120, "rulebook.pcx");
        _f.local_8 = 0x32;
        _f.local_530 = 1;
        break;
    case 0x2a:
        strcat((int)&_f.local_120, "diary.pcx");
        _f.local_8 = 0;
        break;
    case 0x52:
        strcat((int)&_f.local_120, "diary17.pcx");
        _f.local_14 += 0xa;
        _f.local_8 = 5;
        break;
    case 0x1c:
        strcat((int)&_f.local_120, "spare.pcx");
        _f.local_530 = 1;
        break;
    case 0x26:
        strcat((int)&_f.local_120, "fuel.pcx");
        _f.local_530 = 1;
        break;
    case 0x1a:
        strcat((int)&_f.local_120, "security.pcx");
        _f.local_530 = 1;
        break;
    case 0x1b:
        strcat((int)&_f.local_120, "tyre.pcx");
        _f.local_530 = 1;
        break;
    case 0x2b:
        _f.local_530 = 1;
        strcat((int)&_f.local_120, "engine.pcx");
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        break;
    case 0x4f:
        strcat((int)&_f.local_120, "fialogo.pcx");
        _f.local_8 = -1;
        _f.local_1c = 0;
        break;
    case 0x4a:
        strcat((int)&_f.local_120, (int)DAT_007157ec);
        _f.local_8 = -1;
        _f.local_1c = 0;
        break;
    case 0x3d:
        strcat((int)&_f.local_120, "end.pcx");
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x55:
        strcat((int)&_f.local_120, "im0012_2.pcx");
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x47:
        strcat((int)&_f.local_120, "im0013_3.pcx");
        _f.local_8 = -1;
        _f.local_1c = 0;
        break;
    case 0x56:
        strcat((int)&_f.local_120, (int)DAT_00715820);
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x57:
        strcat((int)&_f.local_120, (int)DAT_00715830);
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x58:
        strcat((int)&_f.local_120, (int)DAT_00715840);
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x4e:
        strcat((int)&_f.local_120, "im0019_2.pcx");
        _f.local_8 = -1;
        _f.local_1c = 0;
        break;
    case 0x59:
        strcat((int)&_f.local_120, (int)DAT_00715860);
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x5a:
        FUN_00410870((int)&_f.local_120);
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x50:
        strcat((int)&_f.local_120, (int)DAT_00715870);
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x40:
        strcat((int)&_f.local_120, "customd.pcx");
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x63:
        strcat((int)&_f.local_120, "custom.pcx");
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x17:
    case 0x3f:
        strcat((int)&_f.local_120, "title.pcx");
        _f.local_8 = 0;
        _f.local_1c = 0;
        break;
    case 0x38:
        _f.local_1c = 0;
        _f.local_8 = 0;
        strcat((int)&_f.local_120, "hoticons.pcx");
        break;
    case 0x2d:
        _f.local_1c = 0;
    case 1:
        strcat((int)&_f.local_120, (int)DAT_006b4700);
        _f.local_128 = 0xe0;
        _f.local_530 = 1;
        _f.local_8 = 0xa;
        break;
    case 0x1d:
        strcat((int)&_f.local_120, "opt13.pcx");
        if (DAT_00645d02 == 0xa) {
            _f.local_1c = 0;
        }
        _f.local_530 = 1;
        _f.local_8 = 0x50;
        break;
    case 0x54:
        strcat((int)&_f.local_120, "testint.pcx");
        _f.local_1c = 0;
        _f.local_8 = 0;
        break;
    case 0x64:
        strcat((int)&_f.local_120, "tvstudio.pcx");
        _f.local_1c = 0;
        _f.local_8 = 0;
        break;
    case 0x65:
        strcat((int)&_f.local_120, "tvcover.pcx");
        _f.local_1c = 0;
        _f.local_8 = 0;
        break;
    case 0x69:
        strcat((int)&_f.local_120, "hiscores.pcx");
        break;
    }
    if ((DAT_00715080 + 0) != param_1) {
        load_backdrop((int)&_f.local_120, 0x14);
        if (_f.local_1c != 0) {
            FUN_0040d500();
        }
        switch (param_1) {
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
        DAT_00715080 = param_1;
    }
    else {
        restore_screen();
    }
    if (_f.local_8 != 0) {
        _f.local_550 = 0;
        _f.local_54c = _f.local_8;
        if (_f.local_534 == 0) {
            _f.local_534 = _f.local_8;
        }
        if (_f.local_4 == 0) {
            _f.local_4 = _f.local_14 + 0x25;
        }
        if (param_1 != 0xd && param_1 != 0x46 && _f.local_8 > 0x140) {
            _f.local_550 = 2;
            _f.local_8 -= 0x20;
        }
        if (_f.local_534 != -1) {
            _f.local_554 = text_colour;
            text_colour = 0xa;
            if ((_f.local_550 & 2) != 0) {
                draw_text((int)(team_names + teams[_f.local_124].name * 0x14), _f.local_534 + 2 - text_width((int)(team_names + teams[_f.local_124].name * 0x14), 9), _f.local_4 + 2, 9);
            }
            else {
                _f.local_18 = draw_text((int)(team_names + teams[_f.local_124].name * 0x14), _f.local_534 + 2, _f.local_4 + 2, 9);
            }
            text_colour = (char)_f.local_128;
            if ((_f.local_550 & 2) != 0) {
                draw_text((int)(team_names + teams[_f.local_124].name * 0x14), _f.local_534 - text_width((int)(team_names + teams[_f.local_124].name * 0x14), 9), _f.local_4, 9);
            }
            else {
                _f.local_18 = draw_text((int)(team_names + teams[_f.local_124].name * 0x14), _f.local_534, _f.local_4, 9);
            }
            if (_f.local_530 != 0) {
                if (_f.local_52c == -1) {
                    _f.local_52c = teams[_f.local_124].engine;
                }
                _f.local_18 += 0xe;
                if (_f.local_52c < 0x10) {
                    text_colour = 0xa;
                    draw_text((int)(manufacturer_names + _f.local_52c * 0x14), _f.local_18 + 2, _f.local_4 + 2, 9);
                    text_colour = 0xdc;
                    draw_text((int)(manufacturer_names + _f.local_52c * 0x14), _f.local_18, _f.local_4, 9);
                }
            }
            text_colour = (char)_f.local_554;
        }
        if (_f.local_8 > 0) {
            if ((player_team + 0) != _f.local_124) {
                load_file_block("compicon.edy", (int)_f.local_528, 0x400, teams[_f.local_124].logo);
            }
            draw_picture(0, _f.local_8, _f.local_14, 0x20, 0x20, (int)_f.local_528);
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
