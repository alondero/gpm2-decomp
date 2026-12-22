// MATCH: exact
// Oracle function at virtual address 0x004f9bd0.

extern char debug_kind_names[];

int debug_kind_name(int kind)
{
    switch (kind) {
    case 1:
        return "String ";
    case 2:
        return (int)(debug_kind_names + 1 * 20 + 4);
    case 4:
        return (int)(debug_kind_names + 2 * 20 + 4);
    case 8:
        return (int)(debug_kind_names + 3 * 20 + 4);
    case 0x10:
        return (int)(debug_kind_names + 4 * 20 + 4);
    case 0x20:
        return (int)(debug_kind_names + 5 * 20 + 4);
    case 0x40:
        return (int)(debug_kind_names + 6 * 20 + 4);
    case 0x80:
        return (int)(debug_kind_names + 7 * 20 + 4);
    case 0x100:
        return (int)(debug_kind_names + 8 * 20 + 4);
    case 0x200:
        return (int)(debug_kind_names + 9 * 20 + 4);
    default:
        if ((kind & 0x1c) != 0) {
            return (int)(debug_kind_names + 10 * 20 + 4);
        }
    }
}
