// MATCH: exact
// Oracle function at virtual address 0x0050b100.

#include "car.h"

extern char DAT_00407550[];
extern char DAT_0050b460[];
extern char DAT_0050b920[];
extern char DAT_0050bab0[];
extern int network_player;
extern int network_mode;
extern short DAT_0061b262;
extern short DAT_0061b26e;
extern int DAT_00651474;
extern short DAT_00651596;
extern short DAT_00651b0c;
extern short DAT_00651b48;
extern int DAT_006610fc;
extern char DAT_0066d268;
extern short DAT_0066d40a;
extern unsigned char session_type;
extern unsigned short DAT_0066e508;
extern short DAT_0067db28;
extern unsigned char DAT_006b4756;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int main_window;
extern int graphics_buffer;
extern int control_count;
extern char DAT_0071bea4[];
extern char DAT_0071bebc[];
struct block_12 { char bytes[12]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int load_file();
extern int FUN_00407790();
extern int FUN_0044e0e0();
extern int FUN_0044e240();
extern int FUN_0044ead0();
extern int FUN_00450010();
extern int FUN_00486220();
extern int FUN_00487020();
extern int FUN_004b3530();
extern int FUN_004f7d80();
extern int send_packet();
extern int FUN_0050add0();
extern int FUN_0050b040();
extern int FUN_0050b0c0();
extern int FUN_0050bf20();
extern int FUN_0050c410();
extern int FUN_00523130();

void FUN_0050b100(void)
{
#pragma pack(push, 1)
    struct {
        unsigned char local_24;
        char pad_1[3];
        int local_20;
        int local_1c;
        char local_18[12];
        char local_c[8];
        int local_4;
    } _f;
#pragma pack(pop)

    DAT_0066d40a = 1;
    DAT_00651474 = 0;
    DAT_00651596 = DAT_0067db28;
    DAT_00651b0c = DAT_00651596;
    FUN_00486220();
    for (_f.local_4 = 0; _f.local_4 < 0x27; _f.local_4++) {
        if (cars[_f.local_4].status < 8) {
            cars[_f.local_4].status = (char)session_type;
        }
    }
    if ((DAT_006b4756 >> session_type - 1 & 1) != 0) {
        *(struct block_12 *)_f.local_18 = *(struct block_12 *)DAT_0071bea4;
        memset(_f.local_c, 0, 8);
        load_file((int)_f.local_18, graphics_buffer, 0x2e40);
        load_file("stlites.edy", graphics_buffer + 0x4e20, 0x1a40);
        if (session_type == 5) {
            FUN_004b3530(0x2f, 0);
        }
        if (network_mode != 0 && network_player == 0 && (DAT_0066e508 & 8) == 0) {
            _f.local_20 = 4;
            _f.local_1c = session_type;
            send_packet(0x1d, 0, 0xfe, 0, (int)&_f.local_20, 8);
        }
        DAT_006dc704 = DAT_006e8ed0;
        DAT_0061b26e = 0;
        DAT_0061b262 = 1;
        if (network_mode != 0 && network_mode == 2) {
            FUN_00523130();
        }
        FUN_0044e0e0((int)DAT_0050b460, (int)DAT_0050bab0, (int)DAT_00407550);
        FUN_0044e240(0, (int)DAT_0071bebc, 0x23a, 0x199, 0, 0x400d, 0, 7, 0);
        if (network_mode != 0 && network_player != 0) {
            FUN_00450010(control_count - 1);
        }
        FUN_0044ead0(0);
        FUN_004f7d80(0, main_window);
        if (session_type == 5) {
            DAT_006610fc = 0;
            FUN_00407790((int)DAT_0050b920, 2);
        }
    }
    else {
        FUN_0050c410();
        if (session_type == 2) {
        }
        else {
            if (DAT_00651b48 != 0 && session_type >= 2) {
                DAT_00651b48 = 0;
                session_type--;
            }
            FUN_0050b040(0);
            _f.local_24 = (char)session_type;
            session_type++;
            if (_f.local_24 >= 5) {
                FUN_0050bf20();
            }
            else {
                if (session_type == 4) {
                    FUN_00487020();
                    if (((unsigned int)DAT_006b4756 >> 4 & 1) != 0 || ((unsigned int)DAT_006b4756 >> 3 & 1) != 0) {
                        FUN_0050b0c0();
                        DAT_0066d268 = 1;
                    }
                    else {
                        FUN_0050add0(0);
                    }
                }
                else {
                    FUN_0050add0(0);
                }
            }
        }
    }
}
