// MATCH: exact
// Oracle function at virtual address 0x00407da0.

int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);

void FUN_00407da0(unsigned int param_1, int param_2, unsigned int param_3, int param_4, unsigned int param_5)
{
    for (; param_2 <= (param_4 + 0); param_2 = param_2 + 1) {
        draw_line(param_1, param_2, param_3, param_2, param_5);
    }
}
