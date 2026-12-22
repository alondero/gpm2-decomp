// MATCH: exact
// Oracle function at virtual address 0x004f5dc0.

int FUN_004f5e30(int param_1);
int FUN_004f5ec0(void);
int push_window(int param_1);
int pop_window(void);

void FUN_004f5dc0(unsigned int param_1)
{
    struct {
        int refresh;
        int object;
    } local;

    local.object = FUN_004f5e30(param_1);
    local.refresh = 1;
    if (local.object != -1) {
        if (push_window(local.object) == -1) {
            local.refresh = 0;
        }
        FUN_004f5ec0();
        if (local.refresh != 0) {
            pop_window();
        }
        return;
    }
}
