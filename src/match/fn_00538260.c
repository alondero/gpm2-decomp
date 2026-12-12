// MATCH: exact
// Oracle function at virtual address 0x00538260. Workflow: docs/MATCHING.md

struct Fun00538260Vtbl {
    int unused[22];
    int (__stdcall *read)(void *,int,int *);
};

struct Fun00538260Object {
    struct Fun00538260Vtbl *vtbl;
};

extern int DAT_005487d8;
extern struct Fun00538260Object *DAT_0071eaa4;
int free();
int malloc();

int FUN_00538260()
{
    struct {
        int result;
        int size;
    } s;

    s.result = 0x80004005;
    if (DAT_005487d8 != 0) {
        free(DAT_005487d8);
        DAT_005487d8 = 0;
    }
    if (DAT_0071eaa4 != 0) {
        s.result = DAT_0071eaa4->vtbl->read(DAT_0071eaa4,0,&s.size);
        if (s.result == 0x8877001e) {
            DAT_005487d8 = malloc(s.size);
            if (DAT_005487d8 != 0) {
                s.result = DAT_0071eaa4->vtbl->read(DAT_0071eaa4,DAT_005487d8,&s.size);
            } else {
                s.result = 0x8007000e;
            }
        }
    }
    return s.result;
}
