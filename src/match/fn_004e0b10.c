// MATCH: exact
// Oracle function at virtual address 0x004e0b10.

extern unsigned char DAT_005c80fa;
extern char DAT_0071a97c[];
extern int FUN_004e0fa0();
extern int strcpy();

void draw_advice_panel(void)
{
    char this_text[24];
    int x;
    int y;

    switch (DAT_005c80fa) {
    case 0x24:
        strcpy((int)this_text, "helpins.pcx");
        break;
    case 0x1b:
        strcpy((int)this_text, "helpsec.pcx");
        break;
    case 0x15:
    case 0x1c:
    case 0x20:
    case 0x22:
    case 0x25:
        strcpy((int)this_text, "helpcomm.pcx");
        break;
    case 0x17:
    case 0x1d:
    case 0x21:
    case 0x27:
    case 0x28:
    case 0x29:
        strcpy((int)this_text, "helpdesi.pcx");
        break;
    case 0x14:
        strcpy((int)this_text, "helpdriv.pcx");
        break;
    default:
        strcpy((int)this_text, "helpengi.pcx");
        break;
    }
    x = 0xa1;
    y = 0x24;
    x = 0xf;
    switch (DAT_005c80fa) {
    case 0x28:
        FUN_004e0fa0("NEWCAR.TXT", x, y, 0, 0xdc);
        return;
    case 0x26:
    case 0x27:
        FUN_004e0fa0((int)DAT_0071a97c, x, y, 0, 0xdc);
        return;
    case 0x15:
        FUN_004e0fa0("BANK.TXT", x, y, 0, 0xdc);
        return;
    case 0x24:
        FUN_004e0fa0("INSURANC.TXT", x, y, 0, 0xdc);
        return;
    case 0x23:
        FUN_004e0fa0("ACQUIRE.TXT", x, y, 0, 0xdc);
        return;
    case 0x22:
        FUN_004e0fa0("OFERDEAL.TXT", x, y, 0, 0xdc);
        return;
    case 0x21:
        FUN_004e0fa0("RANDD.TXT", x, y, 0, 0xdc);
        return;
    case 0x25:
        FUN_004e0fa0("SPONSORS.TXT", x, y, 0, 0xdc);
        return;
    case 0x1f:
        FUN_004e0fa0("FUEL.TXT", x, y, 0, 0xdc);
        return;
    case 0x19:
        FUN_004e0fa0("TYRE.TXT", x, y, 0, 0xdc);
        return;
    case 0x1a:
        FUN_004e0fa0("SPARES.TXT", x, y, 0, 0xdc);
        return;
    case 0x1b:
        FUN_004e0fa0("SECURITY.TXT", x, y, 0, 0xdc);
        return;
    case 0x1c:
        FUN_004e0fa0("MERCHAN.TXT", x, y, 0, 0xdc);
        return;
    case 0x1d:
        FUN_004e0fa0("FACILITY.TXT", x, y, 0, 0xdc);
        return;
    case 0x1e:
        FUN_004e0fa0("ENGINE.TXT", x, y, 0, 0xdc);
        return;
    case 0x29:
        FUN_004e0fa0("MANUFACT.TXT", x, y, 0, 0xdc);
        return;
    case 0x16:
        FUN_004e0fa0("CARINT.TXT", x, y, 0, 0xdc);
        return;
    case 0x20:
        FUN_004e0fa0("SPONS.TXT", x, y, 0, 0xdc);
        return;
    case 0x17:
        FUN_004e0fa0("CAREXT.TXT", x, y, 0, 0xdc);
        return;
    case 0x14:
        FUN_004e0fa0("TESTT.TXT", x, y, 0, 0xdc);
        return;
    default:
        FUN_004e0fa0("DRAID.TXT", x, y, 0, 0xdc);
        return;
    }
}
