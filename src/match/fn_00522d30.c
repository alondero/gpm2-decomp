// MATCH: exact
// Oracle function at virtual address 0x00522d30. Workflow: docs/MATCHING.md

int memcpy();

int FUN_00522d30(int param_1,int param_2)
{
    if (*(short *)(param_1 + 0x30c) < 0x1e) {
        memcpy((char *)param_1 + *(short *)(param_1 + 0x30c) * 0x1a,param_2,0x1a);
        ++*(short *)(param_1 + 0x30c);
        return 1;
    } else {
        return 0;
    }
}
