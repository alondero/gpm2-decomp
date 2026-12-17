// MATCH: exact
// Oracle function at virtual address 0x005197b0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0066d252;
extern int DAT_0066dc37;
extern int DAT_0067db2b;
extern int DAT_006b1fac;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00403d00();
int FUN_00407d40();
int FUN_004087b0();
int sprintf();

int FUN_005197b0()
{
  unsigned char local_pad[624];

  _asm mov dword ptr [ebp - 0x190], 0
  _asm mov dword ptr [ebp - 0x234], 0
  _asm jmp L005197db
L005197d5:
  _asm inc dword ptr [ebp - 0x234]
L005197db:
  _asm cmp dword ptr [ebp - 0x234], 0x27
  _asm jge L0051996b
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, dword ptr [ebp - 0x234]
  _asm mov dword ptr [ebp + ecx*4 - 0x22c], eax
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L00519855
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 0x19
  _asm jne L00519864
L00519855:
  _asm mov dword ptr [ebp - 0x240], 1
  _asm jmp L0051986e
L00519864:
  _asm mov dword ptr [ebp - 0x240], 0
L0051986e:
  _asm cmp dword ptr [ebp - 0x240], 0
  _asm jne L005198a2
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov dword ptr [ebp + eax*4 - 0x188], 0xfffffffd
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov dword ptr [ebp + eax*4 - 0xa0], 0xfffffffd
  _asm jmp L00519966
L005198a2:
  _asm inc dword ptr [ebp - 0x190]
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x65125a]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x651256]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 6
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov dword ptr [ebp + eax*4 - 0x188], ecx
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm mov ecx, dword ptr [ebp - 0x234]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
L00519966:
  _asm jmp L005197d5
L0051996b:
  _asm mov dword ptr [ebp - 0x234], 0
  _asm jmp L00519980
L0051997a:
  _asm inc dword ptr [ebp - 0x234]
L00519980:
  _asm cmp dword ptr [ebp - 0x234], 0x26
  _asm jge L00519ba3
  _asm mov dword ptr [ebp - 0x23c], 0
  _asm jmp L005199a2
L0051999c:
  _asm inc dword ptr [ebp - 0x23c]
L005199a2:
  _asm cmp dword ptr [ebp - 0x23c], 0x26
  _asm jge L00519b9e
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xa0]
  _asm cmp dword ptr [ebp + eax*4 - 0x9c], ecx
  _asm jle L00519a94
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x184]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x188]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x184], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x188], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x9c]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x228]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x22c]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x228], eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x22c], eax
  _asm jmp L0051999c
L00519a94:
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xa0]
  _asm cmp dword ptr [ebp + eax*4 - 0x9c], ecx
  _asm jne L00519b99
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0x188]
  _asm cmp dword ptr [ebp + eax*4 - 0x184], ecx
  _asm jge L00519b99
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x184]
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x188]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x184], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x188], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x9c]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x9c], eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0xa0], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x228]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm mov eax, dword ptr [ebp - 0x23c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x22c]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x228], eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm mov ecx, dword ptr [ebp - 0x23c]
  _asm mov dword ptr [ebp + ecx*4 - 0x22c], eax
  _asm jmp L0051999c
L00519b99:
  _asm jmp L0051999c
L00519b9e:
  _asm jmp L0051997a
L00519ba3:
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2322
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x244], 0x6dace0
  _asm push 9
  _asm push 0x3f
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x244]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xe0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2322
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x248], 0x6dace0
  _asm push 9
  _asm push 0x3d
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x248]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x24c], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x24c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x250], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x145
  _asm mov eax, dword ptr [ebp - 0x250]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x254], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x8e
  _asm mov eax, dword ptr [ebp - 0x254]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x258], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x1cc
  _asm mov eax, dword ptr [ebp - 0x258]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x25c], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0xe4
  _asm mov eax, dword ptr [ebp - 0x25c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x260], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x223
  _asm mov eax, dword ptr [ebp - 0x260]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x264], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x125
  _asm mov eax, dword ptr [ebp - 0x264]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x268], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x263
  _asm mov eax, dword ptr [ebp - 0x268]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, byte ptr DAT_0067db2b
  _asm test eax, eax
  _asm jne L00519e9a
  _asm movsx eax, word ptr DAT_006b1fac
  _asm mov dword ptr [ebp - 0x190], eax
  _asm mov dword ptr [ebp - 0x234], 0
  _asm jmp L00519e60
L00519e5a:
  _asm inc dword ptr [ebp - 0x234]
L00519e60:
  _asm mov eax, dword ptr [ebp - 0x190]
  _asm cmp dword ptr [ebp - 0x234], eax
  _asm jge L00519e9a
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b1ca0]
  _asm mov ecx, dword ptr [ebp - 0x234]
  _asm mov dword ptr [ebp + ecx*4 - 0x22c], eax
  _asm jmp L00519e5a
L00519e9a:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x234], 0
  _asm jmp L00519eb6
L00519eb0:
  _asm inc dword ptr [ebp - 0x234]
L00519eb6:
  _asm mov eax, dword ptr [ebp - 0x190]
  _asm cmp dword ptr [ebp - 0x234], eax
  _asm jge L0051a3d2
  _asm cmp dword ptr [ebp - 0x234], 0xd
  _asm jl L00519ee4
  _asm mov dword ptr [ebp - 0xec], 0x145
  _asm jmp L00519eee
L00519ee4:
  _asm mov dword ptr [ebp - 0xec], 7
L00519eee:
  _asm cmp dword ptr [ebp - 0x234], 0xd
  _asm jl L00519f12
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm sub eax, 0xd
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x26c], eax
  _asm jmp L00519f21
L00519f12:
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x26c], eax
L00519f21:
  _asm mov eax, dword ptr [ebp - 0x26c]
  _asm add eax, 0x98
  _asm mov dword ptr [ebp - 0x18c], eax
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x22c]
  _asm mov dword ptr [ebp - 0x238], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651252]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L00519f8d
  _asm mov byte ptr DAT_006dd4f8, 0xdc
L00519f8d:
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm inc eax
  _asm push eax
  _asm push 0x71c200
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm add eax, 0x16
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651250]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm add eax, 0x87
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651252]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb30]
  _asm and eax, 0xff
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69e0f0
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0x234], 0
  _asm jne L0051a16f
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x65125a]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651256]
  _asm push eax
  _asm push 0x71c208
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx ecx, word ptr [eax*2 + 0x65125a]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x651258]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm movsx eax, word ptr [eax*2 + 0x651256]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 6
  _asm add ecx, eax
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov edx, eax
  _asm shl eax, 3
  _asm sub eax, edx
  _asm mov ebx, 0x64
  _asm movsx eax, word ptr [eax*2 + 0x65125c]
  _asm cdq
  _asm idiv ebx
  _asm add ecx, eax
  _asm mov dword ptr [ebp - 0xd8], ecx
  _asm jmp L0051a2e8
L0051a16f:
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov ecx, dword ptr [ebp - 0xa0]
  _asm cmp dword ptr [ebp + eax*4 - 0xa0], ecx
  _asm je L0051a1e8
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xa0]
  _asm sub eax, dword ptr [ebp - 0xa0]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x12e0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x270], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x270]
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L0051a2e8
L0051a1e8:
  _asm mov eax, dword ptr [ebp - 0x234]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x188]
  _asm mov dword ptr [ebp - 4], eax
  _asm xor eax, eax
  _asm sub eax, dword ptr [ebp - 0xd8]
  _asm neg eax
  _asm sub dword ptr [ebp - 4], eax
  _asm mov ecx, 0x57e40
  _asm mov eax, dword ptr [ebp - 4]
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0x230]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 6
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 4], eax
  _asm mov ecx, 0x1770
  _asm mov eax, dword ptr [ebp - 4]
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0x230]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 4], eax
  _asm mov ecx, 0x64
  _asm mov eax, dword ptr [ebp - 4]
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x230], eax
  _asm mov eax, dword ptr [ebp - 0x230]
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm xor eax, eax
  _asm mov ecx, dword ptr [ebp - 0x230]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub eax, ecx
  _asm neg eax
  _asm sub dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 0xe4], eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x71c21c
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L0051a2e8:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm add eax, 0xdf
  _asm push eax
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x238]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x651254]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0051a357
  _asm movsx eax, word ptr DAT_0066d252
  _asm cmp eax, dword ptr [ebp - 0xe8]
  _asm jge L0051a357
  _asm movsx eax, word ptr DAT_0066d252
  _asm mov dword ptr [ebp - 0xe8], eax
L0051a357:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0051a37a
  _asm cmp dword ptr [ebp - 0xe8], 0
  _asm je L0051a37a
  _asm dec dword ptr [ebp - 0xe8]
L0051a37a:
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm push 0x71c22c
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0xec]
  _asm add ebx, 0x12e
  _asm push 0
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00519eb0
L0051a3d2:
  ;
}
