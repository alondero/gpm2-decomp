// MATCH: exact
// Oracle function at virtual address 0x00424860. Written by tools/match_auto.py.

extern int DAT_00705cf0;
extern int DAT_00715eec;
int FUN_00403340();
int FUN_00407550();
int FUN_004248d0();
int FUN_00424d10();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();

void FUN_00424860()
{
    FUN_00403340("handfont.edy", &DAT_00705cf0, 0xe000);
    FUN_0044e0e0(FUN_004248d0, FUN_00424d10, FUN_00407550);
    FUN_0044e240(0, &DAT_00715eec, 0x23a, 0x199, 2, 0x400d, 0, 5, 0);
    FUN_0044ead0(0);
}
