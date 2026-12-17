// MATCH: exact
// Oracle function at virtual address 0x004134c0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00716120;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_00403830();
int FUN_004039a0();
int FUN_004087b0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_00414540();
int FUN_00414700();
int FUN_00429f90();
int FUN_0042ace0();
int FUN_004417d0();
int sprintf();

int FUN_004134c0()
{
  unsigned char local_pad[440];

  _asm mov dword ptr [ebp - 4], 0
  _asm push 0
  _asm mov eax, dword ptr DAT_006e8b04
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x114], eax
  _asm push 1
  _asm mov eax, dword ptr DAT_006e8b04
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x118], eax
  _asm push 2
  _asm mov eax, dword ptr DAT_006e8b04
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x120], eax
  _asm mov byte ptr [ebp - 0x108], 0
  _asm mov dword ptr [ebp - 0x110], 0
  _asm cmp dword ptr [ebp - 0x120], 0
  _asm jg L0041353d
  _asm mov byte ptr [ebp - 0x108], 1
L0041353d:
  _asm push 6
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm call FUN_00429f90
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x131
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x12c], 0x6dace0
  _asm push 6
  _asm push 0x1a
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x132
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x130], 0x6dace0
  _asm push 6
  _asm push 0x1a
  _asm push 0xdf
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x133
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x134], 0x6dace0
  _asm push 6
  _asm push 0x19
  _asm push 0x1b4
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0041360f
L0041360c:
  _asm inc dword ptr [ebp - 4]
L0041360f:
  _asm cmp dword ptr [ebp - 4], 3
  _asm jge L0041453b
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm mov dword ptr [ebp - 0x128], eax
  _asm mov dword ptr [ebp - 0x124], 0xa
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 0x1b8], eax
  _asm jmp L00413678
L0041363d:
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm mov dword ptr [ebp - 0x128], eax
  _asm mov dword ptr [ebp - 0x124], 0xdf
  _asm jmp L00413697
L00413658:
  _asm mov eax, dword ptr [ebp - 0x120]
  _asm mov dword ptr [ebp - 0x128], eax
  _asm mov dword ptr [ebp - 0x124], 0x1b4
  _asm jmp L00413697
  _asm jmp L00413697
L00413678:
  _asm cmp dword ptr [ebp - 0x1b8], 1
  _asm je L0041363d
  _asm cmp dword ptr [ebp - 0x1b8], 2
  _asm je L00413658
  _asm jmp L00413697
L00413697:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18e4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x138], 0x6dace0
  _asm push 6
  _asm push 0xbb
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18e5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x13c], 0x6dace0
  _asm push 0
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18e6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x140], 0x6dace0
  _asm push 0
  _asm push 0x4b
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x140]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18e7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x144], 0x6dace0
  _asm push 0
  _asm push 0x5a
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x144]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18e8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x148], 0x6dace0
  _asm push 0
  _asm push 0x69
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x148]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18e9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x14c], 0x6dace0
  _asm push 0
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ea
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x150], 0x6dace0
  _asm push 0
  _asm push 0x87
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x150]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18eb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x154], 0x6dace0
  _asm push 0
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x154]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ec
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x158], 0x6dace0
  _asm push 0
  _asm push 0xa5
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x158]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ed
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x15c], 0x6dace0
  _asm push 6
  _asm push 0x12e
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x15c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ee
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x160], 0x6dace0
  _asm push 0
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x160]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x164], 0x6dace0
  _asm push 0
  _asm push 0x14f
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x164]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x168], 0x6dace0
  _asm push 0
  _asm push 0x15e
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x168]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x16c], 0x6dace0
  _asm push 0
  _asm push 0x16d
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x16c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2780
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x170], 0x6dace0
  _asm movsx eax, word ptr DAT_00716120
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x170]
  _asm push eax
  _asm lea eax, [ebp - 0x100]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 4]
  _asm add eax, 4
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm add eax, 3
  _asm mov dword ptr [ebp - 0x10c], eax
  _asm push 0
  _asm push 0x183
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm lea eax, [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e8b04
  _asm push eax
  _asm call FUN_00414700
  _asm add esp, 0xc
  _asm cmp dword ptr [ebp - 0x128], 0
  _asm jge L00413b2c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x174], 0x6dace0
  _asm push 6
  _asm push 0x2d
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x174]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00414536
L00413b2c:
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x178], 0x6dace0
  _asm push 0
  _asm push 0xcd
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x178]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x17c], 0x6dace0
  _asm push 0
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x180], 0x6dace0
  _asm push 0
  _asm push 0xeb
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x184], 0x6dace0
  _asm push 0
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x188], 0x6dace0
  _asm push 0
  _asm push 0x109
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x18c], 0x6dace0
  _asm push 0
  _asm push 0x118
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18f9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x190], 0x6dace0
  _asm push 0
  _asm push 0xcd
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x69
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x190]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18fa
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x194], 0x6dace0
  _asm push 0
  _asm push 0xdc
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x69
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x194]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18fb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x198], 0x6dace0
  _asm push 0
  _asm push 0xeb
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x69
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x198]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18fc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x19c], 0x6dace0
  _asm push 0
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x69
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x19c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18fd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a0], 0x6dace0
  _asm push 0
  _asm push 0x109
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x69
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x18fe
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a4], 0x6dace0
  _asm push 0
  _asm push 0x118
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x69
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x124], 8
  _asm mov dword ptr [ebp - 0x104], 0
  _asm jmp L00413e79
L00413e73:
  _asm inc dword ptr [ebp - 0x104]
L00413e79:
  _asm cmp dword ptr [ebp - 0x104], 6
  _asm jge L00413fd4
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x104]
  _asm movsx eax, byte ptr [eax + ecx + 0x6adb2b]
  _asm cmp eax, 4
  _asm jle L00413ed5
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x104]
  _asm mov byte ptr [eax + ecx + 0x6adb2b], 4
L00413ed5:
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm add eax, 6
  _asm mov ecx, dword ptr [ebp - 0x128]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, edx
  _asm movsx eax, byte ptr [eax + ecx + 0x6adb2b]
  _asm cmp eax, 4
  _asm jle L00413f2a
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm add eax, 6
  _asm mov ecx, dword ptr [ebp - 0x128]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, edx
  _asm mov byte ptr [eax + ecx + 0x6adb2b], 4
L00413f2a:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0xcd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x12
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x104]
  _asm movsx eax, byte ptr [eax + ecx + 0x6adb2b]
  _asm mov eax, dword ptr [eax*4 + 0x715fc0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0xcd
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x76
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm add eax, 6
  _asm mov ecx, dword ptr [ebp - 0x128]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, edx
  _asm movsx eax, byte ptr [eax + ecx + 0x6adb2b]
  _asm mov eax, dword ptr [eax*4 + 0x715fc0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00413e73
L00413fd4:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm sub dword ptr [ebp - 0x124], 8
  _asm push 5
  _asm push 0x2d
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0x3a
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x1e
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb2a]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb8b]
  _asm test eax, eax
  _asm je L00414111
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb8a]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004140cf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x235e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a8], 0x6dace0
  _asm push 3
  _asm push 0x3a
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x32
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00414111
L004140cf:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23b3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1ac], 0x6dace0
  _asm push 3
  _asm push 0x3a
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x32
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1ac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00414111:
  _asm push 3
  _asm push 0x49
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x5f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb40]
  _asm and eax, 0xffff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0x58
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x5f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb42]
  _asm and eax, 0xffff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0x67
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x5f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb44]
  _asm and eax, 0xffff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0x76
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x5f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb46]
  _asm and eax, 0xffff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0x85
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x5f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb48]
  _asm and eax, 0xffff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0x94
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x5f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb4a]
  _asm and eax, 0xffff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 3
  _asm push 0xa3
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x82
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb84]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm push 0
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x78
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm push eax
  _asm call FUN_0042ace0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb24]
  _asm add eax, dword ptr [ebp - 0x110]
  _asm mov dword ptr [ebp - 0x110], eax
  _asm push 0
  _asm push 0x14f
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x78
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x11c], eax
  _asm push 0
  _asm push 0x14f
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm push eax
  _asm push 0x715cf0
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x11c], eax
  _asm push 0
  _asm push 0x14f
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb28]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm cmp dword ptr [eax + 0x6adb38], 0
  _asm je L004143de
  _asm push 0
  _asm push 0x15e
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x78
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb38]
  _asm push eax
  _asm call FUN_00403830
  _asm add esp, 0x10
  _asm jmp L00414423
L004143de:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b0], 0x6dace0
  _asm push 0
  _asm push 0x15e
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x78
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00414423:
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm cmp dword ptr [eax + 0x6adb3c], 0
  _asm je L0041447f
  _asm push 0
  _asm push 0x16d
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x78
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb3c]
  _asm push eax
  _asm call FUN_00403830
  _asm add esp, 0x10
  _asm jmp L004144c4
L0041447f:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2672
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b4], 0x6dace0
  _asm push 0
  _asm push 0x16d
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x78
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004144c4:
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm push eax
  _asm call FUN_00414540
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_00713cf0
  _asm push eax
  _asm push 0x40
  _asm push 0x40
  _asm push 0x2d
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x82
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm mov eax, dword ptr DAT_006f7344
  _asm push eax
  _asm push 0x20
  _asm push 0x40
  _asm push 0x73
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm add eax, 0x82
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb89]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
L00414536:
  _asm jmp L0041360c
L0041453b:
  ;
}
