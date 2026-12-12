// MATCH: exact
// Oracle function at virtual address 0x0050a9b0. Workflow: docs/MATCHING.md

extern int DAT_0054e6b8;
extern int DAT_0054e140[];
extern int DAT_0057b2ea[];
void FUN_0050aac0();

int FUN_0050a9b0(int param_1)
{
    struct {
        int unused;
        int result;
        int ii;
        int *queue;
    } f;

    f.result = 0;
    return 1;
    if (DAT_0054e6b8 != 0) {
        f.queue = &DAT_0054e140[(DAT_0054e6b8 - 1) * 7];
        if (param_1 >= 0 && param_1 <= 3) {
            if (f.queue[param_1 + 3] >= 1) {
                f.queue[param_1 + 3]++;
            }
            if (f.queue[param_1 + 3] >= 0xa) {
                FUN_0050aac0();
                return 1;
            }
        }
        f.unused = 0;
        for (f.ii = 0; f.ii < (DAT_0057b2ea[0] + 0); f.ii++) {
            if (f.queue[f.ii + 3] == 1) {
                return 0;
            }
        }
        FUN_0050aac0();
        f.result = 1;
        goto join;
        FUN_0050aac0();
        f.result = 1;
join:
        goto done;
    }
    f.result = 1;
done:
    return f.result;
}
