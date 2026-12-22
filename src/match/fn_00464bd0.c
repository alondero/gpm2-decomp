// MATCH: exact
// Oracle function at virtual address 0x00464bd0.

extern int network_mode;
extern char DAT_0069f03d[];
extern char DAT_0069f16c[];
extern int send_packet();

void send_acquired_part(int team, char other_team, int component, char is_bought)
{
#pragma pack(push, 1)
    struct {
        int i;
        char data;
        char team;
        char component;
        char local_11;
        char pad_1[16];
    } _f;
#pragma pack(pop)

    _f.i = 0;
    if (network_mode == 0) {
    }
    else {
        _f.data = is_bought;
        if (component >= 0x13) {
            _f.team = other_team;
            _f.component = component - 0x13;
            _f.local_11 = ((char (*)[3704])(DAT_0069f03d + component))[team][0];
            send_packet(0x65, 0, 0xfe, 0, (int)&_f.data, 4);
        }
        else {
            _f.team = other_team;
            _f.component = (char)component;
            for (_f.i = 0; _f.i < 0x10; _f.i++) {
                *(char *)((char *)&_f.local_11 + _f.i) = *(char *)(DAT_0069f16c + team * 0xe78 + _f.i + component * 0x10);
            }
            send_packet(0x66, 0, 0xfe, 0, (int)&_f.data, 0x13);
        }
    }
}
