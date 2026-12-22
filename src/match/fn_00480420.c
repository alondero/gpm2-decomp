// MATCH: exact
// Oracle function at virtual address 0x00480420.

typedef int code();

extern unsigned int DAT_0054df34;
extern unsigned int network_player;
extern int network_players;
extern unsigned int network_mode;
extern unsigned int DAT_00638ba8;
extern short DAT_00638cf0;
extern unsigned short focus_car;
extern unsigned int DAT_00651108;
extern unsigned int DAT_0066d1a8;
extern unsigned short DAT_0066d40a;
extern unsigned char session_type;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
extern unsigned int DAT_0071b634;
extern unsigned int _DAT_0066d3b8;
int FUN_004805b0(void);
int FUN_004a2080(code *param_1, int param_2);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_0052bcb0(void);
int FUN_00531520(int param_1);
int FUN_00531890(int param_1, unsigned int param_2);
int FUN_00533c90(int param_1);

void FUN_00480420(void)
{
    struct {
        int loop;
        int values[5];
    } f;

    if (DAT_0054df34 != 0) {
        FUN_0052bcb0();
    }
    else {
        if (((network_mode != 0) && (network_player == 0)) && ((DAT_0066e508 & 8) == 0)) {
            f.values[0] = 0;
            for (f.loop = 1; (network_players + 0) > f.loop; f.loop = f.loop + 1) {
                FUN_00531520(f.loop);
                FUN_00531890(2, f.loop, 0);
                f.values[1] = (int)*(short *)(f.loop * 0x1212 + 0xc + DAT_00638ba8);
                f.values[2] = (int)*(short *)((f.loop * 3 + 1) * 0x606 + 0xc + DAT_00638ba8);
                f.values[3] = (int)*(short *)((f.loop * 3 + 2) * 0x606 + 0xc + DAT_00638ba8);
                f.values[4] = (unsigned int)session_type;
                if (DAT_0071b634 == 0) {
                    send_packet(0x1d, 0, f.loop, 0, f.values, 0x14);
                }
            }
        }
        if (network_mode != 0) {
            FUN_00533c90(0);
        }
        focus_car = DAT_00638cf0 * 3 + DAT_0067db2c;
        DAT_0066d40a = 1;
        FUN_004a2080(FUN_004805b0, 1);
        DAT_0066d1a8 = 0;
        DAT_00651108 = 0;
        _DAT_0066d3b8 = 1;
    }
}
