// MATCH: exact
// Oracle function at virtual address 0x00477fe0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern int DAT_00715fd0;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_004555d0();

int FUN_00477fe0()
{
  unsigned char local_pad[84];

  _asm mov dword ptr [ebp - 0x18], 0x6b
  _asm push 0x62
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x17ed
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x28], 0x6dace0
  _asm push 4
  _asm push 0x32
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 0xa
  _asm mov dword ptr [ebp - 0x14], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3afd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2c], 0x6dace0
  _asm push 6
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x30], 0x6dace0
  _asm push 0
  _asm push 0x56
  _asm push 0xad
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x34], 0x6dace0
  _asm push 0
  _asm push 0x56
  _asm push 0x10e
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26be
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x38], 0x6dace0
  _asm push 0
  _asm push 0x46
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x24], 0
  _asm jmp L00478130
L0047812d:
  _asm inc dword ptr [ebp - 0x24]
L00478130:
  _asm cmp dword ptr [ebp - 0x24], 9
  _asm jge L0047850f
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm mov ebx, 0xa
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm cdq
  _asm idiv ebx
  _asm mov dword ptr [ebp - 0xc], eax
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004781e1
  _asm cmp dword ptr [ebp - 0xc], 5
  _asm jle L004781be
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm push 0xae
  _asm mov eax, dword ptr DAT_00715fd0
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm add eax, 0xe
  _asm push eax
  _asm push 0xae
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [eax*4 + 0x715fa8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004781dc
L004781be:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm push 0xae
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov eax, dword ptr [eax*4 + 0x715fbc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004781dc:
  _asm jmp L004782e9
L004781e1:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm add ecx, ecx
  _asm movsx eax, word ptr [ecx + eax*4 + 0x69eea0]
  _asm test eax, eax
  _asm jne L0047826c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm add ecx, ecx
  _asm movsx eax, word ptr [ecx + eax*4 + 0x69eeb8]
  _asm test eax, eax
  _asm jne L0047826c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm add ecx, ecx
  _asm movsx eax, word ptr [ecx + eax*4 + 0x69eed0]
  _asm test eax, eax
  _asm je L004782ad
L0047826c:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b67
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x3c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub eax, 3
  _asm push eax
  _asm push 0xae
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004782e9
L004782ad:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26cc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x40], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm add eax, 2
  _asm push eax
  _asm push 0xae
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004782e9:
  _asm mov dword ptr [ebp - 0x14], 0x10e
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L004782ff
L004782fc:
  _asm inc dword ptr [ebp - 4]
L004782ff:
  _asm cmp dword ptr [ebp - 4], 3
  _asm jge L00478506
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm add eax, 0x109
  _asm mov dword ptr [ebp - 0x14], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov eax, dword ptr [eax + ecx*4 + 0x69f0c6]
  _asm mov dword ptr [ebp - 8], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x24]
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov eax, dword ptr [eax + ecx*4 + 0x69f05a]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm cmp dword ptr [ebp - 8], 0
  _asm jne L00478397
  _asm mov dword ptr [ebp - 0x20], 0
  _asm jmp L004783ab
L00478397:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 8]
  _asm mov dword ptr [ebp - 0x20], eax
L004783ab:
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cmp eax, 0x64
  _asm jb L004783bc
  _asm mov eax, 0x64
L004783bc:
  _asm mov dword ptr [ebp - 0x20], eax
  _asm cmp dword ptr [ebp - 4], 0
  _asm jne L0047847e
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm jne L0047841d
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x44], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00478479
L0047841d:
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm ja L0047846a
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26c9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x48], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00478479
L0047846a:
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x20], eax
L00478479:
  _asm jmp L0047848d
L0047847e:
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x20], eax
L0047848d:
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm jmp L0047849c
L00478499:
  _asm inc dword ptr [ebp - 0x1c]
L0047849c:
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cdq
  _asm sub eax, edx
  _asm sar eax, 1
  _asm cmp eax, dword ptr [ebp - 0x1c]
  _asm jle L004784d6
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm inc eax
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm add dword ptr [ebp - 0x14], 0x14
  _asm jmp L00478499
L004784d6:
  _asm test byte ptr [ebp - 0x20], 1
  _asm je L00478501
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm add eax, 4
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
L00478501:
  _asm jmp L004782fc
L00478506:
  _asm add dword ptr [ebp - 0x18], 0x20
  _asm jmp L0047812d
L0047850f:
  _asm push 0
  _asm push 0
  _asm push 0x1ab
  _asm push 0xc3
  _asm push 0
  _asm call FUN_004555d0
  _asm add esp, 0x14
  _asm push 0
  _asm push 0
  _asm push 0x1ab
  _asm push 0x13b
  _asm push 2
  _asm call FUN_004555d0
  _asm add esp, 0x14
  _asm push 0
  _asm push 0
  _asm push 0x1ab
  _asm push 0x1b3
  _asm push 1
  _asm call FUN_004555d0
  _asm add esp, 0x14
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c53
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4c], 0x6dace0
  _asm push 0
  _asm push 0x19b
  _asm push 0xc3
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c55
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x50], 0x6dace0
  _asm push 0
  _asm push 0x19b
  _asm push 0x13b
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c54
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x54], 0x6dace0
  _asm push 0
  _asm push 0x19b
  _asm push 0x1b3
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0047860c:
  ;
}
