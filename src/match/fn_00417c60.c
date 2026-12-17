// MATCH: exact
// Oracle function at virtual address 0x00417c60. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00406de0();
int FUN_004087b0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_00414540();
int FUN_00417310();
int FUN_00417370();
int FUN_004174c0();
int FUN_00429f90();
int FUN_0042ace0();
int FUN_0042b2c0();
int FUN_004417d0();
int FUN_0049d850();
int FUN_004a61e0();
int sprintf();
int strcpy();

int FUN_00417c60()
{
  unsigned char local_pad[276];

  _asm mov eax, dword ptr DAT_0069c994
  _asm mov dword ptr [ebp - 0x94], eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x90], eax
  _asm mov dword ptr [ebp - 0x80], 0x153
  _asm mov dword ptr [ebp - 0x7c], 0x24
  _asm mov dword ptr [ebp - 4], 0x1d0
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm cmp eax, ecx
  _asm jne L00417ced
  _asm push 9
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x80], 0x24
  _asm jmp L00417cf7
L00417ced:
  _asm push 8
  _asm call FUN_0040bd30
  _asm add esp, 4
L00417cf7:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26aa
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x9c], 0x6dace0
  _asm push 0xb
  _asm push 0
  _asm push 0xf4
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb50]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L00417da8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x276b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa0], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x105
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm jmp L00417dec
L00417da8:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa4], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x105
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00417dec:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa8], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x11f
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb50]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L00417f23
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2691
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x138
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 8], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0x138
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0x14e
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
L00417f23:
  _asm call FUN_00429f90
  _asm push 4
  _asm call FUN_00417370
  _asm add esp, 4
  _asm push 4
  _asm call FUN_004174c0
  _asm add esp, 4
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x268a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm push 0xb
  _asm push 4
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x98], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x268c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x73
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 8], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x268d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc4], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x20], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc8], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm add eax, 0x48
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x8c], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x268f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xcc], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0xa1
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x74], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26a5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0xa1
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm add eax, 0x7e
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x84], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2679
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0x91
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb50]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0041827e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2691
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm push 0xc1
  _asm push 0
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x88], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2692
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2693
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6dace0
  _asm push 0x64
  _asm push 0
  _asm push 0xc4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x88], eax
  _asm jmp L00418294
L0041827e:
  _asm push 0x2a
  _asm push 0x4f
  _asm push 0x134
  _asm push 0x216
  _asm call FUN_0049d850
  _asm add esp, 0x10
L00418294:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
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
  _asm push 0
  _asm push 0x73
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm push 0x91
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb89]
  _asm and eax, 0xff
  _asm mov eax, dword ptr [eax*4 + 0x71e800]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm cmp eax, ecx
  _asm jne L0041839f
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1920
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6dace0
  _asm push 6
  _asm push 0x51
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00418417
L0041839f:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1920
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 6
  _asm push 0x51
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1921
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6dace0
  _asm push 6
  _asm push 0x51
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00418417:
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00414540
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_00713cf0
  _asm push eax
  _asm push 0x40
  _asm push 0x40
  _asm push 0x38
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm add eax, 0xc9
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 1
  _asm push 0xa1
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0042ace0
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb28]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x715d4c
  _asm lea eax, [ebp - 0x70]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0
  _asm push 0xa1
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm add eax, 5
  _asm push eax
  _asm lea eax, [ebp - 0x70]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb50]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L00418567
  _asm push 0
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb38]
  _asm push eax
  _asm push 0x715d54
  _asm call FUN_004a61e0
  _asm add esp, 0x14
  _asm push 0
  _asm push 0xc4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb3c]
  _asm push eax
  _asm push 0x715d58
  _asm call FUN_004a61e0
  _asm add esp, 0x14
L00418567:
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0042b2c0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L00418618
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb2a]
  _asm and eax, 0xff
  _asm cmp eax, 0x15
  _asm jl L004185ce
  _asm push 0
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, 0x69e0f0
  _asm add eax, 0x104
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00418613
L004185ce:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2737
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm push 0
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00418613:
  _asm jmp L00418678
L00418618:
  _asm push 0
  _asm push 0x82
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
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
L00418678:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov dword ptr [ebp - 0x114], eax
  _asm jmp L00418744
L00418688:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x13e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm lea eax, [ebp - 0x1c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L00418770
L004186c5:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x13f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm lea eax, [ebp - 0x1c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L00418770
L00418702:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x136
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0x1c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L00418770
  _asm jmp L00418770
L00418744:
  _asm cmp dword ptr [ebp - 0x114], 0
  _asm je L00418688
  _asm cmp dword ptr [ebp - 0x114], 1
  _asm je L004186c5
  _asm cmp dword ptr [ebp - 0x114], 2
  _asm je L00418702
  _asm jmp L00418770
L00418770:
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm cmp eax, ecx
  _asm je L004187c1
  _asm push 0
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm add eax, 4
  _asm push eax
  _asm lea eax, [ebp - 0x1c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 4
  _asm mov dword ptr [ebp - 0x98], eax
L004187c1:
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb8b]
  _asm test eax, eax
  _asm je L004188af
  _asm push 0
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm push 0x715d5c
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 4
  _asm mov dword ptr [ebp - 0x98], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb8a]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L00418870
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23b3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004188af
L00418870:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x235e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004188af:
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00417310
  _asm add esp, 8
  _asm test eax, eax
  _asm je L00418945
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1969
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm push 0
  _asm push 0xf4
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 8], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm push 0xf4
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004189c6
L00418945:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x143
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 0
  _asm push 0xf4
  _asm push 0x41
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x144
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x110], 0x6dace0
  _asm push 0
  _asm push 0x103
  _asm push 0x41
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004189c6:
  ;
}
