// MATCH: exact
// Oracle function at virtual address 0x00513300.

extern unsigned int network_mode;
extern unsigned int DAT_00638ba8;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int DAT_00718758;
extern unsigned int DAT_0071be78;
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int FUN_005134f0(int player, int slot);
int FUN_005131c0(int team, unsigned int seat, int param_3);
int FUN_00531520(int record);

void FUN_00513300(int target, unsigned int seat, unsigned int param_3)
{
    struct {
        unsigned int data;
        int local_40;
        unsigned int local_3c;
        unsigned int local_38;
        unsigned int local_34;
        unsigned int local_30;
        unsigned int seat;
        unsigned int local_28;
        unsigned int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        unsigned int local_10;
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.data = 2;
    s.local_40 = (int)session_started;
    s.local_3c = (unsigned int)session_type;
    s.local_38 = 0;
    s.local_34 = 0;
    s.local_30 = 0;
    s.seat = seat;
    s.local_28 = param_3;
    s.local_24 = (unsigned int)race_flags;
    s.local_20 = DAT_00718758;
    s.local_1c = 0;
    s.local_18 = 0;
    s.local_14 = 0;
    s.local_10 = 0;
    s.local_c = 0;
    s.local_8 = 0;
    if (network_mode != 0) {
        FUN_00531520(target);
        s.local_38 = FUN_005134f0(target, 0);
        s.local_34 = FUN_005134f0(target, 1);
        s.local_30 = FUN_005134f0(target, 2);
        s.local_1c = (int)*(short *)(target * 0x1212 + 6 + DAT_00638ba8);
        s.local_18 = (int)*(short *)((target * 3 + 1) * 0x606 + 6 + DAT_00638ba8);
        s.local_14 = (int)*(short *)((target * 3 + 2) * 0x606 + 6 + DAT_00638ba8);
        s.local_10 = (unsigned int)*(unsigned char *)(target * 0x1212 + 0x21 + DAT_00638ba8);
        s.local_c = (unsigned int)*(unsigned char *)((target * 3 + 1) * 0x606 + 0x21 + DAT_00638ba8);
        s.local_8 = (unsigned int)*(unsigned char *)((target * 3 + 2) * 0x606 + 0x21 + DAT_00638ba8);
        if ((DAT_00718758 == 0) && (DAT_0071be78 != 0)) {
        }
        else {
            send_packet(0x1d, 0, target, 0, &s.data, 0x40);
        }
        goto done;
        FUN_005131c0(target, seat, 1);
    }
done:
    ;
}
