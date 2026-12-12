// MATCH: exact
// Oracle function at virtual address 0x0052a910. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;

int FUN_0052a910(int car)
{
    if (DAT_00638ba8[car * 0x606 + 0x5a1] > 0x6e) {
        return -2;
        goto end;
    }
    if (DAT_00638ba8[car * 0x606 + 0x5a1] < 0x5a) {
        return 2;
        goto end;
    }
    if (DAT_00638ba8[car * 0x606 + 0x5a1] > 0x66) {
        return -1;
        goto end;
    }
    if (DAT_00638ba8[car * 0x606 + 0x5a1] < 0x62) {
        return 1;
        goto end;
    }
    return 0;
end:
    ;
}
