// MATCH: exact
// Oracle function at virtual address 0x00403950. Workflow: docs/MATCHING.md

int FUN_004039a0();

void FUN_00403950(char *param_1, int param_2, int param_3, int param_4)
{
    char buf[2];

    buf[0] = 0;
    buf[1] = 0;
    while (buf[0] = *param_1++) {
        FUN_004039a0(buf, param_2, param_3, param_4);
        param_3 += 0xa;
    }
}
