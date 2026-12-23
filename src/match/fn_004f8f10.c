// MATCH: exact
// Oracle function at virtual address 0x004f8f10.

extern unsigned int debug_line_places[];

void clear_debug_lines(void)
{
    int i;

    for (i = 0; i < 1; i = i + 1) {
        debug_line_places[i + 1] = 0;
        debug_line_places[i] = debug_line_places[i + 1];
    }
    debug_line_places[9] = 0;
    debug_line_places[10] = 0;
}
