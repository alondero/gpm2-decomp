// MATCH: exact
// Oracle function at virtual address 0x00520f60.

extern int network_player;
extern int network_mode;
extern short DAT_0066d1ac;
extern short DAT_0066d266;
extern unsigned char session_type;
void show_area();
void draw_bar();
void restore_area();
void send_race_action();

void FUN_00520f60(int pp, int mm, int now)
{
    struct frame {
        int value;
        int y;
        int x;
        int xx;
    } f;

    f.xx = 0x86;
    f.x = 0x1e;
    f.y = 0x1ac;
    if (session_type == 2) {
        if (mm != 0) {
            f.value = (pp + 0) * f.xx / mm;
        } else {
            f.value = 0;
        }
        restore_area(f.x, f.y, 0x8d, 0x1c);
        draw_bar(f.x + 4, f.y + 5, f.xx, 0x15, f.value, f.xx, 4);
        if (now != 0) {
            show_area(f.x, f.y, 0x8d, 0x1c);
        }
        if (network_mode != 0 && network_player + 0 == 0) {
            send_race_action(0, 0, 0x67, DAT_0066d266, DAT_0066d1ac);
        }
    }
}
