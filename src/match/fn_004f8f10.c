// MATCH: exact
// Oracle function at virtual address 0x004f8f10.

extern unsigned char debug_line_places;

void clear_debug_lines(void)
{
    int i;

    for (i = 0; i < 1; i = i + 1) {
        *(unsigned int *)(&(&debug_line_places)[4] + i * 4) = 0;
        *(unsigned int *)(&debug_line_places + i * 4) = *(unsigned int *)(&(&debug_line_places)[4] + i * 4);
    }
    *(unsigned int *)((char *)&debug_line_places + 0x24) = 0;
    *(unsigned int *)((char *)&debug_line_places + 0x28) = 0;
}
