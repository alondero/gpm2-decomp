// MATCH: exact
// Oracle function at virtual address 0x00506c40.

#include "network.h"

extern int outgoing_data;
extern char unread_packet_bytes[];
extern char outgoing_blocks[];
extern char kept_packet_memory[];
extern char transfer_header[];
extern int transfer_packets_sent;
extern int transfer_was_cancelled;
extern char arriving_header[];
extern int arriving_sent;
extern int arriving_done;
extern int packet_count;
extern char outgoing_event[];
extern int link_window;
extern int link_app;
extern int network_player;
extern int network_players;
extern int network_mode;
extern int link_packet_handler;
extern int link_is_blocked;
extern int send_packet_is_running;
struct block_18 { char bytes[18]; };
struct block_132 { char bytes[132]; };
extern int link_event();
extern int clear_shown_transfer();
extern int no_action();
extern int send_direct_play();
__declspec(dllimport) int __stdcall GlobalUnlock(int);
extern int memcpy();
extern int memset();
extern int sprintf();
extern int strlen();

int send_packet(int type, int send_options, int target, int flags, int data)
{
#pragma pack(push, 1)
    struct {
        char local_6c;
        char pad_1[1];
        int local_6a;
        char pad_2[4];
        int local_62;
        int local_5e;
        char pad_3[2];
        int result_2;
        char pad_4[8];
        int local_4c;
        int local_48;
        int local_44;
        char buffer;
        char pad_5[1];
        int type;
        int size;
        int player;
        int result;
        char pad_6[2];
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        char pad_7[4];
        int lparam;
        int other_player;
        char pad_8[4];
        int text;
        int i;
        int player_3;
    } _f;
#pragma pack(pop)

    _f.local_24 = link_window;
    if (link_is_blocked == 0 && network_mode == 1) {
        return 0;
    }
    if (send_packet_is_running == 0) {
        send_packet_is_running = 1;
        goto LAB_00506c8e;
    }
LAB_00506c8e:
    ;
    if (network_mode == 0x63 || network_mode == 1) {
        _f.local_28 = link_app;
        if (_f.local_28 == 0) {
            return 0;
        }
        else {
            if (*(int *)(_f.local_28 + 0x866) == 0) {
                return 0;
            }
        }
        if (send_options == 2 && packet_count > 0x1e) {
            return 0;
        }
    }
    else {
        if (network_mode == 2) {
        }
    }
    _f.local_4c = (int)&data;
    clear_shown_transfer();
    if (network_mode == 0x63 || network_mode == 1) {
        (*(int (__fastcall *)(int))*(int *)(*(int *)(_f.local_28 + 0x866) + 0x54))(*(int *)(_f.local_28 + 0x866));
    }
    transfer_was_cancelled = 0;
    switch (target) {
    case 0xfb:
    case 0xfe:
        _f.other_player = 0;
        _f.player_3 = network_players - 1;
        break;
    case 0xfd:
        _f.other_player = 1;
        _f.player_3 = network_players - 1;
        break;
    case 0xfc:
        _f.player_3 = 0;
        _f.other_player = _f.player_3;
        break;
    case 0xff:
        _f.player_3 = network_player;
        _f.other_player = _f.player_3;
        break;
    default:
        _f.player_3 = target;
        _f.other_player = _f.player_3;
        if (target < 0 || (network_players + 0) <= target) {
            return 0;
        }
        break;
    }
    _f.buffer = 0x1f;
    _f.type = type;
    _f.player = network_player;
    switch (type) {
    case 0:
        _f.local_4c += 4;
        _f.text = *(int *)(_f.local_4c - 4);
        _f.lparam = _f.text;
        _f.size = strlen(_f.text) + 1;
        break;
    case 9:
        flags |= 8;
        break;
    case 0xa:
        _f.local_4c += 4;
        _f.local_44 = *(int *)(_f.local_4c - 4);
        _f.lparam = (int)&_f.local_44;
        _f.size = 4;
        break;
    case 1:
        _f.local_4c += 4;
        _f.lparam = *(int *)(_f.local_4c - 4);
        _f.size = 0;
        break;
    case 8:
        _f.local_4c += 4;
        _f.local_44 = *(int *)(_f.local_4c - 4);
        _f.lparam = (int)&_f.local_44;
        _f.size = 4;
        break;
    case 3:
    case 7:
        _f.local_4c += 4;
        _f.local_2c = *(int *)(_f.local_4c - 4);
        _f.lparam = _f.local_2c;
        _f.size = 0x84;
        break;
    case 4:
        _f.local_4c += 4;
        _f.local_48 = *(int *)(_f.local_4c - 4);
        _f.lparam = _f.local_48;
        _f.size = 0x18;
        break;
    case 5:
        _f.local_4c += 4;
        _f.lparam = *(int *)(_f.local_4c - 4);
        _f.size = 0x1c;
        break;
    case 6:
        _f.local_4c += 4;
        _f.lparam = *(int *)(_f.local_4c - 4);
        _f.local_4c += 4;
        _f.size = *(int *)(_f.local_4c - 4);
        break;
    default:
        _f.local_4c += 4;
        _f.lparam = *(int *)(_f.local_4c - 4);
        _f.local_4c += 4;
        _f.size = *(int *)(_f.local_4c - 4);
        break;
    }
    *(struct block_18 *)outgoing_event = *(struct block_18 *)&_f.buffer;
    outgoing_data = _f.lparam;
    if (type == 3) {
        for (_f.i = _f.other_player; _f.player_3 >= _f.i; _f.i++) {
            if ((((&network_player)[0] + 0) == _f.i && target != 0xfe) || ((&network_player)[0] + 0) != _f.i) {
                (*(int *)(_f.local_2c + 0x18))++;
                if (_f.local_2c != (int)transfer_header) {
                    transfer_packets_sent++;
                }
            }
        }
        *(struct block_132 *)arriving_header = *(struct block_132 *)transfer_header;
    }
    else {
        arriving_sent = 0;
        arriving_done = 0;
    }
    memset((int)unread_packet_bytes, 0, 0x10);
    for (_f.i = _f.other_player; _f.player_3 >= _f.i; _f.i++) {
        if (((&network_player)[0] + 0) == _f.i) {
            if (target != 0xfe) {
                no_action("Self-Process msg:");
                link_event((int)&_f.buffer, _f.lparam);
            }
        }
        else {
            *(struct block_18 *)outgoing_event = *(struct block_18 *)&_f.buffer;
            outgoing_data = _f.lparam;
            sprintf((int)outgoing_blocks, "chunk size=%d  type=%d", _f.size, _f.type);
            no_action((int)outgoing_blocks);
            *(char *)outgoing_blocks = 0;
            memcpy((int)(outgoing_blocks + 1), (int)&_f.buffer, 0x12);
            memcpy((int)(outgoing_blocks + 0x13), outgoing_data, _f.size);
            if (_f.type == 0x17) {
                no_action("Send SM_MSG_LOAD_NET_FILE");
            }
            _f.result_2 = send_direct_play(link_players[network_player].connection, link_players[_f.i].connection, 1, (int)outgoing_blocks, _f.size + 0x13);
            goto LAB_005071e3;
            _f.result_2 = send_direct_play(link_players[network_player].connection, link_players[_f.i].connection, 0, (int)outgoing_blocks, _f.size + 0x13);
        LAB_005071e3:
            ;
            if (_f.result_2 >= 0) {
                *(struct block_18 *)&_f.local_6c = *(struct block_18 *)(outgoing_blocks + 1);
                _f.local_5e = _f.local_6a;
                _f.local_6a = 0xc;
                _f.local_6c = 1;
                if (network_player == 0) {
                    _f.local_62 = 1;
                }
                else {
                    _f.local_62 = 0;
                }
                (*(int (*)())link_packet_handler)((int)&_f.local_6c, 0);
            }
            else {
                no_action("Failed to DPlaySend");
            }
        }
    }
    _f.local_4c = 0;
    send_packet_is_running = 0;
    if ((flags & 8) != 0) {
        GlobalUnlock(*(int *)(kept_packet_memory + _f.local_20 * 0x32));
    }
    if ((send_options & 1) != 0) {
    }
    return _f.result;
}
