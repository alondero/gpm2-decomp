// MATCH: exact
// Oracle function at virtual address 0x00538260.

struct Fun00538260Vtbl {
    int unused[22];
    int (__stdcall *read)(void *, int, int *);
};

struct Fun00538260Object {
    struct Fun00538260Vtbl *vtbl;
};

extern int DAT_005487d8;
extern struct Fun00538260Object *network_game;
int free();
int malloc();

int FUN_00538260()
{
    int the_size;
    int the_result;

    the_result = 0x80004005;
    if (DAT_005487d8 != 0) {
        free(DAT_005487d8);
        DAT_005487d8 = 0;
    }
    if (network_game != 0) {
        the_result = network_game->vtbl->read(network_game, 0, &the_size);
        if (the_result == 0x8877001e) {
            DAT_005487d8 = malloc(the_size);
            if (DAT_005487d8 != 0) {
                the_result = network_game->vtbl->read(network_game, DAT_005487d8, &the_size);
            } else {
                the_result = 0x8007000e;
            }
        }
    }
    return the_result;
}
