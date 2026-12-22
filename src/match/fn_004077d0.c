// MATCH: exact
// Oracle function at virtual address 0x004077d0.

extern unsigned int DAT_00713d38;
extern unsigned int DAT_00715068;
int FUN_00407840(int param_1);

void FUN_004077d0(unsigned int param_1, int param_2, int param_3)
{
    (&DAT_00713d38)[param_3] = param_1;
    (&DAT_00715068)[param_3] = 1000 / param_2;
    FUN_00407840(param_3);
}
