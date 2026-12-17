// MATCH: exact
// Oracle function at virtual address 0x00457ed0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7380;
extern int DAT_00714058;
extern int DAT_00714060;
extern int DAT_00714070;
extern int DAT_00714078;
extern int DAT_00714088;
extern int DAT_00720530;
extern int DAT_00720534;
extern int DAT_00720538;
extern int DAT_0072053c;
extern int DAT_00720540;
extern int DAT_00720584;
extern int DAT_00720590;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_0044d6a0();
int FUN_0049d850();
int _ftol();
int cos();
int sin();
int sprintf();

int FUN_00457ed0()
{
  unsigned char local_pad[132];

  _asm mov dword ptr [ebp - 0xc], 1
  _asm mov dword ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm lea eax, [ebp - 0xc]
  _asm push eax
  _asm call dword ptr DAT_00720530
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm mov dword ptr [ebp - 0x50], eax
  _asm push 0xffffff
  _asm push 2
  _asm push 0
  _asm call dword ptr DAT_00720538
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm mov dword ptr [ebp - 0x18], eax
  _asm cmp dword ptr [ebp + 8], 1
  _asm jne L00457f4e
  _asm mov dword ptr [ebp - 0x14], 0x1ec
  _asm mov dword ptr [ebp - 0x10], 0x5e
  _asm mov dword ptr [ebp - 0x44], 0x232
  _asm jmp L00457f87
L00457f4e:
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L00457f72
  _asm mov dword ptr [ebp - 0x14], 0xc5
  _asm mov dword ptr [ebp - 0x10], 0xf2
  _asm mov dword ptr [ebp - 0x44], 0x179
  _asm jmp L00457f87
L00457f72:
  _asm mov dword ptr [ebp - 0x14], 0x1ee
  _asm mov dword ptr [ebp - 0x10], 0x58
  _asm mov dword ptr [ebp - 0x44], 0x234
L00457f87:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L00457fea
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L00457fd0
  _asm push 0x41
  _asm push 0x41
  _asm push 0xb2
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm push 0x41
  _asm push 0x41
  _asm push 0xb2
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm jmp L00457fea
L00457fd0:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm push 0x89
  _asm push 0x1a
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
L00457fea:
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4796]
  _asm mov dword ptr [ebp - 0x78], eax
  _asm fild dword ptr [ebp - 0x78]
  _asm fmul qword ptr DAT_00714058
  _asm fdiv qword ptr DAT_00714060
  _asm fstp qword ptr [ebp - 0x4c]
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call cos
  _asm add esp, 8
  _asm fst qword ptr [ebp - 0x4c]
  _asm fmul qword ptr DAT_00714070
  _asm fstp qword ptr [ebp - 0x4c]
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4796]
  _asm mov dword ptr [ebp - 0x7c], eax
  _asm fild dword ptr [ebp - 0x7c]
  _asm fmul qword ptr DAT_00714058
  _asm fdiv qword ptr DAT_00714060
  _asm fstp qword ptr [ebp - 0x58]
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm push eax
  _asm call sin
  _asm add esp, 8
  _asm fchs
  _asm fst qword ptr [ebp - 0x58]
  _asm fmul qword ptr DAT_00714070
  _asm fcom qword ptr DAT_00714078
  _asm fstp qword ptr [ebp - 0x58]
  _asm fnstsw ax
  _asm test ah, 0x40
  _asm je L004580b1
  _asm mov dword ptr [ebp - 0x58], 0
  _asm mov dword ptr [ebp - 0x54], 0xbff00000
L004580b1:
  _asm fld qword ptr [ebp - 0x4c]
  _asm fcomp qword ptr DAT_00714088
  _asm fnstsw ax
  _asm test ah, 0x41
  _asm je L004580d3
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm mov dword ptr [ebp - 0x48], 0xbff00000
L004580d3:
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4796]
  _asm test eax, eax
  _asm je L00458151
  _asm fld qword ptr [ebp - 0x58]
  _asm call _ftol
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm add ecx, eax
  _asm push ecx
  _asm fld qword ptr [ebp - 0x4c]
  _asm call _ftol
  _asm mov ecx, dword ptr [ebp - 0x14]
  _asm add ecx, eax
  _asm push ecx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm sub eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm sub eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720534
  _asm jmp L0045817e
L00458151:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_0072053c
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720540
L0045817e:
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4798]
  _asm mov dword ptr [ebp - 0x80], eax
  _asm fild dword ptr [ebp - 0x80]
  _asm fmul qword ptr DAT_00714058
  _asm fdiv qword ptr DAT_00714060
  _asm fstp qword ptr [ebp - 0x4c]
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call cos
  _asm add esp, 8
  _asm fst qword ptr [ebp - 0x4c]
  _asm fmul qword ptr DAT_00714070
  _asm fstp qword ptr [ebp - 0x4c]
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4798]
  _asm mov dword ptr [ebp - 0x84], eax
  _asm fild dword ptr [ebp - 0x84]
  _asm fmul qword ptr DAT_00714058
  _asm fdiv qword ptr DAT_00714060
  _asm fstp qword ptr [ebp - 0x58]
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm push eax
  _asm call sin
  _asm add esp, 8
  _asm fchs
  _asm fst qword ptr [ebp - 0x58]
  _asm fmul qword ptr DAT_00714070
  _asm fstp qword ptr [ebp - 0x58]
  _asm fld qword ptr [ebp - 0x4c]
  _asm fcomp qword ptr DAT_00714088
  _asm fnstsw ax
  _asm test ah, 0x41
  _asm je L0045824e
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm mov dword ptr [ebp - 0x48], 0xbff00000
L0045824e:
  _asm fld qword ptr [ebp - 0x58]
  _asm fcomp qword ptr DAT_00714078
  _asm fnstsw ax
  _asm test ah, 0x40
  _asm je L00458270
  _asm mov dword ptr [ebp - 0x58], 0
  _asm mov dword ptr [ebp - 0x54], 0xbff00000
L00458270:
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4798]
  _asm test eax, eax
  _asm je L004582ee
  _asm fld qword ptr [ebp - 0x58]
  _asm call _ftol
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm add ecx, eax
  _asm push ecx
  _asm fld qword ptr [ebp - 0x4c]
  _asm call _ftol
  _asm mov ecx, dword ptr [ebp - 0x44]
  _asm add ecx, eax
  _asm push ecx
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm sub eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm sub eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720534
  _asm jmp L0045831b
L004582ee:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_0072053c
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm add eax, 0x3c
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720540
L0045831b:
  _asm mov dword ptr [ebp - 0x58], 0
  _asm mov dword ptr [ebp - 0x54], 0x4056c000
  _asm cmp dword ptr [ebp + 8], 1
  _asm jne L00458346
  _asm mov dword ptr [ebp - 0x58], 0
  _asm mov dword ptr [ebp - 0x54], 0x405b0000
  _asm jmp L00458378
L00458346:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a1a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x64], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm push eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L00458378:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a1b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x68], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4796]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L00458463
  _asm mov dword ptr [ebp - 0x5c], 0x96
  _asm mov dword ptr [ebp - 0x60], 0x147
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26b4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x6c], 0x6dace0
  _asm push 0
  _asm push 0xb7
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26b5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x70], 0x6dace0
  _asm push 0
  _asm push 0xb7
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004584fc
L00458463:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm fld qword ptr [ebp - 0x58]
  _asm call _ftol
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a1c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x74], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c994
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr DAT_0069c998
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b4798]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm fld qword ptr [ebp - 0x58]
  _asm call _ftol
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004584fc:
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm push eax
  _asm call dword ptr DAT_00720584
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7380
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm push eax
  _asm call dword ptr DAT_00720584
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0045858d
  _asm cmp dword ptr [ebp + 8], 4
  _asm jne L00458573
  _asm push 0x46
  _asm push 0x41
  _asm push 0xb2
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm push 0x46
  _asm push 0x41
  _asm push 0xb2
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L0045858d
L00458573:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm push 0x89
  _asm push 0x1a
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0045858d:
  ;
}
