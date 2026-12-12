// MATCH: exact
// Oracle function at virtual address 0x005315d0. Workflow: docs/MATCHING.md

int memcpy();

unsigned char *FUN_005315d0(unsigned char *param_1,unsigned char *param_2)
{
    param_1[0x5e] = *param_2; param_2++;
    param_1[0x5f] = *param_2; param_2++;
    param_1[0x60] = *param_2; param_2++;
    param_1[0x61] = *param_2; param_2++;
    param_1[0x511] = *param_2; param_2++;
    param_1[0x510] = *param_2; param_2++;
    param_1[0x16] = *param_2; param_2++;
    *(short *)(param_1 + 0x6e) = *(signed char *)param_2; param_2++;
    *(short *)(param_1 + 0x70) = *(signed char *)param_2; param_2++;
    *(short *)(param_1 + 0x72) = *(signed char *)param_2; param_2++;
    *(short *)(param_1 + 0x64) = *param_2; param_2++;
    *(short *)(param_1 + 0x64) = (*param_2 << 8) + *(short *)(param_1 + 0x64); param_2++;
    param_1[0x7e] = *param_2; param_2++;
    *(short *)(param_1 + 0x1e) = *param_2; param_2++;
    param_1[0x514] = *param_2; param_2++;
    param_1[0x5a1] = *param_2; param_2++;
    memcpy(param_1 + 0x517,param_2,0x18);
    param_2 += 0x18;
    return param_2;
}
