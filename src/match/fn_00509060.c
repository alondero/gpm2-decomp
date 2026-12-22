// MATCH: exact
// Oracle function at virtual address 0x00509060.

extern char DAT_00541ea8[];
extern char DAT_00541ea9;
extern char DAT_00541eaa;
extern int DAT_0054e8c8;
extern char DAT_0054e9b0[];
extern int DAT_0055d410;
extern int DAT_0055dba8;
extern char DAT_0055dc20[];
extern char DAT_0057b2a0[];
extern int DAT_0057b2a6;
extern int link_app;
extern int network_mode;
extern char DAT_0057b2fe;
extern char DAT_0057b4a0[];
extern int DAT_0071b984;
extern char DAT_0071b990;
extern char DAT_0071bce8[];
extern int FUN_005092d0(char);
extern int FUN_00509370(char);
extern int FUN_005093a0();
extern int log_network_text();
extern int FUN_00509ed0();
extern int __fastcall FUN_0053a1d0(int, int, int);
extern int memcpy();

void FUN_00509060(char param_1, int param_2)
{
    unsigned char local_1;
    int local_2;
    unsigned int local_c;

    local_2 = *(int *)(link_app + 0x866);
    if (!(network_mode == 0x63 || network_mode == 1 ? 1 : 0) || local_2 == 0) {
    }
    else {
        DAT_0057b2fe = 0;
        DAT_0055dba8 = (int)DAT_00541ea8;
        switch (param_1) {
        case 1:
        case 7:
        case 0xa:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            local_1 = 5;
            DAT_0055d410 = DAT_0071b984;
            break;
        case 4:
            log_network_text((int)DAT_0071bce8);
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            local_1 = 0x20;
            DAT_0055d410 = (int)DAT_0055dc20;
            DAT_0071b990 = 1;
            FUN_00509ed0();
            break;
        case 2:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            memcpy((int)DAT_0057b4a0, (int)DAT_0057b2a0, 0x12);
            memcpy((int)(DAT_0057b4a0 + 0x12), DAT_0054e8c8, DAT_0057b2a6);
            local_1 = DAT_0057b2a6 + 0x12;
            DAT_0055d410 = (int)DAT_0057b4a0;
            break;
        case 3:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            if (param_2 == 0x63) {
                local_1 = 1;
                DAT_0055d410 = (int)&local_1;
            }
            else {
                local_1 = 0x78;
                DAT_0055d410 = (int)(DAT_0054e9b0 + param_2 * 0x78);
            }
            break;
        case 5:
        case 6:
            (*(int (__fastcall *)(int))*(int *)(local_2 + 0x54))(local_2);
            local_1 = (char)param_2;
            DAT_0055d410 = (int)DAT_0057b4a0;
            break;
        default:
            local_1 = 1;
            DAT_0055d410 = (int)&local_1;
            break;
        }
        FUN_00509370(0);
        FUN_00509370(0);
        FUN_00509370(0);
        FUN_00509370(param_2);
        FUN_00509370(param_1);
        FUN_005093a0(local_1, DAT_0055d410);
        *(char *)DAT_00541ea8 = DAT_0057b2fe;
        local_c = FUN_0053a1d0((unsigned char)DAT_0057b2fe, 0, (int)DAT_00541ea8) & 0xffff;
        DAT_00541eaa = (char)local_c;
        *(unsigned int *)&local_c >>= 8;
        DAT_00541ea9 = (char)local_c;
        FUN_005092d0(param_1);
    }
}
