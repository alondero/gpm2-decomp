// MATCH: exact
// Oracle function at virtual address 0x00538390. Workflow: docs/MATCHING.md

struct Fun00538390Guid {
    int a;
    int b;
    int c;
    int d;
};

struct Fun00538390Query {
    int size;
    int unused;
    struct Fun00538390Guid first;
    struct Fun00538390Guid second;
    int rest[10];
};

struct Fun00538390Vtbl {
    int unused[24];
    int (__stdcall *method)(void *,struct Fun00538390Query *,int);
};

struct Fun00538390Object {
    struct Fun00538390Vtbl *vtbl;
};

extern struct Fun00538390Guid *DAT_00548778;
extern struct Fun00538390Object *DAT_0071eaa4;
int memset();

int FUN_00538390(struct Fun00538390Guid *first)
{
    struct {
        struct Fun00538390Query query;
        int result;
    } s;

    s.result = 0x80004005;
    memset(&s.query,0,0x50);
    s.query.size = 0x50;
    if (first != 0) {
        s.query.first = *first;
    }
    if (DAT_00548778 != 0) {
        s.query.second = *DAT_00548778;
    }
    if (DAT_0071eaa4 != 0) {
        s.result = DAT_0071eaa4->vtbl->method(DAT_0071eaa4,&s.query,1);
    }
    return s.result;
}
