// MATCH: exact
// Oracle function at virtual address 0x0051f7e0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00647460[];
extern short DAT_0066d3b4;
extern unsigned char DAT_0066dc37;
int rand();
void FUN_005126f0();

void FUN_0051f7e0(int car,int incident)
{
    if (DAT_0066dc37 == 4 || *(short *)(DAT_00638ba8 + car * 0x606 + 6) == 0x84) {
        return;
    }
    *(short *)(DAT_00638ba8 + car * 0x606 + 0x50e) =
        rand() * (DAT_0066d3b4 - 4) / 0x7fff + 2;
    DAT_00638ba8[car * 0x606 + 0x50d] = 0x64;
    DAT_00647460[car] = incident;
    FUN_005126f0(car,car,0x68,0);
}
