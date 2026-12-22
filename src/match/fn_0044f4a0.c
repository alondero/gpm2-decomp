// MATCH: exact
// Oracle function at virtual address 0x0044f4a0.

extern char page_text[];
int strcpy();
void draw_control();

void FUN_0044f4a0(int param_1, int param_2)
{
    strcpy(&page_text[param_1 * 50], param_2);
    draw_control(param_1, 0);
}
