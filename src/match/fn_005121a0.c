// MATCH: exact
// Oracle function at virtual address 0x005121a0.

extern unsigned char driver_message_first[];
extern short focus_car;
extern char race_message_texts[];
extern unsigned char driver_message_next[];
int draw_panel_text();

void draw_driver_messages_panel()
{
    int aa[4];

    aa[2] = driver_message_first[focus_car];
    aa[3] = driver_message_next[focus_car];
    aa[1] = 0x10;
    aa[0] = 0;
    for (; aa[0] < 0xa; aa[0]++) {
        aa[1] += 0x10;
        draw_panel_text(&race_message_texts[aa[0] * 151], 0x14, aa[1], 0, 0xb);
    }
}
