// MATCH: exact
// Oracle function at virtual address 0x004e0b10.

extern unsigned char DAT_005c80fa;
extern char DAT_0071a97c[];
extern int FUN_004e0fa0();
extern int strcpy();

void draw_advice_panel(void)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        int local_1c;
        char local_18[24];
    } _f;
#pragma pack(pop)

    switch (DAT_005c80fa) {
    case 0x24:
        strcpy((int)_f.local_18, "helpins.pcx");
        break;
    case 0x1b:
        strcpy((int)_f.local_18, "helpsec.pcx");
        break;
    case 0x15:
    case 0x1c:
    case 0x20:
    case 0x22:
    case 0x25:
        strcpy((int)_f.local_18, "helpcomm.pcx");
        break;
    case 0x17:
    case 0x1d:
    case 0x21:
    case 0x27:
    case 0x28:
    case 0x29:
        strcpy((int)_f.local_18, "helpdesi.pcx");
        break;
    case 0x14:
        strcpy((int)_f.local_18, "helpdriv.pcx");
        break;
    default:
        strcpy((int)_f.local_18, "helpengi.pcx");
        break;
    }
    _f.local_1c = 0xa1;
    _f.local_20 = 0x24;
    _f.local_1c = 0xf;
    switch (DAT_005c80fa) {
    case 0x28:
        FUN_004e0fa0("NEWCAR.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x26:
    case 0x27:
        FUN_004e0fa0((int)DAT_0071a97c, _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x15:
        FUN_004e0fa0("BANK.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x24:
        FUN_004e0fa0("INSURANC.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x23:
        FUN_004e0fa0("ACQUIRE.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x22:
        FUN_004e0fa0("OFERDEAL.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x21:
        FUN_004e0fa0("RANDD.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x25:
        FUN_004e0fa0("SPONSORS.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x1f:
        FUN_004e0fa0("FUEL.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x19:
        FUN_004e0fa0("TYRE.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x1a:
        FUN_004e0fa0("SPARES.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x1b:
        FUN_004e0fa0("SECURITY.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x1c:
        FUN_004e0fa0("MERCHAN.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x1d:
        FUN_004e0fa0("FACILITY.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x1e:
        FUN_004e0fa0("ENGINE.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x29:
        FUN_004e0fa0("MANUFACT.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x16:
        FUN_004e0fa0("CARINT.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x20:
        FUN_004e0fa0("SPONS.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x17:
        FUN_004e0fa0("CAREXT.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    case 0x14:
        FUN_004e0fa0("TESTT.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    default:
        FUN_004e0fa0("DRAID.TXT", _f.local_1c, _f.local_20, 0, 0xdc);
        return;
    }
}
