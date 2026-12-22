// MATCH: exact
// Oracle function at virtual address 0x00523440.

extern unsigned char session_type;
extern short DAT_0061b262;
void stop_race_clock();
void FUN_004114f0();
void FUN_00411600();
void FUN_00411700();
void FUN_00411a40();
void FUN_0040e1c0();
void FUN_0040dad0();
void FUN_0040dea0();
void FUN_0040a750();
void FUN_0040e580();
void FUN_00410ea0();
void FUN_0040a770();

int FUN_00523440(unsigned int param_1)
{
    if (session_type > 0 && param_1 < 0xa23f && DAT_0061b262 == 2) {
        stop_race_clock();
    }
    switch (param_1) {
    case 0x9c57:
        FUN_004114f0(0);
        break;
    case 0x9c58:
        FUN_00411600(4);
        break;
    case 0x9c59:
        FUN_00411600(0x80);
        break;
    case 0x9c54:
        FUN_00411700();
        break;
    case 0x9c55:
        FUN_00411a40();
        break;
    case 0x9c4b:
        FUN_0040e1c0(1);
        break;
    case 0x9c4c:
        FUN_0040dad0();
        break;
    case 0x9c4d:
        FUN_0040dea0();
        break;
    case 0x9c5e:
        FUN_0040a750();
        break;
    case 0x9c4f:
        FUN_0040e580();
        break;
    case 0x9c5f:
        FUN_00410ea0();
        break;
    case 0x9c5d:
        FUN_0040a770();
        break;
    default:
        return 0;
    }
    return 1;
}
