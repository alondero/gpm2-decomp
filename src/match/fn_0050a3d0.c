// MATCH: exact
// Oracle function at virtual address 0x0050a3d0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern int DAT_0057b294;
extern unsigned char DAT_0053ecd0[];
int sprintf();
int memmove();
void FUN_00535a00();
void FUN_00509a90();
int FUN_00535870();

void FUN_0050a3d0(void)
{
    struct frame {
        char after[52];
        char before[100];
        int ptr17;
        int ii;
        int ptr5;
        int remaining;
        int type;
        int record;
    } f;

    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2ee == 2) {
            FUN_00535a00();
        }
        goto continuation;
    }
    goto done;
continuation:
    sprintf(f.before,"$s B4 cull=%d",DAT_0057b294);
    FUN_00509a90(f.before);
    f.remaining = DAT_0057b294 * 0x7f;
    f.record = (int)DAT_0053ecd0;
    for (f.ii = 0; f.ii < DAT_0057b294; f.ii++) {
        f.type = *(unsigned char *)(f.record + 4);
        f.ptr5 = f.record + 5;
        f.ptr17 = f.record + 0x17;
        if (f.type == 2) {
            if (FUN_00535870(*(int *)(f.ptr5 + 2)) == 0) {
                if (*(int *)(f.ptr5 + 2) != 0x33 || *(int *)(f.ptr17 + 2) != 0x66) {
                    goto delete;
                }
            }
            f.record += 0x7f;
            goto loopend;
        }
delete:
        memmove(f.record,f.record + 0x7f,f.remaining - 0x7f);
        DAT_0057b294--;
        if (DAT_0057b294 < 0) {
            DAT_0057b294 = 0;
        }
loopend:
        f.remaining -= 0x7f;
    }
    sprintf(f.after,"$s after cull=%d",DAT_0057b294);
    FUN_00509a90(f.after);
done:
    ;
}
