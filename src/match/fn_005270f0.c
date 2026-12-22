// MATCH: exact
// Oracle function at virtual address 0x005270f0.

extern int setup_is_for_testing;
extern short page_context;
extern int circuit_choice_from_setup;
extern short season_tracks[];
extern short race_index;
void show_main_page();
void load_icon_bar();
void load_car_setup_page();

#pragma pack(push, 1)
struct mode_record {
    char data[148];
};
#pragma pack(pop)

extern struct mode_record DAT_006ac440;
extern struct mode_record DAT_006b65f0[];

void return_from_testing()
{
    int pp;

    DAT_006ac440 = DAT_006b65f0[season_tracks[race_index]];
    load_icon_bar();
    pp = 1;
    goto dispatch;
body:
    if (circuit_choice_from_setup == 0) {
        show_main_page();
    } else {
        page_context = 0;
        setup_is_for_testing = 0;
        load_car_setup_page();
    }
    goto end;
dead:
    goto end;
dispatch:
    goto body;
end:
    ;
}
