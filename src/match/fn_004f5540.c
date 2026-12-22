// MATCH: exact
// Oracle function at virtual address 0x004f5540.

extern unsigned int main_window;
extern unsigned int window_handle;
extern unsigned int DAT_0071b324;
extern unsigned int current_window;
int FUN_004f56e0(int param_1);
int store_window(int param_1, unsigned int param_2);

void FUN_004f5540(void)
{
    int local_8;

    for (local_8 = 1, DAT_0071b324 = current_window; local_8 < 7; local_8 = local_8 + 1) {
        FUN_004f56e0(local_8);
    }
    if (window_handle == main_window) {
        store_window(0, main_window);
    }
}
