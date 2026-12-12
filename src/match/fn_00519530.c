// MATCH: exact
// Oracle function at virtual address 0x00519530. Workflow: docs/MATCHING.md

extern int DAT_0069c994;
void FUN_00411d80();
void FUN_0040bd30();
void FUN_00519640();
void FUN_005197b0();
void FUN_0051a3e0();
void FUN_0051ae30();
void FUN_0051b890();
void FUN_00528d40();
void FUN_005300e0();

void FUN_00519530(void)
{
    switch (DAT_0069c994) {
    case 0:
        FUN_00411d80("lastpos.pcx", 4);
        FUN_00519640();
        FUN_005197b0();
        break;
    case 1:
        FUN_00411d80("lastrace.pcx", 4);
        FUN_00519640();
        FUN_0051a3e0();
        break;
    case 3:
        FUN_00411d80("lastlap.pcx", 4);
        FUN_00519640();
        FUN_0051ae30();
        break;
    case 5:
        FUN_00411d80("im0012_2.pcx", 4);
        FUN_0051b890();
        break;
    case 6:
        FUN_00528d40();
        break;
    case 9:
        FUN_005300e0();
        break;
    default:
        FUN_00411d80("lastrace.pcx", 4);
        FUN_0040bd30(0x22);
        FUN_00519640();
        break;
    }
}
