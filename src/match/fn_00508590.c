// MATCH: exact
// Oracle function at virtual address 0x00508590.

extern char DAT_00541ea8[];
extern unsigned char DAT_00541eac;
extern unsigned char DAT_00541eaf;
extern char DAT_00542310[];
extern unsigned char DAT_00542311;
extern int DAT_0057b2ca;
extern int network_player;
extern int DAT_0057b2f6;
extern unsigned char DAT_0057b2fe;
extern int DAT_0071b974;
extern unsigned char DAT_0071b9e4;
struct block_18 { char bytes[18]; };
extern int FUN_00507c30();
extern int FUN_00507f90();
extern int FUN_005088d0();
extern int FUN_005094f0();
extern int FUN_00509a90();
extern int FUN_00509b20();
extern int __fastcall FUN_0053a060(int, int, int, int);

char FUN_00508590(char param_1)
{
#pragma pack(push, 1)
    struct {
        char local_24;
        char pad_1[1];
        int local_22;
        char pad_2[4];
        int local_1a;
        int local_16;
        char pad_3[2];
        int local_10;
        int local_c;
        unsigned char local_8;
        char pad_4[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = *(int *)(DAT_0057b2ca + 0x866);
    _f.local_10 = 0;
    if (DAT_0071b9e4 != 0) {
        return 0;
    }
    _f.local_4 = (int)(DAT_00541ea8 + 0x17);
    if (DAT_00541eac == 2 && DAT_00541eaf == 3 && FUN_00507c30() == 0 && *(int *)(_f.local_4 + 0x10) == 0x75) {
        return 1;
    }
    DAT_0071b9e4 = 1;
LAB_00508617:
    ;
    _f.local_8 = 0xab;
    (*(int (__fastcall *)(int, int))*(int *)(_f.local_c + 0x24))(_f.local_c, _f.local_8);
    FUN_0053a060(_f.local_c, (int)DAT_00542310, 1, 0xc8);
    if ((unsigned int)*(int *)(_f.local_c + 0x18) > 0) {
        *(char *)(DAT_00542310 + *(int *)(_f.local_c + 0x18)) = 0;
    }
    if (*(unsigned char *)DAT_00542310 != 0x83) {
        if (*(unsigned char *)DAT_00542310 == 0xab) {
            FUN_00509a90("Receipt says hello!");
        }
        _f.local_10++;
        if (_f.local_10 > 3) {
            FUN_00509a90(" Link Not Responding.");
            if (FUN_005088d0() != 0) {
                DAT_0071b9e4 = 0;
                return 0;
            }
            FUN_005094f0();
            DAT_0071b9e4 = 0;
            return 0;
        }
        else {
            FUN_00509a90("Retry no ED_LISTEN.");
            goto LAB_00508617;
        }
    }
    (*(int (__fastcall *)(int, int, int))*(int *)(_f.local_c + 0x58))(_f.local_c, (int)DAT_00541ea8, DAT_0057b2fe);
    FUN_0053a060(_f.local_c, (int)DAT_00542310, 2, 0xc8);
    if ((unsigned int)*(int *)(_f.local_c + 0x18) > 0) {
        *(char *)(DAT_00542310 + *(int *)(_f.local_c + 0x18)) = 0;
    }
    if (*(unsigned char *)DAT_00542310 != 0x97) {
    LAB_0050873d:
        ;
        _f.local_10++;
        if (_f.local_10 > 3) {
            FUN_00509a90(" Link Not ReplyingXXX.");
            if (FUN_005088d0() != 0) {
                DAT_0071b9e4 = 0;
                return 0;
            }
            FUN_005094f0();
            DAT_0071b9e4 = 0;
            return 0;
        }
        FUN_00509a90("Retry no ED_OK.");
        goto LAB_00508617;
    }
    if (DAT_00542311 != param_1) {
        FUN_00509a90("Retry incorrect message reply value.");
        goto LAB_0050873d;
    }
    DAT_0071b9e4 = 0;
    switch (DAT_00541eac) {
    case 1:
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        if (DAT_00541eac == 4) {
            FUN_00507f90(0x7d0);
            DAT_0071b974 = 1;
            FUN_00509b20();
        }
        if (DAT_0057b2f6 != 0) {
            *(struct block_18 *)&_f.local_24 = *(struct block_18 *)(DAT_00541ea8 + 5);
            _f.local_16 = _f.local_22;
            _f.local_22 = 0xc;
            _f.local_24 = 1;
            if (network_player == 0) {
                _f.local_1a = 1;
            }
            else {
                _f.local_1a = 0;
            }
            (*(int (*)())DAT_0057b2f6)((int)&_f.local_24, (int)(DAT_00541ea8 + 5));
        }
        break;
    }
    return 1;
}
