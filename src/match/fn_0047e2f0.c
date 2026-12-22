// MATCH: exact
// Oracle function at virtual address 0x0047e2f0.

extern int scratch_buffer;
int load_file();
int FUN_00539b88();
int FUN_00539c5a();

void load_april_fool_picture(void)
{
    int t;
    int *tm;

    FUN_00539b88(&t);
    tm = (int *)FUN_00539c5a(&t);
    if ((tm[4] == 3) && (tm[3] == 1)) {
        load_file("jackbox2.edy", scratch_buffer, 0x6900);
    }
}
