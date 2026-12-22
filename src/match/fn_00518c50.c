// MATCH: exact
extern char *scratch_buffer;
int load_file();

void FUN_00518c50()
{
    load_file("lrgslide.edy", scratch_buffer + 0x61a8, 0xae);
}
