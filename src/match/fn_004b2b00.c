// MATCH: exact
// Oracle function at virtual address 0x004b2b00.

extern int DAT_0061b268;
extern char file_input_buffer[];
extern char DAT_0061b341[];
extern char DAT_00629d9f[];
extern char file_output_buffer[];
extern char DAT_00629da1[];
extern char DAT_00629da2[];

int compress_block(void)
{
    int this_count;
    int count;
    int local_3;
    int local_1;
    int local_2;

    local_3 = 0;
    count = 0;
    this_count = 0;
    local_1 = 0;
    local_2 = 0;
    count = 0;
    this_count = 0;
    DAT_0061b268 = 0;
    while ((unsigned int)count < 0xc350) {
        switch (local_3) {
        case 0:
            if (*(unsigned char *)(DAT_0061b341 + count) == *(unsigned char *)(file_input_buffer + count)) {
                local_3 = 1;
                DAT_0061b268 = 2;
                local_1 = this_count;
                local_2 = *(unsigned char *)(file_input_buffer + count);
                *(char *)(file_output_buffer + local_1) = 2;
                *(char *)(DAT_00629da1 + local_1) = (char)local_2;
                this_count++;
                this_count++;
                count++;
                count++;
            }
            else {
                local_3 = 2;
                DAT_0061b268 = 3;
                local_1 = this_count;
                *(char *)(file_output_buffer + local_1) = 2;
                *(char *)(DAT_00629da1 + this_count) = *(char *)(file_input_buffer + count);
                *(char *)(DAT_00629da2 + this_count) = *(char *)(DAT_0061b341 + count);
                this_count += 3;
                count++;
                count++;
            }
            break;
        case 2:
            if (*(unsigned char *)(DAT_00629d9f + this_count) == *(unsigned char *)(file_input_buffer + count)) {
                (*(char *)(file_output_buffer + local_1))--;
                count--;
                this_count--;
                local_3 = 0;
            }
            else {
                *(char *)(file_output_buffer + this_count) = *(char *)(file_input_buffer + count);
                this_count++;
                count++;
                (*(char *)(file_output_buffer + local_1))++;
                DAT_0061b268++;
                if (DAT_0061b268 == 0x7f) {
                    local_3 = 0;
                }
            }
            break;
        case 1:
            if (*(unsigned char *)(file_input_buffer + count) == local_2) {
                (*(char *)(file_output_buffer + local_1))++;
                count++;
                DAT_0061b268++;
                if (DAT_0061b268 == 0x7f) {
                    *(char *)(file_output_buffer + local_1) = *(unsigned char *)(file_output_buffer + local_1) + 0x7f;
                    local_3 = 0;
                }
            }
            else {
                *(char *)(file_output_buffer + local_1) = *(unsigned char *)(file_output_buffer + local_1) + 0x7f;
                local_3 = 0;
            }
            break;
        }
    }
    if (local_3 == 1) {
        *(char *)(file_output_buffer + local_1) = *(unsigned char *)(file_output_buffer + local_1) + 0x7f;
    }
    this_count++;
    this_count++;
    return this_count;
}
