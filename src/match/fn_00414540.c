// MATCH: exact
// Oracle function at virtual address 0x00414540.

extern int scratch_buffer;
int helmet_number();
int load_file_block();

void load_helmet(int param_1)
{
    int aa;

    aa = helmet_number(param_1);
    load_file_block("helm1.edy", scratch_buffer, 0x1000, aa);
}
