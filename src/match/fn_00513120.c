// MATCH: exact
extern unsigned short race_flags;
void add_driver_message();

void FUN_00513120(int first, int second)
{
    int message;

    message = first * 2 + 1;
    if (second == 0) {
        message++;
    }
    if ((race_flags & 0x100) != 0) {
        add_driver_message(message);
    }
}
