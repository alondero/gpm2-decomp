// MATCH: exact
// Oracle function at virtual address 0x0043dc10.

int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void FUN_0043dc10(int param_1, int param_2, int param_3, int param_4, unsigned int colour)
{
    param_3 = param_3 - 1;
    param_4 = param_4 - 1;
    draw_line(param_1, param_2, param_3 + param_1, param_2, colour);
    draw_line(param_1, param_2, param_1, param_4 * 1 + param_2, colour);
    draw_line(param_3 + param_1, param_4 * 1 + param_2, param_1, param_4 * 1 + param_2, colour);
    draw_line(param_3 + param_1, param_4 * 1 + param_2, param_3 + param_1, param_2, colour);
}
