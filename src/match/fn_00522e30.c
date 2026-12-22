// MATCH: exact
// Oracle function at virtual address 0x00522e30.

extern char fastest_pit_times[];
extern char DAT_006b1ca0[];
extern int FUN_004c33b0();
extern int FUN_00522d30();
extern int memcpy();

int FUN_00522e30(int param_1, int buffer)
{
    int local_1;
    int j;
    int k;
    int local_c;

    k = 0;
    local_1 = 0;
    if (*(short *)(param_1 + 0x30c) == 0) {
        FUN_00522d30(param_1, buffer);
    }
    else {
        *(short *)(*(short *)(param_1 + 0x30c) * 0x1a + param_1 + 0xe) = *(short *)(buffer + 0xe);
        *(short *)(*(short *)(param_1 + 0x30c) * 0x1a + param_1 + 6) = 0x270f;
        for (; *(short *)(param_1 + 0x30c) >= k; k++) {
            if ((*(short *)(k * 0x1a + param_1 + 0xe) == *(short *)(buffer + 0xe) && FUN_004c33b0(buffer, k * 0x1a + param_1) != 0) || *(short *)(k * 0x1a + param_1 + 0xe) < *(short *)(buffer + 0xe)) {
                local_c = 1;
            }
            else {
                local_c = 0;
            }
            if (param_1 == (int)fastest_pit_times) {
                local_c = FUN_004c33b0(buffer, k * 0x1a + param_1);
            }
            if (local_c != 0) {
                for (j = *(short *)(param_1 + 0x30c); j >= k; j--) {
                    memcpy((j + 1) * 0x1a + param_1, j * 0x1a + param_1, 0x1a);
                }
                memcpy(k * 0x1a + param_1, buffer, 0x1a);
                if (param_1 == (int)DAT_006b1ca0) {
                    *(short *)(k * 0x1a + param_1 + 0x10) = 1;
                }
                (*(short *)(param_1 + 0x30c))++;
                break;
            }
            else {
                if (*(short *)(k * 0x1a + param_1 + 2) == *(short *)(buffer + 2)) {
                    return 0;
                }
            }
        }
    }
    for (k = 0; *(short *)(param_1 + 0x30c) > k; k++) {
        if (*(short *)(k * 0x1a + param_1 + 2) == *(short *)(buffer + 2)) {
            if (local_1 == 0) {
                local_1 = 1;
            }
            else {
                for (j = k; *(short *)(param_1 + 0x30c) > j; j++) {
                    memcpy(j * 0x1a + param_1, (j + 1) * 0x1a + param_1, 0x1a);
                }
                (*(short *)(param_1 + 0x30c))--;
                break;
            }
        }
    }
    return 1;
}
