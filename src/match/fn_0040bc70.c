// MATCH: exact
// Oracle function at virtual address 0x0040bc70.

extern unsigned char DAT_006ba6e3;
extern int pressed_key;
extern char DAT_00715434[];
struct block_10 { char bytes[10]; };
extern int ignore_key();
extern int show_cheat_panel();
extern int tolower();

void FUN_0040bc70(void)
{
#pragma pack(push, 1)
    struct {
        char local_c[12];
    } _f;
#pragma pack(pop)

    *(struct block_10 *)_f.local_c = *(struct block_10 *)DAT_00715434;
    if (*(char *)(_f.local_c + DAT_006ba6e3) == tolower(pressed_key)) {
        DAT_006ba6e3++;
        if (*(char *)(_f.local_c + DAT_006ba6e3) == 0) {
            DAT_006ba6e3 = 0;
            show_cheat_panel();
        }
    }
    else {
        DAT_006ba6e3 = 0;
    }
    ignore_key();
}
