// MATCH: partial (masked 99.1%, 6 differ)
// Oracle function at virtual address 0x005197b0. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_00638ba8;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_0065125a[];
extern char DAT_00651258[];
extern char DAT_0065125c[];
extern short DAT_0066d252;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_006b1ca0[];
extern short DAT_006b1fac;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c200[];
extern char DAT_0071c208[];
extern char DAT_0071c22c[];
extern int FUN_004039a0();
extern int FUN_00403d00();
extern int FUN_00407d40();
extern int FUN_004087b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_005197b0(void)
{
  int local_26c_j;
  int local_268_k;
  int local_264_k;
  int local_260;
  int local_25c_j;
  int local_258_k;
  int local_254;
  int local_250_k;
  int local_24c_j;
  int local_248;
  int local_244_k;
  char local_240_k[4];
  int local_23c_j;
  int local_238_k;
  int local_234_k;
  int local_230_k;
  char local_22c_j[4];
  char local_228_k[152];
  int local_190_k;
  int local_18c_j;
  char local_188[4];
  char local_184_k[152];
  int local_ec_b;
  int local_e8_g;
  int local_e4_h;
  int local_e0_h;
  int local_dc_f;
  int local_d8_h;
  char local_d4_h[52];
  int local_a0_h;
  char local_9c_p[152];
  int local_4_l;

  local_190_k = 0;
  for (local_234_k = 0; local_234_k < 0x27; local_234_k++) {
    *(int *)(local_22c_j + local_234_k * 4) = local_234_k;
    if (!(*(unsigned char *)(local_234_k * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(local_234_k * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0)) {
      *(int *)(local_188 + local_234_k * 4) = -3;
      *(int *)((char *)&local_a0_h + local_234_k * 4) = -3;
    }
    else {
      local_190_k++;
      *(int *)(local_188 + local_234_k * 4) = *(short *)(DAT_00651258 + local_234_k * 0xe) * 0x1770 + *(short *)(DAT_0065125c + local_234_k * 0xe) / 0x64 + *(short *)(DAT_00651256 + local_234_k * 0xe) * 0x57e40 + *(short *)(DAT_0065125a + local_234_k * 0xe) * 0x64;
      *(int *)((char *)&local_a0_h + local_234_k * 4) = *(short *)(DAT_00651254 + local_234_k * 0xe);
    }
  }
  for (local_234_k = 0; local_234_k < 0x26; local_234_k++) {
    for (local_23c_j = 0; local_23c_j < 0x26; local_23c_j++) {
      if (*(int *)(local_9c_p + local_23c_j * 4) > *(int *)((char *)&local_a0_h + local_23c_j * 4)) {
        local_230_k = *(int *)(local_184_k + local_23c_j * 4);
        *(int *)(local_184_k + local_23c_j * 4) = *(int *)(local_188 + local_23c_j * 4);
        *(int *)(local_188 + local_23c_j * 4) = local_230_k;
        local_e8_g = *(int *)(local_9c_p + local_23c_j * 4);
        *(int *)(local_9c_p + local_23c_j * 4) = *(int *)((char *)&local_a0_h + local_23c_j * 4);
        *(int *)((char *)&local_a0_h + local_23c_j * 4) = local_e8_g;
        local_e8_g = *(int *)(local_228_k + local_23c_j * 4);
        *(int *)(local_228_k + local_23c_j * 4) = *(int *)(local_22c_j + local_23c_j * 4);
        *(int *)(local_22c_j + local_23c_j * 4) = local_e8_g;
        continue;
      }
      if (*(int *)(local_9c_p + local_23c_j * 4) == *(int *)((char *)&local_a0_h + local_23c_j * 4) && *(int *)(local_184_k + local_23c_j * 4) < *(int *)(local_188 + local_23c_j * 4)) {
        local_230_k = *(int *)(local_184_k + local_23c_j * 4);
        *(int *)(local_184_k + local_23c_j * 4) = *(int *)(local_188 + local_23c_j * 4);
        *(int *)(local_188 + local_23c_j * 4) = local_230_k;
        local_e8_g = *(int *)(local_9c_p + local_23c_j * 4);
        *(int *)(local_9c_p + local_23c_j * 4) = *(int *)((char *)&local_a0_h + local_23c_j * 4);
        *(int *)((char *)&local_a0_h + local_23c_j * 4) = local_e8_g;
        local_e8_g = *(int *)(local_228_k + local_23c_j * 4);
        *(int *)(local_228_k + local_23c_j * 4) = *(int *)(local_22c_j + local_23c_j * 4);
        *(int *)(local_22c_j + local_23c_j * 4) = local_e8_g;
        continue;
      }
    }
  }
  DAT_006dd4f8 = 0xa;
  LoadStringA(DAT_006f7348, 0x2322, (int)DAT_006dace0, 0xff);
  local_244_k = (int)DAT_006dace0;
  FUN_00403d00(local_244_k, 0x140, 0x3f, 9);
  DAT_006dd4f8 = 0xe0;
  LoadStringA(DAT_006f7348, 0x2322, (int)DAT_006dace0, 0xff);
  local_248 = (int)DAT_006dace0;
  FUN_00403d00(local_248, 0x140, 0x3d, 9);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348, 0x1b99, (int)DAT_006dace0, 0xff);
  local_24c_j = (int)DAT_006dace0;
  FUN_004039a0(local_24c_j, 7, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b99, (int)DAT_006dace0, 0xff);
  local_250_k = (int)DAT_006dace0;
  FUN_004039a0(local_250_k, 0x145, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b9a, (int)DAT_006dace0, 0xff);
  local_254 = (int)DAT_006dace0;
  FUN_004039a0(local_254, 0x8e, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b9a, (int)DAT_006dace0, 0xff);
  local_258_k = (int)DAT_006dace0;
  FUN_004039a0(local_258_k, 0x1cc, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b9b, (int)DAT_006dace0, 0xff);
  local_25c_j = (int)DAT_006dace0;
  FUN_004039a0(local_25c_j, 0xe4, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b9b, (int)DAT_006dace0, 0xff);
  local_260 = (int)DAT_006dace0;
  FUN_004039a0(local_260, 0x223, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b9c, (int)DAT_006dace0, 0xff);
  local_264_k = (int)DAT_006dace0;
  FUN_004039a0(local_264_k, 0x125, 0x88, 0);
  LoadStringA(DAT_006f7348, 0x1b9c, (int)DAT_006dace0, 0xff);
  local_268_k = (int)DAT_006dace0;
  FUN_004039a0(local_268_k, 0x263, 0x88, 0);
  if (DAT_0067db2b == 0) {
    local_190_k = DAT_006b1fac;
    for (local_234_k = 0; local_234_k < local_190_k; local_234_k++) {
      *(int *)(local_22c_j + local_234_k * 4) = *(short *)(DAT_006b1ca0 + local_234_k * 0x1a);
    }
  }
  DAT_006dd4f8 = 0xb;
  for (local_234_k = 0; local_234_k < local_190_k; local_234_k++) {
    if (local_234_k >= 0xd) {
      local_ec_b = 0x145;
    }
    else {
      local_ec_b = 7;
    }
    if (local_234_k >= 0xd) {
      local_26c_j = local_234_k - 0xd << 4;
    }
    else {
      local_26c_j = local_234_k << 4;
    }
    local_18c_j = local_26c_j + 0x98;
    local_238_k = *(int *)(local_22c_j + local_234_k * 4);
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_0069eb3b + *(short *)(DAT_00651252 + local_238_k * 0xe) * 0xe78) == 1) {
      DAT_006dd4f8 = 0xdc;
    }
    sprintf((int)local_d4_h, (int)DAT_0071c200, local_234_k + 1);
    FUN_004039a0((int)local_d4_h, local_ec_b, local_18c_j, 0);
    FUN_004039a0(FUN_004087b0(*(short *)(DAT_00651250 + local_238_k * 0xe)), local_ec_b + 0x16, local_18c_j, 0);
    FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)(DAT_00651252 + local_238_k * 0xe) * 0xe78) * 0x14), local_ec_b + 0x87, local_18c_j, 0);
    if (local_234_k == 0) {
      sprintf((int)local_d4_h, (int)DAT_0071c208, *(short *)(DAT_00651256 + local_238_k * 0xe), *(short *)(DAT_00651258 + local_238_k * 0xe), *(short *)(DAT_0065125a + local_238_k * 0xe), *(short *)(DAT_0065125c + local_238_k * 0xe));
      local_d8_h = *(short *)(DAT_0065125a + local_238_k * 0xe) * 0x64 + *(short *)(DAT_00651258 + local_238_k * 0xe) * 0x1770 + *(short *)(DAT_00651256 + local_238_k * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + local_238_k * 0xe) / 0x64;
    }
    else {
      if (*(int *)((char *)&local_a0_h + local_234_k * 4) != local_a0_h) {
        local_e8_g = *(int *)((char *)&local_a0_h + local_234_k * 4) - local_a0_h;
        LoadStringA(DAT_006f7348, 0x12e0, (int)DAT_006dace0, 0xff);
        *(int *)(((char *)&local_26c_j - 4)) = (int)DAT_006dace0;
        sprintf((int)local_d4_h, *(int *)(((char *)&local_26c_j - 4)), local_e8_g);
      }
      else {
        local_4_l = *(int *)(local_188 + local_234_k * 4);
        local_4_l -= local_d8_h;
        local_230_k = local_4_l / 0x57e40;
        local_e8_g = local_230_k;
        local_4_l -= local_230_k * 0x57e40;
        local_230_k = local_4_l / 0x1770;
        local_dc_f = local_230_k;
        local_4_l -= local_230_k * 0x1770;
        local_230_k = local_4_l / 0x64;
        local_e0_h = local_230_k;
        local_4_l -= local_230_k * 0x64;
        local_e4_h = local_4_l;
        sprintf((int)local_d4_h, "+%d:%.2d:%.2d", local_dc_f, local_e0_h, local_e4_h);
      }
    }
    FUN_004039a0((int)local_d4_h, local_ec_b + 0xdf, local_18c_j, 0);
    local_e8_g = *(short *)(DAT_00651254 + local_238_k * 0xe);
    if (DAT_0066dc37 == 5 && DAT_0066d252 < local_e8_g) {
      local_e8_g = DAT_0066d252;
    }
    if (DAT_0066dc37 == 5 && local_e8_g != 0) {
      local_e8_g--;
    }
    sprintf((int)local_d4_h, (int)DAT_0071c22c, local_e8_g);
    FUN_004039a0((int)local_d4_h, local_ec_b + 0x12e - FUN_00407d40((int)local_d4_h, 0), local_18c_j, 0);
  }
}
