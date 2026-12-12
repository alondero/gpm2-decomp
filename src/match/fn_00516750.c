// MATCH: exact
// Oracle function at virtual address 0x00516750. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
int FUN_004a1f20(int,int);
int FUN_00511610(unsigned int *,unsigned int *);
void qsort(void *base,int count,int size,int (*compare)());

#pragma pack(push,1)
struct session_order_entry {
    int score;
    unsigned char value;
    unsigned char unused;
};
#pragma pack(pop)

void FUN_00516750(int param_1)
{
    int outer;
    struct frame {
        int inner;
        struct session_order_entry entries[4];
        int result;
    } f;

    for (outer = 0; outer < 2; outer++) {
        f.result = FUN_004a1f20(outer,param_1);
        for (f.inner = 0; f.inner < 4; f.inner++) {
            f.entries[f.inner].value = f.inner;
            f.entries[f.inner].score = DAT_00638ba8[f.result * 0x606 + f.inner + 0x5e];
        }
        qsort(f.entries,4,6,FUN_00511610);
        for (f.inner = 0; f.inner < 4; f.inner++) {
            if (f.inner < 3 && f.entries[f.inner + 1].score == f.entries[f.inner].score &&
                f.entries[f.inner + 1].score != 0xff) {
                f.entries[f.inner + 1].score++;
            } else if (f.entries[f.inner].score == 0) {
                f.entries[f.inner].score = 0xff;
            }
        }
        qsort(f.entries,4,6,FUN_00511610);
        for (f.inner = 0; f.inner < 4; f.inner++) {
            DAT_00638ba8[f.result * 0x606 + f.inner + 0x5e] = f.entries[f.inner].score;
        }
    }
}
