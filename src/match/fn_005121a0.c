// MATCH: exact
// Oracle function at virtual address 0x005121a0.

extern unsigned char driver_message_first[];
extern short focus_car;
extern char race_message_texts[];
extern unsigned char driver_message_next[];
int draw_panel_text();

void draw_driver_messages_panel()
{
    int local_1;
    int local_2;
    int local_c;
    int local_10;

    local_2 = driver_message_first[focus_car];
    local_1 = driver_message_next[focus_car];
    local_c = 0x10;
    local_10 = 0;
    for (; local_10 < 0xa; local_10++) {
        local_c += 0x10;
        draw_panel_text(&race_message_texts[local_10 * 151], 0x14, local_c, 0, 0xb);
    }
}
