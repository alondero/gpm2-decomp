// MATCH: exact
// Oracle function at virtual address 0x004ebcf0.

extern short DAT_00645d02;
extern int active_control;
int FUN_00480000(int param_1);
int FUN_004c3df0(void);
int FUN_004e8400(void);

void FUN_004ebcf0(void)
{
    struct frame {
        int enabled;
    } f;

    f.enabled = active_control;
    goto outer_test;
outer_body:
    do {
        switch ((int)DAT_00645d02) {
        case 0:
            FUN_004e8400();
            break;
        case 10:
            FUN_004c3df0();
            break;
        default:
            FUN_00480000(1);
            break;
        }
        goto function_done;
    outer_dead1:
        goto function_done;
    outer_dead2:
        goto function_done;
    outer_test: ;
    } while (f.enabled == 1);
    goto function_done;
function_done:
    ;
}
