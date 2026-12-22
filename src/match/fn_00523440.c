// MATCH: exact
// Oracle function at virtual address 0x00523440.

extern unsigned char session_type;
extern short DAT_0061b262;
void stop_race_clock();
void FUN_004114f0();
void FUN_00411600();
void FUN_00411700();
void FUN_00411a40();
void show_sound_options_panel();
void show_race_stages_panel();
void show_race_news_options_panel();
void FUN_0040a750();
void show_advice_options_panel();
void show_credits_panel();
void FUN_0040a770();

int FUN_00523440(unsigned int param_1)
{
    if (session_type > 0 && param_1 < 0xa23f && DAT_0061b262 == 2) {
        stop_race_clock();
    }
    switch (param_1) {
    case 0x9c57:
        FUN_004114f0(0);
        break;
    case 0x9c58:
        FUN_00411600(4);
        break;
    case 0x9c59:
        FUN_00411600(0x80);
        break;
    case 0x9c54:
        FUN_00411700();
        break;
    case 0x9c55:
        FUN_00411a40();
        break;
    case 0x9c4b:
        show_sound_options_panel(1);
        break;
    case 0x9c4c:
        show_race_stages_panel();
        break;
    case 0x9c4d:
        show_race_news_options_panel();
        break;
    case 0x9c5e:
        FUN_0040a750();
        break;
    case 0x9c4f:
        show_advice_options_panel();
        break;
    case 0x9c5f:
        show_credits_panel();
        break;
    case 0x9c5d:
        FUN_0040a770();
        break;
    default:
        return 0;
    }
    return 1;
}
