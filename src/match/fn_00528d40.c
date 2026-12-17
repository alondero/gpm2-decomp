// MATCH: exact
// Oracle function at virtual address 0x00528d40. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00645d00;
extern int DAT_00645fca;
extern int DAT_0066dc37;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00403d00();
int FUN_004087b0();
int FUN_0040bd30();
int FUN_00411d80();
int FUN_00457d80();
int FUN_00457e40();
int FUN_00467c90();
int FUN_0049d1f0();
int FUN_0049d290();
int FUN_004ce400();
int FUN_004ce4c0();
int FUN_0052a830();
int FUN_0052a910();
int sprintf();
int strcpy();

int FUN_00528d40()
{
  unsigned char local_pad[436];

  _asm mov dword ptr [ebp - 0xe0], 0x32
  _asm mov dword ptr [ebp - 0xe4], 0x3c
  _asm mov dword ptr [ebp - 4], 0xc8
  _asm mov dword ptr [ebp - 0xd0], 0x154
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x24]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm add eax, 0x6b4780
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm push 0x104
  _asm push 0x71c520
  _asm call FUN_00411d80
  _asm add esp, 8
  _asm push 0x61
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x274a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xe4], 0xa
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x274b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm je L00528f45
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm jne L00528f54
L00528f45:
  _asm mov dword ptr [ebp - 0x104], 1
  _asm jmp L00528f5e
L00528f54:
  _asm mov dword ptr [ebp - 0x104], 0
L00528f5e:
  _asm cmp dword ptr [ebp - 0x104], 0
  _asm je L00528fb4
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm jmp L00529001
L00528fb4:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b28
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
L00529001:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2784
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm je L005290c9
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm jne L005290d8
L005290c9:
  _asm mov dword ptr [ebp - 0x110], 1
  _asm jmp L005290e2
L005290d8:
  _asm mov dword ptr [ebp - 0x110], 0
L005290e2:
  _asm cmp dword ptr [ebp - 0x110], 0
  _asm je L00529134
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm jmp L00529181
L00529134:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b28
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x114], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
L00529181:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x274c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x118], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm je L00529243
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm jne L00529252
L00529243:
  _asm mov dword ptr [ebp - 0x11c], 1
  _asm jmp L0052925c
L00529252:
  _asm mov dword ptr [ebp - 0x11c], 0
L0052925c:
  _asm cmp dword ptr [ebp - 0x11c], 0
  _asm je L005292c8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2783
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x120], 0x6dace0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x120]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L00529303
L005292c8:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b28
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x124], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x124]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L00529303:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm call FUN_0052a830
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm jne L0052939e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x274e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x128], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x128]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm jmp L005293e8
L0052939e:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x274d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x12c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x12c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
L005293e8:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm je L0052945c
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm jne L0052946b
L0052945c:
  _asm mov dword ptr [ebp - 0x130], 1
  _asm jmp L00529475
L0052946b:
  _asm mov dword ptr [ebp - 0x130], 0
L00529475:
  _asm cmp dword ptr [ebp - 0x130], 0
  _asm je L005294b6
  _asm cmp dword ptr [ebp - 0xdc], -1
  _asm je L005294b1
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
L005294b1:
  _asm jmp L005294fd
L005294b6:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b28
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x134], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L005294fd:
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x274f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x138], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2785
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x13c], 0x6dace0
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm je L0052968c
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm jne L0052969b
L0052968c:
  _asm mov dword ptr [ebp - 0x140], 1
  _asm jmp L005296a5
L0052969b:
  _asm mov dword ptr [ebp - 0x140], 0
L005296a5:
  _asm cmp dword ptr [ebp - 0x140], 0
  _asm jne L005296ed
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b28
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x144], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x144]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L005296ed:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2750
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x148], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x148]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm je L005297d1
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm jne L005297e0
L005297d1:
  _asm mov dword ptr [ebp - 0x14c], 1
  _asm jmp L005297ea
L005297e0:
  _asm mov dword ptr [ebp - 0x14c], 0
L005297ea:
  _asm cmp dword ptr [ebp - 0x14c], 0
  _asm je L00529847
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L00529847
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm jmp L0052988e
L00529847:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b28
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x150], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x150]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052988e:
  _asm add dword ptr [ebp - 0xe4], 0x20
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2751
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x154], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x154]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x511]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x517
  _asm mov dword ptr [ebp - 0xf8], eax
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2752
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x158], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x158]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov eax, dword ptr [eax*4 + 0x71da18]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2755
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x15c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x15c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm movsx eax, byte ptr [eax + 2]
  _asm push eax
  _asm push 0x71c52c
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm movsx eax, byte ptr [eax + 2]
  _asm cmp eax, 0x14
  _asm jge L00529ac4
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2753
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x160], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm movsx eax, byte ptr [eax + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x160]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L00529b29
L00529ac4:
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm movsx eax, byte ptr [eax + 2]
  _asm cmp eax, 0x28
  _asm jge L00529b22
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2754
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x164], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm movsx eax, byte ptr [eax + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x164]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L00529b29
L00529b22:
  _asm mov byte ptr [ebp - 0xcc], 0
L00529b29:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2756
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x168], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x168]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6e8a00
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm call FUN_0052a910
  _asm add esp, 4
  _asm add eax, 0x2761
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x16c], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x16c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2757
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x170], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x170]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, word ptr [ecx + edx + 0x24]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b479a]
  _asm push eax
  _asm call FUN_00457d80
  _asm add esp, 4
  _asm push eax
  _asm call FUN_00457e40
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm push 0xff
  _asm push 0x6e8a00
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x174], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x174]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xe4], 0x20
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2758
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x178], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x178]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x511]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm add eax, ecx
  _asm add eax, dword ptr DAT_00638ba8
  _asm add eax, 0x517
  _asm mov dword ptr [ebp - 0xf8], eax
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2759
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x17c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm cmp eax, 0x47
  _asm jne L00529e71
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b6d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x180], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00529f56
L00529e71:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm push eax
  _asm call FUN_0049d290
  _asm add esp, 8
  _asm test eax, eax
  _asm je L00529f0f
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x184], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00529f56
L00529f0f:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x188], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00529f56:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x18c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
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
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm movsx eax, word ptr [eax + 0x69def2]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm push eax
  _asm call FUN_0049d1f0
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0052a08e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x190], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x190]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052a0d5
L0052a08e:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x194], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x194]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052a0d5:
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm mov dword ptr [ebp - 0xf4], 0
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm mov dword ptr [ebp - 0xec], eax
  _asm mov dword ptr [ebp - 0xf0], 0
  _asm jmp L0052a107
L0052a101:
  _asm inc dword ptr [ebp - 0xf0]
L0052a107:
  _asm cmp dword ptr [ebp - 0xf0], 7
  _asm jg L0052a189
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0052a184
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm cmp dword ptr [ebp - 0xd8], eax
  _asm jle L0052a17e
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov dword ptr [ebp - 0xec], eax
L0052a17e:
  _asm inc dword ptr [ebp - 0xf4]
L0052a184:
  _asm jmp L0052a101
L0052a189:
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm add dword ptr [ebp - 0xec], 0xa
  _asm mov dword ptr [ebp - 0xf0], 0
  _asm jmp L0052a1ac
L0052a1a6:
  _asm inc dword ptr [ebp - 0xf0]
L0052a1ac:
  _asm cmp dword ptr [ebp - 0xf0], 7
  _asm jg L0052a2f6
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0052a2f1
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm push eax
  _asm call FUN_004ce400
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0052a28d
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov ecx, dword ptr [ebp - 0xe8]
  _asm movsx eax, word ptr [ecx + eax*2 + 0x2e]
  _asm push eax
  _asm push 0x71c534
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 1
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov ecx, dword ptr [ebp - 0xe8]
  _asm movsx eax, word ptr [ecx + eax*2 + 0x2e]
  _asm push eax
  _asm push 0
  _asm push 0xdc
  _asm push 0x1e
  _asm push 0xe
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm call FUN_00467c90
  _asm add esp, 0x28
  _asm jmp L0052a2c8
L0052a28d:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x198], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x198]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L0052a2c8:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm add eax, 0x32
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xe4], 0x10
L0052a2f1:
  _asm jmp L0052a1a6
L0052a2f6:
  _asm sub dword ptr [ebp - 0xe4], 0xc0
  _asm add dword ptr [ebp - 0xe4], 0x20
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x19c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm push 0x154
  _asm mov eax, dword ptr [ebp - 0x19c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm mov dword ptr [ebp - 0xf4], 0
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm mov dword ptr [ebp - 0xec], eax
  _asm mov dword ptr [ebp - 0xf0], 0xb
  _asm jmp L0052a389
L0052a383:
  _asm inc dword ptr [ebp - 0xf0]
L0052a389:
  _asm cmp dword ptr [ebp - 0xf0], 0x13
  _asm jge L0052a409
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0052a404
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm shl eax, 4
  _asm add eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm push 0x154
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov eax, dword ptr [eax*4 + 0x71d330]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm cmp dword ptr [ebp - 0xd8], eax
  _asm jle L0052a3fe
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov dword ptr [ebp - 0xec], eax
L0052a3fe:
  _asm inc dword ptr [ebp - 0xf4]
L0052a404:
  _asm jmp L0052a383
L0052a409:
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm add dword ptr [ebp - 0xec], 0xa
  _asm mov dword ptr [ebp - 0xf0], 0xb
  _asm jmp L0052a42c
L0052a426:
  _asm inc dword ptr [ebp - 0xf0]
L0052a42c:
  _asm cmp dword ptr [ebp - 0xf0], 0x13
  _asm jge L0052a59f
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004ce4c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0052a59a
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x26]
  _asm and eax, 0xff
  _asm push eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm push eax
  _asm call FUN_004ce400
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L0052a50d
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov ecx, dword ptr [ebp - 0xe8]
  _asm movsx eax, word ptr [ecx + eax*2 + 0x2e]
  _asm push eax
  _asm push 0x71c53c
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 1
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm mov ecx, dword ptr [ebp - 0xe8]
  _asm movsx eax, word ptr [ecx + eax*2 + 0x2e]
  _asm push eax
  _asm push 0
  _asm push 0xdc
  _asm push 0x1e
  _asm push 0xe
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm call FUN_00467c90
  _asm add esp, 0x28
  _asm jmp L0052a571
L0052a50d:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x275d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1a0]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm push 1
  _asm push 0x64
  _asm push 0x64
  _asm push 0
  _asm push 0xdc
  _asm push 0x1e
  _asm push 0xe
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm call FUN_00467c90
  _asm add esp, 0x28
L0052a571:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm add eax, 0x32
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0xe4], 0x10
L0052a59a:
  _asm jmp L0052a426
L0052a59f:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov dword ptr [ebp - 0xe4], 0x168
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2777
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm add eax, 0x10
  _asm push eax
  _asm push 0x32
  _asm mov eax, dword ptr [ebp - 0x1a4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 4
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 2
  _asm jg L0052a674
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2778
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052a674:
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm test byte ptr [eax + 0x84], 2
  _asm je L0052a6d2
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2779
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1ac], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1ac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052a6d2:
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm test byte ptr [eax + 0x84], 0x10
  _asm je L0052a730
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x277a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052a730:
  _asm cmp dword ptr [ebp - 0xe4], 0x168
  _asm jne L0052a793
  _asm add dword ptr [ebp - 0xe4], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm movsx eax, byte ptr DAT_00645fca
  _asm add eax, 0x21ca
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052a793:
  ;
}
