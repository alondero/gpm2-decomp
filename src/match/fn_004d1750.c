// MATCH: partial (masked 92.7%, 28 differ)
// Oracle function at virtual address 0x004d1750. Written by tools/match_decomp.py from the oracle's instructions.

extern short DAT_0069eb24;
extern char DAT_0069eb3b[];
extern char DAT_0069f050[];
extern char DAT_0069f16c[];
extern char DAT_0069f2a3[];
extern char DAT_00715f80[];
extern int FUN_00456dc0();
extern int FUN_004c9950();
extern int memset();
extern int rand();

void FUN_004d1750(void)
{
  int local_50_b;
  int local_7c_a;
  char local_78_b[36];
  int local_54_c;
  char local_4c_p[76];

  switch (DAT_0069eb24) {
  case 2:
  case 6:
  case 0xa:
  case 0xf:
    break;
  case 3:
  case 4:
  case 5:
  case 7:
  case 8:
  case 9:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
    return;
  }
  memset((int)local_78_b, 0, 0x24);
  memset((int)local_4c_p, 0, 0x4c);
  for (local_7c_a = 0; local_7c_a < 0xd; local_7c_a++) {
    if (*(unsigned char *)(DAT_0069eb3b + local_7c_a * 0xe78) == 1) {
      for (local_50_b = 0; local_50_b < 9; local_50_b++) {
        if (*(unsigned char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78) > *(int *)(local_78_b + local_50_b * 4)) {
          *(int *)(local_78_b + local_50_b * 4) = *(unsigned char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78);
        }
      }
      for (local_50_b = 0; local_50_b < 0x13; local_50_b++) {
        local_54_c = FUN_004c9950(local_7c_a, local_50_b);
        if (*(unsigned char *)(DAT_0069f16c + (local_50_b << 4) + local_7c_a * 0xe78 + local_54_c) != local_54_c) {
          *(int *)(local_4c_p + local_50_b * 4) = local_54_c;
        }
      }
    }
  }
  for (local_7c_a = 0; local_7c_a < 0xd; local_7c_a++) {
    if (*(unsigned char *)(DAT_0069eb3b + local_7c_a * 0xe78) == 0) {
      for (local_50_b = 0; local_50_b < 9; local_50_b++) {
        if (*(unsigned char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78) <= 0x5a && (*(unsigned char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78) + 0x14 < *(int *)(local_78_b + local_50_b * 4) || (*(unsigned char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78) >= 0x50 && *(int *)(local_78_b + local_50_b * 4) >= 0x50))) {
          *(char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78) = *(unsigned char *)(DAT_0069f050 + local_50_b + local_7c_a * 0xe78) + 0xa;
        }
      }
      if (rand() * 3 / 0x7fff + 3 > *(unsigned char *)(DAT_0069f2a3 + local_7c_a * 0xe78)) {
        for (local_50_b = 0; local_50_b < 0x13; local_50_b++) {
          if (*(int *)(local_4c_p + local_50_b * 4) != 0) {
            local_54_c = FUN_004c9950(local_7c_a, local_50_b);
            if (*(unsigned char *)(DAT_0069f16c + (local_50_b << 4) + local_7c_a * 0xe78 + local_54_c) == local_54_c) {
              *(char *)(DAT_0069f16c + local_54_c + local_7c_a * 0xe78 + local_50_b * 0x10 + 1) = *(unsigned char *)(DAT_00715f80 + local_50_b) - 1;
              FUN_00456dc0(local_7c_a, 0, local_50_b, *(unsigned char *)(DAT_0069f16c + local_54_c + local_7c_a * 0xe78 + local_50_b * 0x10 + 1), 1);
              FUN_00456dc0(local_7c_a, 1, local_50_b, *(unsigned char *)(DAT_0069f16c + local_54_c + local_7c_a * 0xe78 + local_50_b * 0x10 + 1), 1);
              FUN_00456dc0(local_7c_a, 2, local_50_b, *(unsigned char *)(DAT_0069f16c + local_54_c + local_7c_a * 0xe78 + local_50_b * 0x10 + 1), 1);
            }
          }
        }
      }
    }
  }
}
