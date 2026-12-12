// MATCH: exact
// Oracle function at virtual address 0x0050c940. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern short DAT_0066d3b4;
extern short DAT_006811a2[];
extern short DAT_006811a4[];
void FUN_0049d630();

void FUN_0050c940(int param_1,int param_2)
{
    *(short *)((DAT_00638ba8 + param_1 * 0x606) + 4) = DAT_0066d3b4 - param_2;
    *(short *)((DAT_00638ba8 + param_1 * 0x606) + 0x28) = 0;
    *(short *)((DAT_00638ba8 + param_1 * 0x606) + 0x7a) = 0;
    *(short *)((DAT_00638ba8 + param_1 * 0x606) + 6) = 8;
    *(short *)((DAT_00638ba8 + param_1 * 0x606) + 0x1a) = -1;
    *(short *)(DAT_00638ba8 + param_1 * 0x606) = DAT_006811a2[(*(short *)((DAT_00638ba8 + param_1 * 0x606) + 4) >> 1) * 7] - 4;
    *(short *)((DAT_00638ba8 + param_1 * 0x606) + 2) = DAT_006811a4[(*(short *)((DAT_00638ba8 + param_1 * 0x606) + 4) >> 1) * 7] - 4;
    FUN_0049d630(param_1);
}
