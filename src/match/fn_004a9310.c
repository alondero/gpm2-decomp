// MATCH: exact
// Oracle function at virtual address 0x004a9310.

extern int network_player;
extern int network_mode;
extern char weather_now;
extern char target_weather;
extern short race_view_on;
extern unsigned short race_flags;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
unsigned int car_is_running(int car);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);

void send_running_cars(void)
{
    struct frame {
        int car;
        unsigned char count;
        unsigned char values [39];
        unsigned char *ptr;
    } f;

    f.ptr = f.values;
    if ((((network_mode != 0) && (network_player == 0)) && ((network_mode == 99 || (network_mode == 1)))
        ) && (race_view_on == 0)) {
        f.count = 0;
        for (f.car = 0; f.car < 0x27; f.car = f.car + 1) {
            if (car_is_running(f.car) != 0) {
                *f.ptr = (unsigned char)f.car;
                f.ptr = f.ptr + 1;
                f.count++;
            }
        }
        send_packet(0x61, 0, 0xfd, 0, &f.count, (int)f.ptr - (int)&f.count);
    }
    if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
        send_car_action(1, 0, 0x66, (int)target_weather, (int)weather_now);
    }
}
