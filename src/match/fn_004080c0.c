// MATCH: exact
// Oracle function at virtual address 0x004080c0. Written by tools/match_auto.py.

extern int DAT_006b75ec;
extern int DAT_006b75f0;
extern int DAT_006be738;
extern int DAT_006be73c;
extern int DAT_006be740;
extern int DAT_006e86a0;
extern int DAT_006e86a4;
extern int DAT_006e86a8;
extern int DAT_006e86ac;
extern int DAT_006e86b0;
extern int DAT_006e86b4;
extern int DAT_006e86b8;
extern int DAT_006e86bc;
extern int DAT_006e86c0;
extern int DAT_006e86c4;
extern int DAT_006e86c8;
extern int DAT_006e86cc;
extern int DAT_006e86d0;
extern int DAT_006e8ed0;
extern int DAT_006f7344;
extern int DAT_006f7350;
extern int DAT_006f7360;
extern int DAT_006f7364;
extern int DAT_006f7368;
extern int DAT_006f736c;
extern int DAT_006f7378;
extern int DAT_00713cf0;
__declspec(dllimport) int __stdcall GlobalLock(int);

void FUN_004080c0()
{
    DAT_006b75ec = GlobalLock(DAT_006e86a0);
    DAT_006b75f0 = DAT_006b75ec;
    DAT_006be73c = GlobalLock(DAT_006e86a4);
    DAT_006f7378 = GlobalLock(DAT_006e86a8);
    DAT_006e8ed0 = GlobalLock(DAT_006e86ac);
    DAT_00713cf0 = GlobalLock(DAT_006e86b0);
    DAT_006f7344 = GlobalLock(DAT_006e86b4);
    DAT_006be740 = GlobalLock(DAT_006e86b8);
    DAT_006f7350 = GlobalLock(DAT_006e86bc);
    DAT_006f7368 = GlobalLock(DAT_006e86c0);
    DAT_006f736c = GlobalLock(DAT_006e86c4);
    DAT_006be738 = GlobalLock(DAT_006e86c8);
    DAT_006f7360 = GlobalLock(DAT_006e86cc);
    DAT_006f7364 = GlobalLock(DAT_006e86d0);
}
