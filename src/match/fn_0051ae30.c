// MATCH: exact
// Oracle function at virtual address 0x0051ae30. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00403d00();
int FUN_00407d40();
int FUN_004087b0();
int sprintf();
int strcpy();

int FUN_0051ae30()
{
  unsigned char local_pad[444];

  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0051ae51
L0051ae4b:
  _asm inc dword ptr [ebp - 0x180]
L0051ae51:
  _asm cmp dword ptr [ebp - 0x180], 0x27
  _asm jge L0051b013
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp + ecx*4 - 0x178], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066dc37
  _asm cmp eax, ecx
  _asm je L0051aedc
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066dc37
  _asm add ecx, 0x14
  _asm cmp eax, ecx
  _asm jne L0051aeeb
L0051aedc:
  _asm mov dword ptr [ebp - 0x18c], 1
  _asm jmp L0051aef5
L0051aeeb:
  _asm mov dword ptr [ebp - 0x18c], 0
L0051aef5:
  _asm cmp dword ptr [ebp - 0x18c], 0
  _asm jne L0051af18
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp + eax*4 - 0xd8], 0x7fffffff
  _asm jmp L0051b00e
L0051af18:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jl L0051af6b
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm cmp eax, 5
  _asm jle L0051af81
L0051af6b:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp + eax*4 - 0xd8], 0xffffff
  _asm jmp L0051b00e
L0051af81:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f6]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 5
  _asm lea eax, [ecx + eax*8]
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x4f8]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x180]
  _asm mov dword ptr [ebp + ecx*4 - 0xd8], eax
L0051b00e:
  _asm jmp L0051ae4b
L0051b013:
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0051b028
L0051b022:
  _asm inc dword ptr [ebp - 0x180]
L0051b028:
  _asm cmp dword ptr [ebp - 0x180], 0x26
  _asm jge L0051b100
  _asm mov dword ptr [ebp - 0x188], 0
  _asm jmp L0051b04a
L0051b044:
  _asm inc dword ptr [ebp - 0x188]
L0051b04a:
  _asm cmp dword ptr [ebp - 0x188], 0x26
  _asm jge L0051b0fb
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm mov ecx, dword ptr [ebp - 0x188]
  _asm mov ecx, dword ptr [ebp + ecx*4 - 0xd8]
  _asm cmp dword ptr [ebp + eax*4 - 0xd4], ecx
  _asm jge L0051b0f6
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xd4]
  _asm mov dword ptr [ebp - 0x17c], eax
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm mov eax, dword ptr [ebp + eax*4 - 0xd8]
  _asm mov ecx, dword ptr [ebp - 0x188]
  _asm mov dword ptr [ebp + ecx*4 - 0xd4], eax
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm mov ecx, dword ptr [ebp - 0x188]
  _asm mov dword ptr [ebp + ecx*4 - 0xd8], eax
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x174]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x178]
  _asm mov ecx, dword ptr [ebp - 0x188]
  _asm mov dword ptr [ebp + ecx*4 - 0x174], eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, dword ptr [ebp - 0x188]
  _asm mov dword ptr [ebp + ecx*4 - 0x178], eax
  _asm jmp L0051b044
L0051b0f6:
  _asm jmp L0051b044
L0051b0fb:
  _asm jmp L0051b022
L0051b100:
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2339
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x190], 0x6dace0
  _asm push 9
  _asm push 0x3f
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x190]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xe0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2339
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x194], 0x6dace0
  _asm push 9
  _asm push 0x3d
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0x194]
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
  _asm mov dword ptr [ebp - 0x198], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x198]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x19c], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x145
  _asm mov eax, dword ptr [ebp - 0x19c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a0], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x8e
  _asm mov eax, dword ptr [ebp - 0x1a0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a4], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x1cc
  _asm mov eax, dword ptr [ebp - 0x1a4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a8], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0xe4
  _asm mov eax, dword ptr [ebp - 0x1a8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1ac], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x223
  _asm mov eax, dword ptr [ebp - 0x1ac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0051b39c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b0], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x125
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b4], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x263
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0051b39c:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jge L0051b3ac
L0051b3ac:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x180], 0
  _asm jmp L0051b3c8
L0051b3c2:
  _asm inc dword ptr [ebp - 0x180]
L0051b3c8:
  _asm cmp dword ptr [ebp - 0x180], 0x1a
  _asm jge L0051b861
  _asm cmp dword ptr [ebp - 0x180], 0xd
  _asm jl L0051b3ee
  _asm mov dword ptr [ebp - 0x3c], 0x145
  _asm jmp L0051b3f5
L0051b3ee:
  _asm mov dword ptr [ebp - 0x3c], 7
L0051b3f5:
  _asm cmp dword ptr [ebp - 0x180], 0xd
  _asm jl L0051b419
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm sub eax, 0xd
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x1b8], eax
  _asm jmp L0051b428
L0051b419:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x1b8], eax
L0051b428:
  _asm mov eax, dword ptr [ebp - 0x1b8]
  _asm add eax, 0x98
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x178]
  _asm mov dword ptr [ebp - 0x184], eax
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L0051b47b
  _asm cmp dword ptr [ebp - 0x184], 0
  _asm jl L0051b476
  _asm cmp dword ptr [ebp - 0x184], 0xb
  _asm jle L0051b47b
L0051b476:
  _asm jmp L0051b3c2
L0051b47b:
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066dc37
  _asm cmp eax, ecx
  _asm je L0051b4e6
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_0066dc37
  _asm add ecx, 0x14
  _asm cmp eax, ecx
  _asm jne L0051b4f5
L0051b4e6:
  _asm mov dword ptr [ebp - 0x1bc], 1
  _asm jmp L0051b4ff
L0051b4f5:
  _asm mov dword ptr [ebp - 0x1bc], 0
L0051b4ff:
  _asm cmp dword ptr [ebp - 0x1bc], 0
  _asm jne L0051b511
  _asm jmp L0051b3c2
L0051b511:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L0051b561
  _asm mov byte ptr DAT_006dd4f8, 0xdc
L0051b561:
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm inc eax
  _asm push eax
  _asm push 0x71c240
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm add eax, 0x16
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm add eax, 0x87
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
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
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm cmp eax, 5
  _asm jg L0051b6ad
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm cmp eax, 5
  _asm jle L0051b6c3
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jge L0051b6c3
L0051b6ad:
  _asm push 0x71c248
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm jmp L0051b737
L0051b6c3:
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f6]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm push eax
  _asm push 0x71c250
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L0051b737:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm add eax, 0xdf
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm cmp eax, 5
  _asm jg L0051b7d1
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f4]
  _asm cmp eax, 5
  _asm jle L0051b7e7
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jge L0051b7e7
L0051b7d1:
  _asm push 0x71c260
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0051b81d
L0051b7e7:
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x505]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x71c264
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0051b81d:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L0051b85c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0x3c]
  _asm add ebx, 0x12e
  _asm push 0
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0051b85c:
  _asm jmp L0051b3c2
L0051b861:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L0051b876
  _asm jmp L0051b880
L0051b876:
  _asm mov dword ptr [ebp - 0x180], 0
L0051b880:
  ;
}
