// MATCH: exact
// Oracle function at virtual address 0x00509970.

extern unsigned char packet_buffer[];
extern int packet_count;
extern int link_app;
extern int network_mode;
extern int DAT_0071b974;
extern char DAT_0071b988;
extern char DAT_0071b98c;
extern char DAT_0071b990;
extern unsigned char DAT_0071b9e8;
void read_serial_link();
void watch_serial_link();

void poll_serial_link(void)
{
    int oo;
    int ff;
    int rr;

    oo = *(int *)(link_app + 0x866);
    if (DAT_0071b988 != 0 || oo == 0) {
        return;
    }
    if (DAT_0071b9e8 != 0) {
        return;
    }
    if (DAT_0071b990 > 0 && (packet_count == 0 || DAT_0071b974 != 0)) {
    } else {
    }
    if (network_mode == 0x63 || network_mode == 1) {
        ff = 1;
    } else {
        ff = 0;
    }
    if (ff == 0 || DAT_0071b98c == 1) {
        return;
    }
    DAT_0071b9e8 = 1;
    rr = (*(int (__fastcall **)(int, int, int))(oo + 0x5c))(oo, (int)packet_buffer, 0x7f);
    if (*(unsigned int *)(oo + 0x18) > 0) {
        packet_buffer[*(int *)(oo + 0x18)] = 0;
        if (packet_buffer[0] == 0xab) {
            read_serial_link();
        }
    }
    watch_serial_link();
    DAT_0071b9e8 = 0;
}
