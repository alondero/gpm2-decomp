// MATCH: exact
// Oracle function at virtual address 0x004b2a00.

extern char file_input_buffer[];
extern char packed_block[];
extern char file_output_buffer[];

int expand_block(void)
{
    int this_count;
    int count;
    int i;
    int run;

    i = 0;
    this_count = 0;
    run = 0;
    count = 0;
    while ((unsigned int)count < 0xc350) {
        if (*(unsigned char *)(file_input_buffer + this_count) > 0x7e) {
            for (i = 0; (unsigned int)(*(unsigned char *)(file_input_buffer + this_count) - 0x7f & 0xffff) > i; i++) {
                *(char *)(file_output_buffer + count) = *(char *)(packed_block + this_count);
                count++;
            }
            this_count++;
            this_count++;
        }
        else {
            run = *(unsigned char *)(file_input_buffer + this_count);
            this_count++;
            for (i = 0; (unsigned int)run > i; i++) {
                *(char *)(file_output_buffer + count) = *(char *)(file_input_buffer + this_count);
                this_count++;
                count++;
            }
        }
    }
    return count;
}
