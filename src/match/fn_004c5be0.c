// MATCH: partial (masked 96.8%, 108 differ)
// Oracle function at virtual address 0x004c5be0. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_00511610[];
extern unsigned char DAT_005ca000;
extern char DAT_005ca0a0[];
extern char DAT_005ca0b0[];
extern unsigned char DAT_005caf40;
extern unsigned char DAT_00638ba7;
extern int DAT_00638ba8;
extern char DAT_00647460[];
extern char DAT_00661110[];
extern char DAT_0066dc40[];
extern char DAT_0066dc42[];
extern char DAT_0066dc44[];
extern char DAT_0066dc46[];
extern char DAT_0066dc48[];
extern char DAT_0066dc4a[];
extern char DAT_0066dc4c[];
extern short DAT_0066dc50;
extern short DAT_0066dc5e;
extern char DAT_0069cbb0[];
extern char DAT_0069cbb2[];
extern char DAT_0069cbb4[];
extern char DAT_0069cbb6[];
extern char DAT_0069cbb8[];
extern char DAT_0069cbba[];
extern char DAT_0069cbbc[];
extern char DAT_0069cbbe[];
extern short DAT_0069cebc;
extern unsigned char DAT_0069cf0c;
extern char DAT_0069cf0e[];
extern char DAT_0069d252[];
extern char DAT_0069e0f0[];
extern short DAT_0069eb24;
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_0069ec05[];
extern char DAT_0069ec20[];
extern char DAT_0069ec30[];
extern char DAT_0069eccc[];
extern char DAT_0069f2a3[];
extern char DAT_0069f2a6[];
extern char DAT_0069f2a7[];
extern char DAT_0069f2a8[];
extern char DAT_0069f2aa[];
extern char DAT_0069f2ac[];
extern char DAT_0069f2b2[];
extern char DAT_0069f2b3[];
extern char DAT_0069f2b4[];
extern char DAT_0069f53a[];
extern char DAT_0069f61c[];
extern char DAT_0069f976[];
extern char DAT_006ac440[];
extern short DAT_006ac458;
extern short DAT_006ac45a;
extern short DAT_006ac45c;
extern unsigned char DAT_006ac4b8;
extern unsigned char DAT_006ac4bd;
extern unsigned char DAT_006ac4be;
extern unsigned short DAT_006ac4c0;
extern unsigned char DAT_006ac4cc;
extern unsigned char DAT_006ac4cd;
extern short DAT_006ac4ce;
extern char DAT_006ac4f2[];
extern char DAT_006ac4f4[];
extern char DAT_006ad162[];
extern char DAT_006ad164[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb24[];
extern char DAT_006adb28[];
extern char DAT_006adb29[];
extern char DAT_006adb2c[];
extern char DAT_006adb36[];
extern char DAT_006adb38[];
extern char DAT_006adb40[];
extern char DAT_006adb42[];
extern char DAT_006adb44[];
extern char DAT_006adb48[];
extern char DAT_006adb4a[];
extern char DAT_006adb50[];
extern char DAT_006adb52[];
extern char DAT_006adb57[];
extern char DAT_006adb58[];
extern char DAT_006adb5a[];
extern char DAT_006adb5c[];
extern char DAT_006adb6d[];
extern char DAT_006adb7e[];
extern char DAT_006adb7f[];
extern char DAT_006adb84[];
extern char DAT_006adb8a[];
extern char DAT_006adb8b[];
extern char DAT_006b1ca2[];
extern char DAT_006b1cb2[];
extern char DAT_006b37d0[];
extern short DAT_006b37f8;
extern short DAT_006b37fa;
extern char DAT_006b3d42[];
extern char DAT_006b3d44[];
extern char DAT_006b47ae[];
extern char DAT_006b65f0[];
extern short DAT_006dc7e0;
struct block_148 { char bytes[148]; };
extern int FUN_004087b0();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_004417d0();
extern int FUN_00475390();
extern int FUN_004c3230();
extern int FUN_004de2e0();
extern int FUN_004e59b0();
extern int FUN_004e5ae0();
extern int FUN_004e9b20();
extern int FUN_005115b0();
extern int memset();
extern int qsort();
extern int rand();
extern int strcpy();

void FUN_004c5be0(void)
{
#pragma pack(push, 1)
  struct {
    char local_84[4];
    char local_80[16];
    int local_70;
    int local_6c;
    int local_68;
    int local_64;
    int local_60;
    int local_5c;
    int local_58;
    int local_54;
    int local_50;
    int local_4c;
    int local_48;
    int local_44;
    int local_40;
    int local_3c;
    int local_38;
    int local_34;
    int local_30;
    int local_2c;
    char local_28[16];
    char local_18;
    char pad_1[3];
    int local_14;
    int local_10;
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_44 = 0;
  _f.local_10 = DAT_0069eb24;
  _f.local_3c = 0;
  DAT_0069eb24 = DAT_005caf40;
  _f.local_18 = (char)DAT_005ca000;
  *(struct block_148 *)DAT_006ac440 = *(struct block_148 *)DAT_005ca0b0;
  memset((int)_f.local_28, 0, 0xe);
  for (_f.local_14 = 0; _f.local_14 < 0x4e; _f.local_14++) {
    *(char *)(DAT_006adb7f + _f.local_14 * 0xae) = 0xff;
    *(char *)(DAT_006adb6d + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) = 0;
    *(char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) = 0xff;
  }
  for (_f.local_40 = 0; _f.local_40 < 0x27; _f.local_40++) {
    *(short *)(DAT_0066dc42 + _f.local_40 * 0xe) = 0xffff;
  }
  _f.local_38 = DAT_0069cebc;
  for (_f.local_40 = 0; _f.local_40 < _f.local_38; _f.local_40++) {
    _f.local_3c++;
    _f.local_50 = *(short *)(DAT_0069cbb0 + _f.local_40 * 0x1a);
    _f.local_14 = *(short *)(_f.local_50 * 0x606 + DAT_00638ba8 + 0x22);
    *(short *)(DAT_0066dc40 + _f.local_40 * 0xe) = *(short *)(DAT_0069cbb2 + _f.local_40 * 0x1a);
    *(short *)(DAT_0066dc42 + _f.local_40 * 0xe) = *(short *)(DAT_0069cbb4 + _f.local_40 * 0x1a);
    *(short *)(DAT_0066dc44 + _f.local_40 * 0xe) = *(short *)(DAT_0069cbbe + _f.local_40 * 0x1a);
    *(short *)(DAT_0066dc46 + _f.local_40 * 0xe) = *(short *)(DAT_0069cbb6 + _f.local_40 * 0x1a);
    *(short *)(DAT_0066dc48 + _f.local_40 * 0xe) = *(short *)(DAT_0069cbb8 + _f.local_40 * 0x1a);
    *(short *)(DAT_0066dc4a + _f.local_40 * 0xe) = *(short *)(DAT_0069cbba + _f.local_40 * 0x1a);
    *(short *)(DAT_0066dc4c + _f.local_40 * 0xe) = *(short *)(DAT_0069cbbc + _f.local_40 * 0x1a);
    *(char *)(DAT_00661110 + _f.local_40) = *(char *)(DAT_00647460 + _f.local_50);
    *(char *)(DAT_006adb7f + _f.local_14 * 0xae) = *(char *)(_f.local_50 * 0x606 + DAT_00638ba8 + 0xc);
    *(char *)(DAT_006adb7e + _f.local_14 * 0xae) = 0;
    (*(short *)(DAT_006adb40 + _f.local_14 * 0xae))++;
    (*(char *)(DAT_006adb52 + _f.local_14 * 0xae))++;
    *(char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) = (char)_f.local_40;
    if (*(unsigned char *)(_f.local_50 * 0x606 + DAT_00638ba8 + 0x21) < 0) {
      *(char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) = 0xff;
    }
    *(char *)(_f.local_28 + *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x24)) = 1;
  }
  _f.local_4 = *(short *)DAT_0066dc4c + ((*(short *)DAT_0066dc46 * 0x3c + *(short *)DAT_0066dc48) * 0x3c + *(short *)DAT_0066dc4a) * 0x3e8;
  _f.local_c = DAT_006ac4c0 + (DAT_006ac4bd * 0x3c + DAT_006ac4be) * 0x3e8;
  for (_f.local_50 = 1; _f.local_3c > _f.local_50; _f.local_50++) {
    if (*(short *)(DAT_0066dc44 + _f.local_50 * 0xe) == DAT_006ac4b8) {
      _f.local_34 = *(short *)(DAT_0066dc4c + _f.local_50 * 0xe) + ((*(short *)(DAT_0066dc46 + _f.local_50 * 0xe) * 0x3c + *(short *)(DAT_0066dc48 + _f.local_50 * 0xe)) * 0x3c + *(short *)(DAT_0066dc4a + _f.local_50 * 0xe)) * 0x3e8;
      if (_f.local_34 - _f.local_4 > _f.local_c) {
        _f.local_30 = (_f.local_34 - _f.local_4) / _f.local_c;
        *(short *)(DAT_0066dc44 + _f.local_50 * 0xe) = *(short *)(DAT_0066dc44 + _f.local_50 * 0xe) - _f.local_30;
      }
    }
  }
  strcpy((int)(DAT_006ac440 + 0x32), FUN_004087b0(*(short *)DAT_0066dc40));
  strcpy((int)(DAT_006ac440 + 0x46), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)DAT_0066dc42 * 0xe78) * 0x14));
  (*(char *)(DAT_006adb57 + *(short *)DAT_0066dc40 * 0xae))++;
  *(struct block_148 *)(DAT_006b65f0 + DAT_005ca000 * 0x94) = *(struct block_148 *)DAT_006ac440;
  for (_f.local_40 = 0; (unsigned int)_f.local_40 < 0x14; _f.local_40++) {
    if (*(short *)(DAT_0066dc42 + _f.local_40 * 0xe) != -1) {
      _f.local_14 = *(short *)(DAT_0066dc40 + _f.local_40 * 0xe);
      *(char *)(DAT_006adb6d + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) = *(char *)(DAT_006b37d0 + _f.local_40 * 2);
      if (*(short *)(DAT_006b37d0 + _f.local_40 * 2) != 0) {
        (*(short *)(DAT_006adb4a + _f.local_14 * 0xae))++;
        *(short *)(DAT_006adb5a + _f.local_14 * 0xae) = *(unsigned short *)(DAT_006adb5a + _f.local_14 * 0xae) + *(short *)(DAT_006b37d0 + _f.local_40 * 2);
        *(short *)(DAT_006adb44 + _f.local_14 * 0xae) = *(unsigned short *)(DAT_006adb44 + _f.local_14 * 0xae) + *(short *)(DAT_006b37d0 + _f.local_40 * 2);
        if (_f.local_40 < 0xd && (_f.local_50 = *(short *)(DAT_0066dc42 + _f.local_40 * 0xe)) != -1) {
          *(short *)(DAT_0069f61c + _f.local_50 * 0xe78) = *(unsigned short *)(DAT_0069f61c + _f.local_50 * 0xe78) + *(short *)(DAT_006b37d0 + _f.local_40 * 2);
          for (_f.local_4c = 0; _f.local_4c < 0x1a; _f.local_4c++) {
            if (*(unsigned char *)(DAT_0069ec30 + _f.local_4c * 6 + _f.local_50 * 0xe78) != 0) {
              *(short *)(DAT_0069eccc + _f.local_4c * 2 + _f.local_50 * 0xe78) = *(unsigned short *)(DAT_0069eccc + _f.local_4c * 2 + _f.local_50 * 0xe78) + *(short *)(DAT_006b37d0 + _f.local_40 * 2) * 0xa;
            }
          }
        }
      }
      *(char *)(DAT_006adb7e + _f.local_14 * 0xae) = *(char *)(DAT_006b37d0 + _f.local_40 * 2);
      FUN_00475390(*(unsigned char *)(DAT_006adb21 + _f.local_14 * 0xae), 8, *(short *)(DAT_006b37d0 + _f.local_40 * 2) * 0x2710);
    }
  }
  FUN_00475390(*(unsigned char *)(DAT_006adb21 + DAT_00638ba7 * 0xae), 8, 0x2710);
  *(short *)(DAT_006adb5a + DAT_00638ba7 * 0xae) = *(unsigned short *)(DAT_006adb5a + DAT_00638ba7 * 0xae) + DAT_006b37fa;
  *(char *)(DAT_006adb6d + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) = *(unsigned char *)(DAT_006adb6d + (DAT_0069eb24 - _f.local_14) + _f.local_14 * 0xaf) + DAT_006b37fa;
  *(char *)(DAT_006adb7e + _f.local_14 * 0xae) = *(unsigned char *)(DAT_006adb7e + _f.local_14 * 0xae) + DAT_006b37fa;
  *(short *)(DAT_006adb44 + _f.local_14 * 0xae) = *(unsigned short *)(DAT_006adb44 + _f.local_14 * 0xae) + DAT_006b37fa;
  *(short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + DAT_00638ba7 * 0xae) * 0xe78) = *(unsigned short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + DAT_00638ba7 * 0xae) * 0xe78) + DAT_006b37fa;
  for (_f.local_44 = 0; _f.local_44 < 0xd; _f.local_44++) {
    if (*(unsigned char *)(DAT_0069eb3b + _f.local_44 * 0xe78) == 1) {
      for (_f.local_40 = 0; _f.local_40 < 0xd; _f.local_40++) {
        if (*(short *)(DAT_0066dc42 + _f.local_40 * 0xe) == _f.local_44) {
          if (*(unsigned char *)(DAT_0069f2a3 + _f.local_44 * 0xe78) < 3 && *(unsigned char *)(DAT_0069f2a3 + _f.local_44 * 0xe78) * 2 + 2 < _f.local_40) {
            _f.local_2c = (rand() << 2) / 0x7fff;
            switch (_f.local_2c) {
            case 0:
              _f.local_2c = FUN_00441650(_f.local_44);
              if (*(short *)(DAT_006b3d42 + _f.local_2c * 0x4c) != 0) {
                (*(short *)(DAT_006b3d42 + _f.local_2c * 0x4c))--;
              }
              break;
            case 1:
              _f.local_2c = FUN_004416b0(_f.local_44);
              if (*(short *)(DAT_006ac4f2 + _f.local_2c * 0x4c) != 0) {
                (*(short *)(DAT_006ac4f2 + _f.local_2c * 0x4c))--;
              }
              break;
            case 2:
              _f.local_2c = FUN_00441710(_f.local_44);
              if (*(short *)(DAT_006ad162 + _f.local_2c * 0x4c) != 0) {
                (*(short *)(DAT_006ad162 + _f.local_2c * 0x4c))--;
              }
              break;
            case 3:
              _f.local_2c = FUN_00441770(_f.local_44);
              if (*(short *)(DAT_0069d252 + _f.local_2c * 0x4e) != 0) {
                (*(short *)(DAT_0069d252 + _f.local_2c * 0x4e))--;
              }
              break;
            }
          }
          break;
        }
      }
    }
  }
  for (_f.local_40 = 0; _f.local_40 < 0xd; _f.local_40++) {
    if (*(short *)DAT_0066dc42 == _f.local_40) {
      (*(char *)(DAT_0069f2a7 + _f.local_40 * 0xe78))++;
      (*(short *)(DAT_0069f2ac + _f.local_40 * 0xe78))++;
      _f.local_14 = *(short *)DAT_0066dc40;
      (*(short *)(DAT_006adb42 + _f.local_14 * 0xae))++;
      _f.local_2c = FUN_00441650(_f.local_44);
      if (*(short *)(DAT_006b3d42 + _f.local_2c * 0x4c) < 4) {
        (*(short *)(DAT_006b3d42 + _f.local_2c * 0x4c))++;
      }
      _f.local_2c = FUN_004416b0(_f.local_44);
      if (*(short *)(DAT_006ac4f2 + _f.local_2c * 0x4c) < 4) {
        (*(short *)(DAT_006ac4f2 + _f.local_2c * 0x4c))++;
      }
      _f.local_2c = FUN_00441710(_f.local_44);
      if (*(short *)(DAT_006ad162 + _f.local_2c * 0x4c) < 4) {
        (*(short *)(DAT_006ad162 + _f.local_2c * 0x4c))++;
      }
      _f.local_2c = FUN_00441770(_f.local_44);
      if (*(short *)(DAT_0069d252 + _f.local_2c * 0x4e) < 4) {
        (*(short *)(DAT_0069d252 + _f.local_2c * 0x4e))++;
      }
      FUN_00475390(_f.local_40, 0xb, *(int *)(DAT_006b3d44 + FUN_00441650(_f.local_40) * 0x4c));
      FUN_00475390(_f.local_40, 0xc, *(int *)(DAT_006ac4f4 + FUN_004416b0(_f.local_40) * 0x4c));
      FUN_00475390(_f.local_40, 0xd, *(int *)(DAT_006ad164 + FUN_00441710(_f.local_40) * 0x4c));
      FUN_00475390(_f.local_40, 0xe, *(int *)(DAT_006adb38 + _f.local_14 * 0xae));
    }
    else {
      *(char *)(DAT_0069f2a7 + _f.local_40 * 0xe78) = 0;
    }
  }
  (*(char *)(DAT_0069f2b2 + *(short *)DAT_0066dc42 * 0xe78))++;
  if (DAT_0066dc50 != -1) {
    (*(char *)(DAT_0069f2b3 + DAT_0066dc50 * 0xe78))++;
  }
  if (DAT_0066dc5e != -1) {
    (*(char *)(DAT_0069f2b4 + DAT_0066dc5e * 0xe78))++;
  }
  _f.local_58 = 0x270f;
  _f.local_60 = 0x270f;
  _f.local_54 = 0x270f;
  _f.local_5c = -1;
  for (_f.local_40 = 0; _f.local_40 < 0x27; _f.local_40++) {
    if (FUN_004c3230(0, *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x4f4), *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x4f6), *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x4f8), 0, _f.local_58, _f.local_60, _f.local_54) != 0) {
      _f.local_5c = *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x22);
      _f.local_58 = *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x4f4);
      _f.local_60 = *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x4f6);
      _f.local_54 = *(short *)(_f.local_40 * 0x606 + DAT_00638ba8 + 0x4f8);
    }
  }
  if (_f.local_5c == -1 || _f.local_58 == 0x270f) {
    _f.local_5c = (rand() << 2) / 0x7fff;
    _f.local_5c = *(short *)(DAT_0069cbb0 + _f.local_5c * 0x1a);
    if (*(unsigned char *)(_f.local_5c * 0x606 + DAT_00638ba8 + 0x514) < 8) {
      _f.local_5c = DAT_00638ba7;
    }
    else {
      _f.local_5c = *(short *)(_f.local_5c * 0x606 + DAT_00638ba8 + 0x22);
    }
    strcpy((int)(DAT_006ac440 + 0x1e), FUN_004087b0(_f.local_5c));
    DAT_006ac458 = DAT_006ac4cc;
    DAT_006ac45a = DAT_006ac4cd;
    DAT_006ac45c = DAT_006ac4ce;
  }
  *(short *)(DAT_006adb5a + _f.local_5c * 0xae) = *(unsigned short *)(DAT_006adb5a + _f.local_5c * 0xae) + DAT_006b37f8;
  *(short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + _f.local_5c * 0xae) * 0xe78) = *(unsigned short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + _f.local_5c * 0xae) * 0xe78) + DAT_006b37f8;
  (*(short *)(DAT_006adb48 + _f.local_5c * 0xae))++;
  *(char *)(DAT_006adb6d + (DAT_0069eb24 - _f.local_5c) + _f.local_5c * 0xaf) = *(unsigned char *)(DAT_006adb6d + (DAT_0069eb24 - _f.local_5c) + _f.local_5c * 0xaf) + DAT_006b37f8;
  if (_f.local_5c >= 0) {
    FUN_00475390(*(unsigned char *)(DAT_006adb21 + _f.local_5c * 0xae), 8, 0x1388);
  }
  for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
    if (*(int *)(DAT_0069f53a + DAT_006dc7e0 * 0xe78) != 0) {
      FUN_004de2e0(DAT_006dc7e0, 0, 0xb, *(int *)(DAT_0069f53a + DAT_006dc7e0 * 0xe78), DAT_005ca000, -1);
    }
  }
  for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
    for (_f.local_2c = 0; _f.local_2c < 7; _f.local_2c++) {
      if (_f.local_2c != 5) {
        *(char *)(DAT_0069ec05 + _f.local_2c + DAT_006dc7e0 * 0xe78) = 0;
      }
    }
  }
  FUN_004e9b20();
  for (_f.local_40 = 0; _f.local_40 < 0x4e; _f.local_40++) {
    if (_f.local_40 < 0xd && *(unsigned char *)(DAT_0069eb3b + _f.local_40 * 0xe78) != 2) {
      if (*(unsigned char *)(DAT_0069f2a6 + _f.local_40 * 0xe78) == 0 && (DAT_0069eb24 == 6 || DAT_0069eb24 == 9 || DAT_0069eb24 == 0xe)) {
        FUN_004e59b0(7, _f.local_40, 0);
      }
      if ((DAT_0069eb24 == 4 || DAT_0069eb24 == 7 || DAT_0069eb24 == 0xc) && *(unsigned char *)(DAT_0069eb3b + _f.local_40 * 0xe78) == 1 && *(unsigned char *)(DAT_0069f2a8 + _f.local_40 * 0xe78) + 2 < *(unsigned char *)(DAT_0069f2a6 + _f.local_40 * 0xe78)) {
        FUN_004e59b0(0xe, _f.local_40, 0);
      }
      if ((DAT_0069eb24 == 7 || DAT_0069eb24 == 8 || DAT_0069eb24 == 0xd) && *(unsigned char *)(DAT_0069eb3b + _f.local_40 * 0xe78) == 1 && *(unsigned short *)(DAT_0069f61c + _f.local_40 * 0xe78) > 0 && *(unsigned char *)(DAT_0069f2a8 + _f.local_40 * 0xe78) - 2 > *(unsigned char *)(DAT_0069f2a6 + _f.local_40 * 0xe78)) {
        FUN_004e59b0(0xf, _f.local_40, 0);
      }
      if (*(short *)DAT_0066dc42 == _f.local_40 && DAT_0066dc50 == _f.local_40) {
        FUN_004e59b0(0x13, _f.local_40, 0);
      }
    }
    if (DAT_00638ba7 == _f.local_40) {
      if (*(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) == 0) {
        FUN_004e59b0(0x12, _f.local_40, 0);
      }
      else {
        if (*(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) == 0) {
          FUN_004e59b0(0x11, _f.local_40, rand() * 0xa / 0x7fff);
        }
      }
    }
    if (*(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) == 1 && *(unsigned short *)(DAT_006adb42 + _f.local_40 * 0xae) == 0) {
      FUN_004e59b0(0x30, _f.local_40, rand() * 0xa / 0x7fff);
    }
    if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb22 + _f.local_40 * 0xae) == 1 && *(unsigned short *)(DAT_006adb5a + _f.local_40 * 0xae) == 0 && (DAT_0069eb24 == 6 || DAT_0069eb24 == 0xa || DAT_0069eb24 == 0xc)) {
      FUN_004e59b0(2, _f.local_40, rand() * 0x14 / 0x7fff);
    }
    if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb22 + _f.local_40 * 0xae) == 0 && *(unsigned short *)(DAT_006adb5a + _f.local_40 * 0xae) == 0 && (DAT_0069eb24 == 0xa || DAT_0069eb24 == 0xe)) {
      FUN_004e59b0(0x31, _f.local_40, rand() * 0x14 / 0x7fff);
    }
    if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) == *(unsigned short *)(DAT_006adb44 + _f.local_40 * 0xae) && *(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) != 0) {
      FUN_004e59b0(0x32, _f.local_40, rand() * 0x14 / 0x7fff);
    }
    else {
      if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) == *(unsigned short *)(DAT_006adb5a + _f.local_40 * 0xae) && *(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) != 0 && DAT_0069eb24 >= 3) {
        FUN_004e59b0(3, _f.local_40, rand() * 0x14 / 0x7fff);
      }
    }
    if (*(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) == 0 && *(unsigned short *)(DAT_006adb42 + _f.local_40 * 0xae) == 1) {
      FUN_004e59b0(4, _f.local_40, rand() * 0x14 / 0x7fff);
    }
    else {
      if ((DAT_0069eb24 > 2 || (_f.local_40 < 0xe && *(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78) == 1)) && *(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) == 0 && *(unsigned char *)(DAT_006adb57 + _f.local_40 * 0xae) == 1) {
        FUN_004e59b0(0x33, _f.local_40, rand() * 0x14 / 0x7fff);
      }
    }
    if (DAT_0069eb24 >= 3 && *(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - 2 - _f.local_40) + _f.local_40 * 0xaf) == 0 && *(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - 1 - _f.local_40) + _f.local_40 * 0xaf) == 0 && *(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) == 0) {
      _f.local_64 = DAT_0069eb24;
      _f.local_68 = 0;
      while (_f.local_64 >= 0 && *(unsigned char *)(DAT_006adb5c + _f.local_40 * 0xae + _f.local_64) == 0) {
        _f.local_64--;
        _f.local_68++;
      }
      FUN_004e59b0(6, _f.local_40, _f.local_68);
    }
    if (DAT_0069cf0c - 1 == DAT_0069eb24 && *(unsigned char *)(DAT_006adb58 + _f.local_40 * 0xae) == 0 && *(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78) != 2 && *(unsigned char *)(DAT_006adb22 + _f.local_40 * 0xae) < 2) {
      (*(char *)(DAT_006adb84 + _f.local_40 * 0xae))++;
      (*(char *)(DAT_0069f976 + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78))++;
      if (*(unsigned char *)(DAT_006adb84 + _f.local_40 * 0xae) == 1) {
        FUN_004e59b0(0xa, _f.local_40, 0);
      }
      else {
        FUN_004e59b0(9, _f.local_40, 0);
      }
    }
    if (*(char *)(DAT_006adb8b + _f.local_40 * 0xae) != 0) {
      _f.local_2c = *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae);
      if (*(unsigned char *)(DAT_005ca0a0 + _f.local_2c) != 0) {
        FUN_004de2e0(_f.local_2c, 0, 0xa, _f.local_40, 0, -1);
      }
      else {
        if ((*(int *)(DAT_0069ec20 + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78 + *(unsigned char *)(DAT_006adb22 + _f.local_40 * 0xae) * 4) & 2) != 0) {
          _f.local_8 = (unsigned int)*(int *)(DAT_006adb24 + _f.local_40 * 0xae) / *(unsigned char *)(DAT_006adb28 + _f.local_40 * 0xae);
          FUN_004de2e0(_f.local_2c, 0, 0xa, _f.local_40, _f.local_8, -1);
          FUN_00475390(_f.local_2c, 7, _f.local_8);
        }
        else {
          if ((*(int *)(DAT_0069ec20 + *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) * 0xe78 + *(unsigned char *)(DAT_006adb22 + _f.local_40 * 0xae) * 4) & 4) != 0 && *(unsigned char *)(DAT_006adb8a + _f.local_40 * 0xae) == 0x64 && *(char *)(DAT_006adb8b + _f.local_40 * 0xae) == 0x64) {
            *(char *)(DAT_006adb8b + _f.local_40 * 0xae) = 0x63;
            _f.local_8 = (unsigned int)*(int *)(DAT_006adb24 + _f.local_40 * 0xae) / *(unsigned char *)(DAT_006adb28 + _f.local_40 * 0xae) * *(unsigned char *)(DAT_006adb29 + _f.local_40 * 0xae);
            FUN_004de2e0(_f.local_2c, 0, 0xa, _f.local_40, _f.local_8, -1);
            FUN_00475390(_f.local_2c, 7, _f.local_8);
          }
        }
      }
      if (*(unsigned char *)(DAT_006adb8a + _f.local_40 * 0xae) != 0x64 && --(*(char *)(DAT_006adb8b + _f.local_40 * 0xae)) <= 0 && (*(char *)(DAT_006adb8a + _f.local_40 * 0xae) = 0, _f.local_44 = *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae), *(unsigned char *)(DAT_0069eb3b + _f.local_44 * 0xe78) == 0) && _f.local_44 < 0xe) {
        for (_f.local_70 = 0; _f.local_70 < 3; _f.local_70++) {
          _f.local_14 = FUN_004417d0(_f.local_44, _f.local_70);
          if (_f.local_14 != 0) {
            _f.local_6c = 0xa - *(char *)(DAT_006adb2c + (_f.local_14 - 1) * 0xae);
          }
          else {
            _f.local_6c = 0;
          }
          *(char *)(_f.local_80 + _f.local_70 * 6) = (char)_f.local_14;
          *(int *)(_f.local_84 + _f.local_70 * 6) = _f.local_6c;
        }
        qsort((int)_f.local_84, 3, 6, (int)DAT_00511610);
        for (_f.local_70 = 0; _f.local_70 < 3; _f.local_70++) {
          if (*(int *)(_f.local_84 + _f.local_70 * 6) != 0) {
            *(char *)(DAT_006adb22 + (*(unsigned char *)(_f.local_80 + _f.local_70 * 6) - 1) * 0xae) = (char)_f.local_70;
          }
        }
      }
    }
    if (*(char *)(DAT_006adb7f + _f.local_40 * 0xae) == 0) {
      *(char *)(DAT_006adb36 + _f.local_40 * 0xae) = 4;
    }
    else {
      if (*(char *)(DAT_006adb7f + _f.local_40 * 0xae) == 1) {
        *(char *)(DAT_006adb36 + _f.local_40 * 0xae) = *(char *)(DAT_006adb36 + _f.local_40 * 0xae) + 2;
      }
      else {
        if (*(char *)(DAT_006adb7f + _f.local_40 * 0xae) == 2) {
          (*(char *)(DAT_006adb36 + _f.local_40 * 0xae))++;
        }
        else {
          if (*(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) != 0) {
            (*(char *)(DAT_006adb36 + _f.local_40 * 0xae))++;
          }
          else {
            if (*(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) != 0 && *(unsigned char *)(DAT_006adb7e + _f.local_40 * 0xae) == *(unsigned short *)(DAT_006adb5a + _f.local_40 * 0xae)) {
              *(char *)(DAT_006adb36 + _f.local_40 * 0xae) = 4;
            }
            else {
              for (_f.local_2c = 0; _f.local_2c < 0x1e; _f.local_2c++) {
                if (*(short *)(DAT_006b1ca2 + _f.local_2c * 0x1a) == _f.local_40) {
                  switch (*(short *)(DAT_006b1cb2 + _f.local_2c * 0x1a)) {
                  case 1:
                    if (*(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) == 0xff) {
                      (*(char *)(DAT_006adb36 + _f.local_40 * 0xae))--;
                    }
                    break;
                  case 0:
                    break;
                  case 2:
                    *(char *)(DAT_006adb36 + _f.local_40 * 0xae) = *(char *)(DAT_006adb36 + _f.local_40 * 0xae) - 2;
                    break;
                  }
                  break;
                }
              }
            }
          }
        }
      }
    }
    if (*(char *)(DAT_006adb36 + _f.local_40 * 0xae) < 0 || *(char *)(DAT_006adb36 + _f.local_40 * 0xae) > 0x80) {
      *(char *)(DAT_006adb36 + _f.local_40 * 0xae) = 0;
    }
    if (*(char *)(DAT_006adb36 + _f.local_40 * 0xae) > 4) {
      *(char *)(DAT_006adb36 + _f.local_40 * 0xae) = 4;
    }
  }
  for (_f.local_40 = 0; _f.local_40 < 0x4e; _f.local_40++) {
    if (*(unsigned char *)(DAT_006adb50 + _f.local_40 * 0xae) != 0 && *(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae) < 0xe && *(unsigned char *)(DAT_006adb5c + (DAT_0069eb24 - _f.local_40) + _f.local_40 * 0xaf) != 0xff) {
      FUN_00475390(*(unsigned char *)(DAT_006adb21 + _f.local_40 * 0xae), 0x1e, (unsigned int)*(int *)(DAT_006adb24 + _f.local_40 * 0xae) / DAT_0069cf0c);
    }
  }
  for (_f.local_40 = 0; _f.local_40 < 0xd; _f.local_40++) {
    if (*(unsigned char *)(_f.local_28 + _f.local_40) != 0 && ((*(short *)(DAT_0069f2aa + _f.local_40 * 0xe78))++, *(unsigned char *)(DAT_0069eb3b + _f.local_40 * 0xe78) == 0)) {
      for (_f.local_48 = 0; _f.local_48 < 3; _f.local_48++) {
        for (_f.local_4c = 0; _f.local_4c < 0x13; _f.local_4c++) {
          if (FUN_005115b0(_f.local_40, _f.local_48, _f.local_4c) != 0) {
            *(short *)(DAT_006b47ae + _f.local_40 * 0x1b0 + _f.local_4c * 2 + _f.local_48 * 0x90) = rand() * 0xa / 0x7fff + 0x4b;
          }
        }
      }
    }
  }
  DAT_0069eb24 = _f.local_10;
  *(struct block_148 *)DAT_006ac440 = *(struct block_148 *)(DAT_006b65f0 + *(short *)(DAT_0069cf0e + DAT_0069eb24 * 2) * 0x94);
  for (_f.local_44 = 0; _f.local_44 < 0xe; _f.local_44++) {
    if (*(unsigned char *)(DAT_0069eb3b + _f.local_44 * 0xe78) != 2 && (_f.local_2c = FUN_004417d0(_f.local_44, 2)) > 0 && *(char *)(DAT_006adb8b + _f.local_2c * 0xae) == 0) {
      _f.local_2c--;
      for (_f.local_48 = 0; _f.local_48 < 2; _f.local_48++) {
        _f.local_14 = FUN_004417d0(_f.local_44, _f.local_48);
        if (_f.local_14 != 0 && (_f.local_14--, *(char *)(DAT_006adb8b + _f.local_14 * 0xae) != 0)) {
          *(char *)(DAT_006adb22 + _f.local_2c * 0xae) = *(char *)(DAT_006adb22 + _f.local_14 * 0xae);
          *(char *)(DAT_006adb22 + _f.local_14 * 0xae) = 2;
          break;
        }
      }
    }
  }
  for (_f.local_44 = 0; _f.local_44 < 0xd; _f.local_44++) {
    if (*(unsigned char *)(DAT_0069f2a6 + _f.local_44 * 0xe78) < 5) {
      for (_f.local_2c = 0; _f.local_2c < 4; _f.local_2c++) {
        switch (_f.local_2c) {
        case 0:
          _f.local_50 = FUN_00441650(_f.local_44);
          if (_f.local_50 < 0xe && *(short *)(DAT_006b3d42 + _f.local_50 * 0x4c) < 3) {
            *(short *)(DAT_006b3d42 + _f.local_50 * 0x4c) = 3;
          }
          break;
        case 1:
          _f.local_50 = FUN_004416b0(_f.local_44);
          if (_f.local_50 < 0xe && *(short *)(DAT_006ac4f2 + _f.local_50 * 0x4c) < 3) {
            *(short *)(DAT_006ac4f2 + _f.local_50 * 0x4c) = 3;
          }
          break;
        case 2:
          _f.local_50 = FUN_00441710(_f.local_44);
          if (_f.local_50 < 0xe && *(short *)(DAT_006ad162 + _f.local_50 * 0x4c) < 3) {
            *(short *)(DAT_006ad162 + _f.local_50 * 0x4c) = 3;
          }
          break;
        case 3:
          _f.local_50 = FUN_00441770(_f.local_44);
          if (_f.local_50 < 0xe && *(short *)(DAT_0069d252 + _f.local_50 * 0x4e) < 3) {
            *(short *)(DAT_0069d252 + _f.local_50 * 0x4e) = 3;
          }
          break;
        }
      }
    }
  }
  if (FUN_004e5ae0() == 0) {
    FUN_004e59b0(0x36, 0, 0);
  }
}
