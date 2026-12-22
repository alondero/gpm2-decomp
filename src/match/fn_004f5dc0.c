// MATCH: exact
// Oracle function at virtual address 0x004f5dc0.

int FUN_004f5e30(int handle);
int FUN_004f5ec0(void);
int push_window(int window);
int pop_window(void);

void FUN_004f5dc0(unsigned int handle)
{
    int this_object;
    int this_refresh;

    this_object = FUN_004f5e30(handle);
    this_refresh = 1;
    if (this_object != -1) {
        if (push_window(this_object) == -1) {
            this_refresh = 0;
        }
        FUN_004f5ec0();
        if (this_refresh != 0) {
            pop_window();
        }
        return;
    }
}
