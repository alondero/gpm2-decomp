// MATCH: exact
// Oracle function at virtual address 0x00506c40.

extern int DAT_0054e8c8;
extern char DAT_0054e9a0[];
extern char DAT_0054e9b0[];
extern char DAT_0055d44c[];
extern char DAT_0055d530[];
extern int DAT_0055d548;
extern int DAT_0055dc00;
extern char DAT_0056c6b0[];
extern int DAT_0056c6c8;
extern int DAT_0056c6cc;
extern int DAT_0057b294;
extern char DAT_0057b2a0[];
extern int DAT_0057b2c0;
extern int DAT_0057b2ca;
extern int network_player;
extern int network_players;
extern int network_mode;
extern int DAT_0057b2f6;
extern char DAT_00589f1c[];
extern int DAT_0071b944;
extern int DAT_0071b9e0;
struct block_18 { char bytes[18]; };
struct block_132 { char bytes[132]; };
extern int FUN_005072d0();
extern int FUN_005080d0();
extern int FUN_00509b10();
extern int FUN_00538510();
__declspec(dllimport) int __stdcall GlobalUnlock(int);
extern int memcpy();
extern int memset();
extern int sprintf();
extern int strlen();

int send_packet(int param_1, int param_2, int param_3, int param_4, int param_5)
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
        int local_58;
        char pad_4[8];
        int local_4c;
        int local_48;
        int local_44;
        char local_40;
        char pad_5[1];
        int local_3e;
        int local_3a;
        int local_36;
        int local_32;
        char pad_6[2];
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        char pad_7[4];
        int local_18;
        int local_14;
        char pad_8[4];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_24 = DAT_0057b2c0;
    if (DAT_0071b944 == 0 && network_mode == 1) {
        return 0;
    }
    if (DAT_0071b9e0 == 0) {
        DAT_0071b9e0 = 1;
        goto LAB_00506c8e;
    }
LAB_00506c8e:
    ;
    if (network_mode == 0x63 || network_mode == 1) {
        _f.local_28 = DAT_0057b2ca;
        if (_f.local_28 == 0) {
            return 0;
        }
        else {
            if (*(int *)(_f.local_28 + 0x866) == 0) {
                return 0;
            }
        }
        if (param_2 == 2 && DAT_0057b294 > 0x1e) {
            return 0;
        }
    }
    else {
        if (network_mode == 2) {
        }
    }
    _f.local_4c = (int)&param_5;
    FUN_005080d0();
    if (network_mode == 0x63 || network_mode == 1) {
        (*(int (__fastcall *)(int))*(int *)(*(int *)(_f.local_28 + 0x866) + 0x54))(*(int *)(_f.local_28 + 0x866));
    }
    DAT_0055dc00 = 0;
    switch (param_3) {
    case 0xfb:
    case 0xfe:
        _f.local_14 = 0;
        _f.local_4 = network_players - 1;
        break;
    case 0xfd:
        _f.local_14 = 1;
        _f.local_4 = network_players - 1;
        break;
    case 0xfc:
        _f.local_4 = 0;
        _f.local_14 = _f.local_4;
        break;
    case 0xff:
        _f.local_4 = network_player;
        _f.local_14 = _f.local_4;
        break;
    default:
        _f.local_4 = param_3;
        _f.local_14 = _f.local_4;
        if (param_3 < 0 || (network_players + 0) <= param_3) {
            return 0;
        }
        break;
    }
    _f.local_40 = 0x1f;
    _f.local_3e = param_1;
    _f.local_36 = network_player;
    switch (param_1) {
    case 0:
        _f.local_4c += 4;
        _f.local_c = *(int *)(_f.local_4c - 4);
        _f.local_18 = _f.local_c;
        _f.local_3a = strlen(_f.local_c) + 1;
        break;
    case 9:
        param_4 |= 8;
        break;
    case 0xa:
        _f.local_4c += 4;
        _f.local_44 = *(int *)(_f.local_4c - 4);
        _f.local_18 = (int)&_f.local_44;
        _f.local_3a = 4;
        break;
    case 1:
        _f.local_4c += 4;
        _f.local_18 = *(int *)(_f.local_4c - 4);
        _f.local_3a = 0;
        break;
    case 8:
        _f.local_4c += 4;
        _f.local_44 = *(int *)(_f.local_4c - 4);
        _f.local_18 = (int)&_f.local_44;
        _f.local_3a = 4;
        break;
    case 3:
    case 7:
        _f.local_4c += 4;
        _f.local_2c = *(int *)(_f.local_4c - 4);
        _f.local_18 = _f.local_2c;
        _f.local_3a = 0x84;
        break;
    case 4:
        _f.local_4c += 4;
        _f.local_48 = *(int *)(_f.local_4c - 4);
        _f.local_18 = _f.local_48;
        _f.local_3a = 0x18;
        break;
    case 5:
        _f.local_4c += 4;
        _f.local_18 = *(int *)(_f.local_4c - 4);
        _f.local_3a = 0x1c;
        break;
    case 6:
        _f.local_4c += 4;
        _f.local_18 = *(int *)(_f.local_4c - 4);
        _f.local_4c += 4;
        _f.local_3a = *(int *)(_f.local_4c - 4);
        break;
    default:
        _f.local_4c += 4;
        _f.local_18 = *(int *)(_f.local_4c - 4);
        _f.local_4c += 4;
        _f.local_3a = *(int *)(_f.local_4c - 4);
        break;
    }
    *(struct block_18 *)DAT_0057b2a0 = *(struct block_18 *)&_f.local_40;
    DAT_0054e8c8 = _f.local_18;
    if (param_1 == 3) {
        for (_f.local_8 = _f.local_14; _f.local_4 >= _f.local_8; _f.local_8++) {
            if ((((&network_player)[0] + 0) == _f.local_8 && param_3 != 0xfe) || ((&network_player)[0] + 0) != _f.local_8) {
                (*(int *)(_f.local_2c + 0x18))++;
                if (_f.local_2c != (int)DAT_0055d530) {
                    DAT_0055d548++;
                }
            }
        }
        *(struct block_132 *)DAT_0056c6b0 = *(struct block_132 *)DAT_0055d530;
    }
    else {
        DAT_0056c6c8 = 0;
        DAT_0056c6cc = 0;
    }
    memset((int)DAT_0054e9a0, 0, 0x10);
    for (_f.local_8 = _f.local_14; _f.local_4 >= _f.local_8; _f.local_8++) {
        if (((&network_player)[0] + 0) == _f.local_8) {
            if (param_3 != 0xfe) {
                FUN_00509b10("Self-Process msg:");
                FUN_005072d0((int)&_f.local_40, _f.local_18);
            }
        }
        else {
            *(struct block_18 *)DAT_0057b2a0 = *(struct block_18 *)&_f.local_40;
            DAT_0054e8c8 = _f.local_18;
            sprintf((int)DAT_0054e9b0, "chunk size=%d  type=%d", _f.local_3a, _f.local_3e);
            FUN_00509b10((int)DAT_0054e9b0);
            *(char *)DAT_0054e9b0 = 0;
            memcpy((int)(DAT_0054e9b0 + 1), (int)&_f.local_40, 0x12);
            memcpy((int)(DAT_0054e9b0 + 0x13), DAT_0054e8c8, _f.local_3a);
            if (_f.local_3e == 0x17) {
                FUN_00509b10("Send SM_MSG_LOAD_NET_FILE");
            }
            _f.local_58 = FUN_00538510(*(int *)(DAT_00589f1c + network_player * 0x22), *(int *)(DAT_00589f1c + _f.local_8 * 0x22), 1, (int)DAT_0054e9b0, _f.local_3a + 0x13);
            goto LAB_005071e3;
            _f.local_58 = FUN_00538510(*(int *)(DAT_00589f1c + network_player * 0x22), *(int *)(DAT_00589f1c + _f.local_8 * 0x22), 0, (int)DAT_0054e9b0, _f.local_3a + 0x13);
        LAB_005071e3:
            ;
            if (_f.local_58 >= 0) {
                *(struct block_18 *)&_f.local_6c = *(struct block_18 *)(DAT_0054e9b0 + 1);
                _f.local_5e = _f.local_6a;
                _f.local_6a = 0xc;
                _f.local_6c = 1;
                if (network_player == 0) {
                    _f.local_62 = 1;
                }
                else {
                    _f.local_62 = 0;
                }
                (*(int (*)())DAT_0057b2f6)((int)&_f.local_6c, 0);
            }
            else {
                FUN_00509b10("Failed to DPlaySend");
            }
        }
    }
    _f.local_4c = 0;
    DAT_0071b9e0 = 0;
    if ((param_4 & 8) != 0) {
        GlobalUnlock(*(int *)(DAT_0055d44c + _f.local_20 * 0x32));
    }
    if ((param_2 & 1) != 0) {
    }
    return _f.local_32;
}
