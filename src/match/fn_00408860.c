// MATCH: exact
// Oracle function at virtual address 0x00408860.

extern char driver_names[];
extern char invented_names[];

int driver_name_from_byte(char param_1)
{
    char local_4;

    local_4 = param_1;
    if (local_4 < 0) {
        local_4 = -local_4;
        local_4--;
        return (int)(invented_names + local_4 * 0x14);
    }
    else {
        if (local_4 > 0x4e) {
            local_4 = 0xff - local_4;
            return (int)(invented_names + local_4 * 0x14);
        }
        else {
            return (int)(driver_names + local_4 * 0x15);
        }
    }
}
