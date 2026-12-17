// MATCH: exact
// Oracle function at virtual address 0x005053e0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0053e878;
extern int DAT_0053e87c;
extern int DAT_0053e880;
extern int DAT_0053e884;
extern int DAT_0053ecb8;
extern int DAT_0053ecc0;
extern int DAT_0053ecc4;
extern int DAT_0053ecc8;
extern int DAT_0053eccc;
extern int DAT_00541e80;
extern int DAT_00541e98;
extern int DAT_00541e9c;
extern int DAT_00542304;
extern int DAT_00542308;
extern int DAT_005423a8;
extern int DAT_005423b0;
extern int DAT_005423e8;
extern int DAT_005423ec;
extern int DAT_005423f0;
extern int DAT_005423f4;
extern int DAT_005423f8;
extern int DAT_005423fc;
extern int DAT_00542400;
extern int DAT_00542404;
extern int DAT_0057b3d0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071b9dc;
extern int DAT_0071b9fc;
extern int DAT_00720520;
extern int DAT_00720528;
extern int DAT_00720554;
extern int DAT_00720558;
extern int DAT_00720584;
extern int DAT_00720590;
extern int DAT_00720798;
extern int DAT_007207f4;
extern int DAT_00720800;
extern int DAT_00720804;
extern int DAT_0072087c;
extern int DAT_007208a0;
extern int DAT_007208ac;
extern int DAT_007208b8;
extern int DAT_007208bc;
extern int DAT_007208c0;
extern int DAT_007208d4;
extern int DAT_007208ec;
extern int DAT_007208f0;
extern int DAT_007208f4;
extern int DAT_007208f8;
int FUN_00503930();
int memcpy();
int sprintf();
int strcpy();
int strlen();

int __stdcall FUN_005053e0(int param_1,int param_2,int param_3,int param_4)
{
  unsigned char local_pad[100];

  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm jmp L005059b6
L005053f4:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm jmp L00505432
L005053ff:
  _asm mov eax, dword ptr DAT_00541e80
  _asm push eax
  _asm call dword ptr DAT_007208f8
  _asm mov eax, dword ptr DAT_00541e80
  _asm push eax
  _asm call dword ptr DAT_0072087c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_0072087c
  _asm xor eax, eax
  _asm jmp L00505a30
  _asm jmp L00505455
  _asm jmp L00505455
L00505432:
  _asm cmp dword ptr [ebp - 0x60], 0xd
  _asm je L005053ff
  _asm cmp dword ptr [ebp - 0x60], 0x1b
  _asm je L005053ff
  _asm cmp dword ptr [ebp - 0x60], 0x20
  _asm je L005053ff
  _asm jmp L00505455
L00505455:
  _asm jmp L00505a15
L0050545a:
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208c0
  _asm mov dword ptr [ebp - 0x38], eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp - 0x64], eax
  _asm jmp L0050548a
L0050547e:
  _asm xor eax, eax
  _asm jmp L00505a30
  _asm jmp L005054a3
L0050548a:
  _asm cmp dword ptr [ebp - 0x64], 0xa
  _asm jl L005054a3
  _asm cmp dword ptr [ebp - 0x64], 0x11
  _asm jle L0050547e
  _asm jmp L005054a3
L005054a3:
  _asm jmp L00505a15
L005054a8:
  _asm call dword ptr DAT_00720804
  _asm mov dword ptr DAT_0053ecc4, eax
  _asm push 0x5422b0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208b8
  _asm mov dword ptr DAT_00541e9c, eax
  _asm mov eax, dword ptr DAT_0071b9fc
  _asm push eax
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm mov eax, dword ptr DAT_0071b9dc
  _asm push eax
  _asm call dword ptr DAT_00720554
  _asm mov dword ptr DAT_005423a8, eax
  _asm mov eax, dword ptr DAT_005423a8
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm mov dword ptr DAT_0053eccc, eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm push 1
  _asm push 0x71ba48
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720520
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm mov dword ptr DAT_0053ecb8, eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm mov dword ptr DAT_00542308, eax
  _asm mov dword ptr DAT_005423e8, 0
  _asm mov dword ptr DAT_005423ec, 0
  _asm mov dword ptr DAT_005423f0, 0x190
  _asm mov dword ptr DAT_005423f4, 0xc8
  _asm push 0x10
  _asm push 0x5423e8
  _asm push 0x53e878
  _asm call memcpy
  _asm add esp, 0xc
  _asm push 0x410
  _asm push 0x5423e8
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm push eax
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720800
  _asm mov dword ptr DAT_00542304, eax
  _asm mov dword ptr DAT_0053e884, 0
  _asm mov eax, dword ptr DAT_00542308
  _asm lea eax, [eax + eax*2]
  _asm add dword ptr DAT_0053e884, eax
  _asm mov eax, dword ptr DAT_00542304
  _asm cdq
  _asm idiv dword ptr DAT_00542308
  _asm imul eax, dword ptr DAT_00542308
  _asm add dword ptr DAT_0053e884, eax
  _asm mov eax, dword ptr DAT_00542308
  _asm lea eax, [eax + eax*2]
  _asm add dword ptr DAT_0053e884, eax
  _asm mov eax, dword ptr DAT_00542404
  _asm sub eax, dword ptr DAT_005423fc
  _asm add dword ptr DAT_0053e884, eax
  _asm mov eax, dword ptr DAT_00542304
  _asm cmp dword ptr DAT_00542308, eax
  _asm jne L005056c1
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm push eax
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720520
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm mov dword ptr DAT_0053ecc0, eax
  _asm mov dword ptr DAT_0053e878, 0
  _asm mov dword ptr DAT_0053e87c, 0
  _asm mov eax, dword ptr DAT_0053ecb8
  _asm shl eax, 3
  _asm add eax, dword ptr DAT_0053ecc0
  _asm cmp eax, 0x190
  _asm jl L0050566c
  _asm mov eax, 0x190
L0050566c:
  _asm mov dword ptr DAT_0053e880, eax
  _asm mov eax, dword ptr DAT_0053e880
  _asm mov ecx, dword ptr DAT_00541e98
  _asm lea ecx, [ecx + ecx*2]
  _asm cmp eax, ecx
  _asm jg L00505689
  _asm mov eax, ecx
L00505689:
  _asm mov dword ptr DAT_0053e880, eax
  _asm push 6
  _asm mov eax, dword ptr DAT_0053e884
  _asm push eax
  _asm mov eax, dword ptr DAT_0053e880
  _asm add eax, 0x14
  _asm push eax
  _asm push 0
  _asm push 0
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007207f4
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00503930
  _asm add esp, 8
L005056c1:
  _asm push 1
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720558
  _asm mov dword ptr DAT_0053ecc8, eax
  _asm mov eax, dword ptr DAT_00542304
  _asm cmp dword ptr DAT_00542308, eax
  _asm jne L00505722
  _asm add dword ptr DAT_0053e87c, 0xa
  _asm push 0x101
  _asm push 0x53e878
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm push eax
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720800
  _asm jmp L00505794
L00505722:
  _asm push 6
  _asm mov eax, dword ptr DAT_0053e884
  _asm push eax
  _asm mov eax, dword ptr DAT_0053e880
  _asm add eax, 0x14
  _asm push eax
  _asm push 0
  _asm push 0
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007207f4
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00503930
  _asm add esp, 8
  _asm add dword ptr DAT_0053e87c, 0xa
  _asm add dword ptr DAT_0053e878, 0xa
  _asm push 0x110
  _asm push 0x53e878
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm push eax
  _asm mov eax, 0x57b3d0
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720800
L00505794:
  _asm mov eax, dword ptr DAT_0053ecc8
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720558
  _asm mov eax, dword ptr DAT_0053eccc
  _asm push eax
  _asm mov eax, dword ptr DAT_00541e9c
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm push eax
  _asm call dword ptr DAT_00720584
  _asm push 5
  _asm mov eax, dword ptr DAT_00541e80
  _asm push eax
  _asm call dword ptr DAT_007208f4
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208f8
  _asm push 0x5422b0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208bc
  _asm xor eax, eax
  _asm jmp L00505a30
L005057ed:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_0072087c
  _asm xor eax, eax
  _asm jmp L00505a30
L005057fe:
  _asm mov dword ptr DAT_0057b3d0, 0
  _asm jmp L00505a15
L0050580d:
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00503930
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x12f0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x54], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0
  _asm push -6
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call dword ptr DAT_00720798
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm push 0x14
  _asm push 0x4b
  _asm push 0
  _asm push 0
  _asm push 0x40000001
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm push 0x71ba4c
  _asm push 0
  _asm call dword ptr DAT_007208ec
  _asm mov dword ptr DAT_00541e80, eax
  _asm push 0x5423f8
  _asm mov eax, dword ptr DAT_00541e80
  _asm push eax
  _asm call dword ptr DAT_007208ac
  _asm mov eax, dword ptr DAT_00542400
  _asm sub eax, dword ptr DAT_005423f8
  _asm mov dword ptr DAT_00541e98, eax
  _asm xor eax, eax
  _asm jmp L00505a30
L005058b3:
  _asm cmp dword ptr [ebp + 0x10], 0
  _asm je L005058c7
  _asm cmp dword ptr [ebp + 0x10], 2
  _asm jne L005059ac
L005058c7:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208f0
  _asm mov dword ptr [ebp - 0x44], eax
  _asm push 0x5423b0
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm call dword ptr DAT_00720528
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x48], eax
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm shr eax, 0x10
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x4c], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x12f0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x58], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call strlen
  _asm add esp, 4
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm call dword ptr DAT_00720520
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm add eax, eax
  _asm add eax, 0x14
  _asm mov dword ptr [ebp - 0x50], eax
  _asm push 4
  _asm mov eax, dword ptr DAT_005423b0
  _asm add eax, 0xa
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm add eax, 0xa
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, dword ptr DAT_005423b0
  _asm add ecx, 0xf
  _asm sub eax, ecx
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm sub eax, dword ptr DAT_00541e98
  _asm cdq
  _asm sub eax, edx
  _asm sar eax, 1
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr DAT_00541e80
  _asm push eax
  _asm call dword ptr DAT_007207f4
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208d4
  _asm xor eax, eax
  _asm jmp L00505a30
L005059ac:
  _asm jmp L00505a15
  _asm jmp L00505a15
L005059b6:
  _asm cmp dword ptr [ebp - 0x5c], 0xf
  _asm ja L005059e9
  _asm je L005054a8
  _asm cmp dword ptr [ebp - 0x5c], 1
  _asm je L0050580d
  _asm cmp dword ptr [ebp - 0x5c], 2
  _asm je L005057fe
  _asm cmp dword ptr [ebp - 0x5c], 5
  _asm je L005058b3
  _asm jmp L00505a15
L005059e9:
  _asm cmp dword ptr [ebp - 0x5c], 0x84
  _asm je L0050545a
  _asm cmp dword ptr [ebp - 0x5c], 0x100
  _asm je L005053f4
  _asm cmp dword ptr [ebp - 0x5c], 0x111
  _asm je L005057ed
  _asm jmp L00505a15
L00505a15:
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208c0
  _asm jmp L00505a30
L00505a30:
  ;
}
