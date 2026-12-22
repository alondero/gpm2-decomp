// MATCH: exact
// Oracle function at virtual address 0x004707e0.

extern unsigned short DAT_00645d02;
extern unsigned int DAT_0069c998;
int FUN_00470860(void);
int FUN_00472180(void);
int FUN_00473290(void);

void FUN_004707e0(int param_1)
{  switch (param_1) {
    case 0:
        FUN_00473290();
        break;
    case 1:
        DAT_00645d02 = 0;
        FUN_00470860();
        break;
    case 2:
        DAT_0069c998 = 1;
        FUN_00472180();
        break;
    }
}
