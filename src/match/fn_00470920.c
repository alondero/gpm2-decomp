// MATCH: exact
// Oracle function at virtual address 0x00470920. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_0040bd30();
int FUN_00465570();
int FUN_004a6230();

int FUN_00470920()
{
  unsigned char local_pad[452];

  _asm mov dword ptr [ebp - 0x40], 0x49
  _asm mov dword ptr [ebp - 0x20], 0
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm mov dword ptr [ebp - 0x18], 0
  _asm mov dword ptr [ebp - 0x14], 0
  _asm mov dword ptr [ebp - 0x10], 0
  _asm mov dword ptr [ebp - 0xc], 0
  _asm mov dword ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm push 0x11
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm jne L004709b3
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2414
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_00465570
  _asm add esp, 4
L004709b3:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L00470a88
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3afe
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x50], 0x6dace0
  _asm push 4
  _asm push 0x46
  _asm push 0x36
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 0xa
  _asm mov dword ptr [ebp - 0x3c], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x862
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x54], 0x6dace0
  _asm push 6
  _asm push 0x46
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0xa76
  _asm mov dword ptr [ebp - 0x28], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0xa6a
  _asm mov dword ptr [ebp - 0x24], eax
  _asm jmp L00470b44
L00470a88:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3afe
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x58], 0x6dace0
  _asm push 4
  _asm push 0x46
  _asm push 0x36
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 0xa
  _asm mov dword ptr [ebp - 0x3c], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x863
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x5c], 0x6dace0
  _asm push 6
  _asm push 0x46
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x9f6
  _asm mov dword ptr [ebp - 0x28], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x9ea
  _asm mov dword ptr [ebp - 0x24], eax
L00470b44:
  _asm mov dword ptr [ebp - 0x30], 0x864
  _asm mov dword ptr [ebp - 0x40], 0x5a
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x60], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x64], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2c], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x6c], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x68], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x74], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x70], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x276c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x78], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x80], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x7c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x88], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x84], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x40], 0xcd
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x90], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x8c], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x98], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x94], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x9c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2416
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xac], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa8], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x40], 0x12c
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xb4], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xbc], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xc4], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc8], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x37
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x40], 0x12c
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm cmp dword ptr DAT_0069c994, 0
  _asm je L00471128
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x239f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00471128:
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x40], 0x5a
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xf0], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0xf8], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x100], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x108], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x110], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x118], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x114], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x120], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x120]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x11c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x128], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x124], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x40], 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x130], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x130]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x12c], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x138], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x134], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x140], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x140]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x13c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x148], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x148]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x144], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x144]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x40], 0x69
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x150], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x150]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x14c], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x14c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x158], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x158]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x154], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x154]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x160], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x160]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x15c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x15c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x168], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x168]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x164], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x164]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x170], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x170]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x16c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x16c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x178], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x178]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x174], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x174]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x180], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x17c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x188], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x184], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x190], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x190]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x18c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x198], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x198]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x194], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x194]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x1a0], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1a0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x19c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x19c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x1a8], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1a8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a4], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x1a9
  _asm mov eax, dword ptr [ebp - 0x1a4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x30], 0x942
  _asm mov dword ptr [ebp - 0x40], 0x12c
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x1b0], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1ac], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x1ac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x1b8], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1b8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm mov dword ptr [ebp - 0x1c0], eax
  _asm inc dword ptr [ebp - 0x30]
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1c0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1bc], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x1bc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x869
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1c4], 0x6dace0
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xfa
  _asm mov eax, dword ptr [ebp - 0x1c4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x40], 0x78
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717ce8
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x20], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717cec
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x20], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov eax, dword ptr [eax + 0x78]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717cf0
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x20], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717cf4
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x20], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm push 0x717cf8
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], 0xdc
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717cfc
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x1c], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d00
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x1c], eax
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L00471c61
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f60a]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d04
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm jmp L00471ca2
L00471c61:
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f58a]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d08
  _asm call FUN_004a6230
  _asm add esp, 0x14
L00471ca2:
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x1c], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm push 0x717d0c
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], 0x13b
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d10
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x18], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d14
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x18], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0xe1
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm push 0x717d18
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], 0x78
  _asm mov dword ptr [ebp - 0x48], 0
  _asm jmp L00471d69
L00471d66:
  _asm inc dword ptr [ebp - 0x48]
L00471d69:
  _asm cmp dword ptr [ebp - 0x48], 5
  _asm jge L00471daa
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d1c
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0x10], eax
  _asm jmp L00471d66
L00471daa:
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm push 0x717d20
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], 0x78
  _asm mov dword ptr [ebp - 0x48], 0
  _asm jmp L00471de0
L00471ddd:
  _asm inc dword ptr [ebp - 0x48]
L00471de0:
  _asm cmp dword ptr [ebp - 0x48], 0xa
  _asm jge L00471e21
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d24
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 0xc], eax
  _asm jmp L00471ddd
L00471e21:
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm push 0x717d28
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], 0xeb
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d2c
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp - 8], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d30
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 8], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0x717d34
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x30], 0x942
  _asm mov dword ptr [ebp - 0x40], 0x13b
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm push 0x717d38
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x28], 4
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm push eax
  _asm push 0x717d3c
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm mov eax, dword ptr [eax]
  _asm add dword ptr [ebp - 0x38], eax
  _asm add dword ptr [ebp - 0x28], 4
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add dword ptr [ebp - 4], eax
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x190
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x717d40
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x40], 0x12c
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm add eax, dword ptr [ebp - 0x18]
  _asm add eax, dword ptr [ebp - 0x20]
  _asm mov dword ptr [ebp - 0x44], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm push 0x717d44
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm add eax, dword ptr [ebp - 8]
  _asm add eax, dword ptr [ebp - 4]
  _asm add eax, dword ptr [ebp - 0x10]
  _asm mov dword ptr [ebp - 0x34], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm push 0x717d48
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm cmp dword ptr DAT_0069c994, 0
  _asm je L00472032
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm cmp dword ptr [ebp - 0x44], eax
  _asm jae L00472008
  _asm mov byte ptr DAT_006dd4f8, 0xe0
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm sub eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm push 0x717d4c
  _asm call FUN_004a6230
  _asm add esp, 0x14
  _asm jmp L00472032
L00472008:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm sub eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm push 0x717d50
  _asm call FUN_004a6230
  _asm add esp, 0x14
L00472032:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm add dword ptr [ebp - 0x40], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm push 0x24e
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4ec]
  _asm push eax
  _asm push 0x717d54
  _asm call FUN_004a6230
  _asm add esp, 0x14
L00472074:
  ;
}
