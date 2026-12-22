// MATCH: exact
// Oracle function at virtual address 0x00519530.

extern int page_choice_1;
void load_backdrop();
void draw_page_background();
void draw_race_flag();
void FUN_005197b0();
void FUN_0051a3e0();
void FUN_0051ae30();
void FUN_0051b890();
void draw_car_data_page();
void draw_fastest_pit_times_page();

void draw_race_list_page(void)
{
    switch (page_choice_1) {
    case 0:
        load_backdrop("lastpos.pcx", 4);
        draw_race_flag();
        FUN_005197b0();
        break;
    case 1:
        load_backdrop("lastrace.pcx", 4);
        draw_race_flag();
        FUN_0051a3e0();
        break;
    case 3:
        load_backdrop("lastlap.pcx", 4);
        draw_race_flag();
        FUN_0051ae30();
        break;
    case 5:
        load_backdrop("im0012_2.pcx", 4);
        FUN_0051b890();
        break;
    case 6:
        draw_car_data_page();
        break;
    case 9:
        draw_fastest_pit_times_page();
        break;
    default:
        load_backdrop("lastrace.pcx", 4);
        draw_page_background(0x22);
        draw_race_flag();
        break;
    }
}
