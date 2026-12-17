// MATCH: exact
// Oracle function at virtual address 0x004ea070. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern int DAT_0069cf0c;
extern int DAT_0069eb24;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00716120;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00403d00();
int FUN_00407d40();
int FUN_004087b0();
int FUN_0040bd30();
int FUN_0040d810();
int sprintf();
int strcpy();

int FUN_004ea070()
{
  unsigned char local_pad[164];

  _asm mov dword ptr [ebp - 0x8c], 0
  _asm mov dword ptr [ebp - 0x80], 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, 0x10
  _asm jne L004ea0ac
  _asm push 0x3b
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm jmp L004ea0b6
L004ea0ac:
  _asm push 0x53
  _asm call FUN_0040bd30
  _asm add esp, 4
L004ea0b6:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L004ea10f
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1bbf
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x90], 0x6dace0
  _asm movsx eax, word ptr DAT_00716120
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004ea14f
L004ea10f:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1bc0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x94], 0x6dace0
  _asm movsx eax, word ptr DAT_00716120
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L004ea14f:
  _asm push 0
  _asm push 0
  _asm push 0xa
  _asm push 0x37
  _asm push 0x27
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_0040d810
  _asm add esp, 0x18
  _asm push 0
  _asm push 0
  _asm push 0xe0
  _asm push 0x35
  _asm push 0x25
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_0040d810
  _asm add esp, 0x18
  _asm mov dword ptr [ebp - 0x7c], 0x41
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x98], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x9c], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0xc9
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L004ea254
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1bc1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa0], 0x6dace0
  _asm push 0
  _asm push 0x5e
  _asm push 0x1b6
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm jmp L004ea291
L004ea254:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1bc2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa4], 0x6dace0
  _asm push 0
  _asm push 0x5e
  _asm push 0x1b6
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
L004ea291:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x88], 1
  _asm jmp L004ea2ad
L004ea2a7:
  _asm inc dword ptr [ebp - 0x88]
L004ea2ad:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm inc eax
  _asm cmp eax, dword ptr [ebp - 0x88]
  _asm jle L004ea30e
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm push 0x71b0c8
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x6a
  _asm mov ebx, dword ptr [ebp - 0x88]
  _asm shl ebx, 4
  _asm add ebx, 0x137
  _asm push 0
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004ea2a7
L004ea30e:
  _asm mov eax, dword ptr DAT_0069c998
  _asm mov dword ptr [ebp - 0x88], eax
  _asm jmp L004ea324
L004ea31e:
  _asm inc dword ptr [ebp - 0x88]
L004ea324:
  _asm mov eax, dword ptr DAT_0069c998
  _asm add eax, 0x10
  _asm cmp eax, dword ptr [ebp - 0x88]
  _asm jle L004ea665
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm cmp dword ptr DAT_0069c99c, eax
  _asm jle L004ea665
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ax, word ptr [eax*4 + 0x6b7430]
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov eax, dword ptr [eax*4 + 0x6b7430]
  _asm shr eax, 0x10
  _asm and eax, 0xffff
  _asm mov dword ptr [ebp - 0x70], eax
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm shl eax, 4
  _asm add eax, 0x78
  _asm mov dword ptr [ebp - 0x84], eax
  _asm cmp dword ptr [ebp - 0x80], 0
  _asm je L004ea3a6
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm cmp dword ptr DAT_0069c998, eax
  _asm jne L004ea3c1
L004ea3a6:
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm inc eax
  _asm push eax
  _asm push 0x71b0cc
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004ea3d2
L004ea3c1:
  _asm push 0x71b0d4
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004ea3d2:
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov eax, dword ptr [eax*4 + 0x6b7434]
  _asm shr eax, 0x10
  _asm and eax, 0xffff
  _asm cmp eax, dword ptr [ebp - 0x70]
  _asm jne L004ea3fc
  _asm mov dword ptr [ebp - 0x80], 1
  _asm jmp L004ea403
L004ea3fc:
  _asm mov dword ptr [ebp - 0x80], 0
L004ea403:
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm cmp eax, 0xe
  _asm jge L004ea477
  _asm mov eax, dword ptr [ebp - 8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004ea477
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm jmp L004ea47e
L004ea477:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L004ea47e:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm add eax, 0x16
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm push 0xc9
  _asm mov eax, dword ptr [ebp - 8]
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
  _asm mov dword ptr [ebp - 0x74], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L004ea52d
L004ea52a:
  _asm inc dword ptr [ebp - 4]
L004ea52d:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jle L004ea65a
  _asm movsx eax, word ptr DAT_0069eb24
  _asm cmp eax, dword ptr [ebp - 4]
  _asm jg L004ea563
  _asm push 0x71b0d8
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L004ea623
L004ea563:
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L004ea594
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax + ecx + 0x6adb6d]
  _asm mov byte ptr [ebp - 0x78], al
  _asm jmp L004ea5b9
L004ea594:
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax + ecx + 0x6adb5c]
  _asm and eax, 0xff
  _asm inc eax
  _asm mov byte ptr [ebp - 0x78], al
L004ea5b9:
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x71b0dc
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov al, byte ptr [eax + ecx + 0x6adb5c]
  _asm and eax, 0xff
  _asm inc eax
  _asm mov byte ptr [ebp - 0x78], al
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x78]
  _asm test eax, eax
  _asm je L004ea612
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x78]
  _asm cmp eax, 0x100
  _asm jne L004ea623
L004ea612:
  _asm push 0x71b0e0
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004ea623:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 4]
  _asm shl ebx, 4
  _asm add ebx, 0x147
  _asm push 0
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x6c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004ea52a
L004ea65a:
  _asm inc dword ptr [ebp - 0x8c]
  _asm jmp L004ea31e
L004ea665:
  ;
}
