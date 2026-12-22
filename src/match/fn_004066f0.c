// MATCH: exact
// Oracle function at virtual address 0x004066f0.

extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned int DAT_006e572c;
extern unsigned char DAT_006e5730;
extern unsigned int DAT_00715088;
extern unsigned char DAT_007152d0;
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);

void FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5)
{
    FUN_00405f00(param_1, &DAT_007152d0, param_2, param_3, 0, 0, 0, 0, 4);
    (&DAT_006e5724)[(DAT_00715088 - 1) * 0x10] = param_2;
    (&DAT_006e5728)[(DAT_00715088 - 1) * 0x10] = param_3;
    (&DAT_006e572c)[(DAT_00715088 - 1) * 0x10] = param_4;
    *(unsigned int *)(&DAT_006e5730 + (DAT_00715088 - 1) * 0x40) = param_5;
}
