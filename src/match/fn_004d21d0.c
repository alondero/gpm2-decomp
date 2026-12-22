// MATCH: exact
// Oracle function at virtual address 0x004d21d0.

extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int scratch_buffer;
int load_file();
int work_out_performance();
int FUN_004d2240();

void FUN_004d21d0()
{
    control_pictures = page_button_pictures;
    page_choice_1 = 0;
    page_choice_2 = 0;
    load_file("opt13but.edy", scratch_buffer, 0xc78);
    load_file("general.edy", page_button_pictures, 0x14a0);
    FUN_004d2240();
    work_out_performance(0);
}
