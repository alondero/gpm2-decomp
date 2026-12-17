// MATCH: exact
// Oracle function at virtual address 0x004e2d40. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_0069c998;
extern int DAT_0069eb24;
extern int DAT_006adb1e;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_00403950();
int FUN_004039a0();
int FUN_00405530();
int FUN_0040bd30();
int FUN_004111c0();
int FUN_0047c3e0();
int sprintf();
int strcpy();

int FUN_004e2d40()
{
  unsigned char local_pad[184];

  _asm mov dword ptr [ebp - 0x6c], 0x1e
  _asm mov dword ptr [ebp - 0x90], 0
  _asm mov dword ptr [ebp - 8], 0
  _asm mov dword ptr [ebp - 0x80], 0x10e
  _asm mov dword ptr [ebp - 0x68], 0x163
  _asm mov dword ptr [ebp - 0x94], 0x41
  _asm mov dword ptr [ebp - 0x84], 0
  _asm mov dword ptr [ebp - 0x7c], 0
  _asm push 0x3e
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b08
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x98], 0x6dace0
  _asm push 4
  _asm push 0x2b
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm mov dword ptr [ebp - 0x70], eax
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm jne L004e2e04
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm jne L004e2e04
  _asm inc dword ptr [ebp - 0x70]
L004e2e04:
  _asm cmp dword ptr DAT_0069c998, 0
  _asm jne L004e2fd4
  _asm mov dword ptr [ebp - 4], 0x10
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm mov dword ptr [ebp - 0x88], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x90], 0x10
  _asm jmp L004e2e3d
L004e2e37:
  _asm dec dword ptr [ebp - 0x90]
L004e2e3d:
  _asm cmp dword ptr [ebp - 0x90], 0
  _asm jle L004e2fcf
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov dword ptr [ebp - 0xb8], eax
  _asm jmp L004e2f5b
L004e2e5b:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x105e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x9c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004e2f87
L004e2e98:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x105f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004e2f87
L004e2ed5:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1060
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004e2f87
L004e2f12:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1061
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004e2f87
  _asm jmp L004e2f87
L004e2f5b:
  _asm cmp dword ptr [ebp - 0xb8], 1
  _asm je L004e2e5b
  _asm cmp dword ptr [ebp - 0xb8], 2
  _asm je L004e2e98
  _asm cmp dword ptr [ebp - 0xb8], 3
  _asm je L004e2ed5
  _asm jmp L004e2f12
L004e2f87:
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm inc eax
  _asm push eax
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm inc eax
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm sub eax, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 2
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm sub dword ptr [ebp - 0x88], 0x10
  _asm jmp L004e2e37
L004e2fcf:
  _asm jmp L004e3159
L004e2fd4:
  _asm mov dword ptr [ebp - 0x90], 0
  _asm jmp L004e2fe9
L004e2fe3:
  _asm inc dword ptr [ebp - 0x90]
L004e2fe9:
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm cmp dword ptr [ebp - 0x70], eax
  _asm jle L004e3037
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004111c0
  _asm add esp, 8
  _asm cmp eax, dword ptr [ebp - 0x7c]
  _asm jle L004e3032
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004111c0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c], eax
L004e3032:
  _asm jmp L004e2fe3
L004e3037:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub edx, edx
  _asm div ecx
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm cmp eax, dword ptr [ebp - 0x7c]
  _asm je L004e306c
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub edx, edx
  _asm div ecx
  _asm lea eax, [eax + eax*4 + 5]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0x7c], eax
L004e306c:
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub edx, edx
  _asm div ecx
  _asm mov dword ptr [ebp - 0x7c], eax
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub edx, edx
  _asm div ecx
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm cmp eax, dword ptr [ebp - 0x7c]
  _asm je L004e30aa
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub edx, edx
  _asm div ecx
  _asm lea eax, [eax + eax*4 + 5]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0x7c], eax
L004e30aa:
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm cmp eax, 1
  _asm ja L004e30bb
  _asm mov eax, 1
L004e30bb:
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0x8c], eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm mov dword ptr [ebp - 0x88], eax
  _asm mov dword ptr [ebp - 0x80], 0xfd
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x90], 0
  _asm jmp L004e30f8
L004e30f2:
  _asm inc dword ptr [ebp - 0x90]
L004e30f8:
  _asm cmp dword ptr [ebp - 0x90], 0xb
  _asm jge L004e3159
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm add eax, 0x1e
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm inc eax
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm sub eax, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm imul eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm add eax, 2
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm sub dword ptr [ebp - 0x88], 0x19
  _asm jmp L004e30f2
L004e3159:
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm inc eax
  _asm push eax
  _asm push 0x23f
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm add eax, 0x1e
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm add eax, 0x1e
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm sub eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm add eax, 0x1e
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x90], 0
  _asm jmp L004e31b2
L004e31ac:
  _asm inc dword ptr [ebp - 0x90]
L004e31b2:
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm cmp dword ptr [ebp - 0x70], eax
  _asm jle L004e32c5
  _asm cmp dword ptr DAT_0069c998, 0
  _asm jne L004e320f
  _asm mov eax, 0xf
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp - 0x90]
  _asm mov ebx, edx
  _asm shl edx, 3
  _asm sub edx, ebx
  _asm shl edx, 2
  _asm movsx ecx, word ptr [edx + ecx*4 + 0x69f3e2]
  _asm sub eax, ecx
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0x74], eax
  _asm jmp L004e3241
L004e320f:
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004111c0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x84], eax
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm imul eax, dword ptr [ebp - 0x84]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 0x8c]
  _asm mov dword ptr [ebp - 0x74], eax
L004e3241:
  _asm push 0xbc
  _asm push 0xca
  _asm push 0xdc
  _asm push 0xc
  _asm push 8
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm neg eax
  _asm push eax
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x3c
  _asm push eax
  _asm call FUN_0047c3e0
  _asm add esp, 0x24
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm add eax, 0x7cc
  _asm push eax
  _asm push 0x71aa94
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x168
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x43
  _asm push eax
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call FUN_00403950
  _asm add esp, 0x10
  _asm jmp L004e31ac
L004e32c5:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1062
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm push 0
  _asm push 0x190
  _asm push 0x12c
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm cmp dword ptr DAT_0069c998, 0
  _asm jne L004e335f
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1063
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm push 0
  _asm push 0x46
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004e3399
L004e335f:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1064
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm push 0
  _asm push 0x46
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004e3399:
  ;
}
