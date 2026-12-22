// MATCH: exact
// Oracle function at virtual address 0x00401350.

extern int command_line_save;
extern int save_to_load;
int save_or_load();

int load_command_line_save()
{
    int result;

    if (save_to_load != 0) {
        save_to_load = 0;
        result = save_or_load(8, (char *)&command_line_save + 8);
        return result == 0;
    } else {
        return 0;
    }
}
