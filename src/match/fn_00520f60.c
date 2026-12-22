// MATCH: exact
// Oracle function at virtual address 0x00520f60.

extern int network_player;
extern int network_mode;
extern short DAT_0066d1ac;
extern short DAT_0066d266;
extern unsigned char session_type;
void show_area();
void FUN_00476150();
void restore_area();
void FUN_00532960();

void FUN_00520f60(int pp, int mm, int jj)
{
    struct frame {
        int vv;
        int zz;
        int yy;
        int xx;
    } f;

    f.xx = 0x86;
    f.yy = 0x1e;
    f.zz = 0x1ac;
    if (session_type == 2) {
        if (mm != 0) {
            f.vv = (pp + 0) * f.xx / mm;
        } else {
            f.vv = 0;
        }
        restore_area(f.yy, f.zz, 0x8d, 0x1c);
        FUN_00476150(f.yy + 4, f.zz + 5, f.xx, 0x15, f.vv, f.xx, 4);
        if (jj != 0) {
            show_area(f.yy, f.zz, 0x8d, 0x1c);
        }
        if (network_mode != 0 && network_player + 0 == 0) {
            FUN_00532960(0, 0, 0x67, DAT_0066d266, DAT_0066d1ac);
        }
    }
}
