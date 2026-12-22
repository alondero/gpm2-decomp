// MATCH: exact
// Oracle function at virtual address 0x004a9310.

extern int network_player;
extern int network_mode;
extern char weather_now;
extern char target_weather;
extern short DAT_0066d40a;
extern unsigned short race_flags;
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
unsigned int car_is_running(int param_1);
int FUN_005329d0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004a9310(void)
{
    struct frame {
        int local_34;
        unsigned char count;
        unsigned char values [39];
        unsigned char *ptr;
    } f;

    f.ptr = f.values;
    if ((((network_mode != 0) && (network_player == 0)) && ((network_mode == 99 || (network_mode == 1)))
        ) && (DAT_0066d40a == 0)) {
        f.count = 0;
        for (f.local_34 = 0; f.local_34 < 0x27; f.local_34 = f.local_34 + 1) {
            if (car_is_running(f.local_34) != 0) {
                *f.ptr = (unsigned char)f.local_34;
                f.ptr = f.ptr + 1;
                f.count++;
            }
        }
        send_packet(0x61, 0, 0xfd, 0, &f.count, (int)f.ptr - (int)&f.count);
    }
    if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
        FUN_005329d0(1, 0, 0x66, (int)target_weather, (int)weather_now);
    }
}
