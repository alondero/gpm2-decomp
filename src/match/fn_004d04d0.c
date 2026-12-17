// MATCH: exact
// Oracle function at virtual address 0x004d04d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006adb1e;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00716120;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_00477ad0();
int FUN_004a6370();
int FUN_004cff40();
int FUN_004d0030();
int sprintf();
int strcat();
int strcpy();

int FUN_004d04d0()
{
  unsigned char local_pad[536];

  _asm mov dword ptr [ebp - 0x1d0], 0x26
  _asm mov dword ptr [ebp - 0x1d4], 0x50
  _asm movsx eax, word ptr DAT_00716120
  _asm mov dword ptr [ebp - 0x1cc], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm mov dword ptr [ebp - 0x1e0], eax
  _asm mov dword ptr [ebp - 4], 0
  _asm push 0x51
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1e8], 0
  _asm jmp L004d0530
L004d052a:
  _asm inc dword ptr [ebp - 0x1e8]
L004d0530:
  _asm cmp dword ptr [ebp - 0x1e8], 4
  _asm jge L004d0583
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 4]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jbe L004d057e
  _asm mov eax, dword ptr [ebp - 0x1e8]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004cff40
  _asm add esp, 8
  _asm add dword ptr [ebp - 4], eax
L004d057e:
  _asm jmp L004d052a
L004d0583:
  _asm mov dword ptr [ebp - 0x1ec], 0
  _asm mov dword ptr [ebp - 0x1e8], 0
  _asm jmp L004d05a2
L004d059c:
  _asm inc dword ptr [ebp - 0x1e8]
L004d05a2:
  _asm cmp dword ptr [ebp - 0x1e8], 3
  _asm jge L004d05ea
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x1e8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm cmp eax, dword ptr [ebp - 0x1e0]
  _asm jge L004d05e5
  _asm inc dword ptr [ebp - 0x1ec]
L004d05e5:
  _asm jmp L004d059c
L004d05ea:
  _asm cmp dword ptr [ebp - 4], 0
  _asm jne L004d0603
  _asm mov dword ptr [ebp - 0x1d8], 0
  _asm jmp L004d062c
L004d0603:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69f4ec]
  _asm sub edx, edx
  _asm div dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 0x1d8], eax
L004d062c:
  _asm mov eax, dword ptr [ebp - 0x1ec]
  _asm mov ecx, dword ptr [ebp - 0x1d8]
  _asm cmp eax, ecx
  _asm jl L004d0642
  _asm mov eax, ecx
L004d0642:
  _asm mov dword ptr [ebp - 0x1d8], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm cmp dword ptr [eax + 0x69def6], 0
  _asm jne L004d06c1
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26e7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1f0], 0x6dace0
  _asm push 4
  _asm push 0x3f
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x1f0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004d06fb
L004d06c1:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26e6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1f4], 0x6dace0
  _asm push 4
  _asm push 0x3f
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x1f4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d06fb:
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x270a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1f8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1f8]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm push 0
  _asm push 0x52
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x1d4], 0x8f
  _asm mov dword ptr [ebp - 0x1e8], 0
  _asm jmp L004d0776
L004d0770:
  _asm inc dword ptr [ebp - 0x1e8]
L004d0776:
  _asm cmp dword ptr [ebp - 0x1e8], 3
  _asm jge L004d0a6f
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x1e8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm cmp eax, dword ptr [ebp - 0x1e0]
  _asm jge L004d07e6
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jge L004d0813
L004d07e6:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x1e8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm cmp eax, -1
  _asm jne L004d081a
L004d0813:
  _asm mov byte ptr DAT_006dd4f8, 0xe0
L004d081a:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x1e8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm test eax, eax
  _asm jl L004d08b0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26ea
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1fc], 0x6dace0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x1e8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm add eax, 0x7cc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1fc]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004d08eb
L004d08b0:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26ec
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x200], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x200]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004d08eb:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm add eax, 5
  _asm push eax
  _asm push 0xaa
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0x1e8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x6b4808]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004d09de
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69def0]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69e890
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push 0x719a04
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call strcat
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1770
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x204], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x204]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call strcat
  _asm add esp, 8
  _asm jmp L004d0a20
L004d09de:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26eb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x208], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x208]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr DAT_006dd4f8, 0xe0
L004d0a20:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm add eax, 0x26
  _asm push eax
  _asm push 0xaa
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_006f7344
  _asm push eax
  _asm push 0x1e
  _asm push 0x80
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm add eax, 0xa
  _asm push eax
  _asm push 0x28
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm add dword ptr [ebp - 0x1d4], 0x48
  _asm jmp L004d0770
L004d0a6f:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jl L004d0aac
  _asm mov eax, dword ptr [ebp - 0x1e0]
  _asm mov dword ptr [ebp - 0x1e4], eax
  _asm jmp L004d0adb
L004d0aac:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69eb66]
  _asm and eax, 0xffff
  _asm sub eax, 0x7cc
  _asm mov dword ptr [ebp - 0x1e4], eax
L004d0adb:
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm mov dword ptr [ebp - 0x1d4], 0x15e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x20c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm push eax
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x20c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add eax, 5
  _asm mov dword ptr [ebp - 0x1d0], eax
  _asm push 1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004d0030
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x1dc], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x210], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1dc]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm add eax, 0x7cc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x210]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm mov eax, dword ptr [eax + 0x69def6]
  _asm mov dword ptr [ebp - 0x1dc], eax
  _asm cmp dword ptr [ebp - 0x1dc], 0
  _asm jne L004d0c41
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x214], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x214]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
  _asm jmp L004d0c8c
L004d0c41:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x218], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x1dc]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x218]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L004d0c8c:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm add eax, 0x10
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm push eax
  _asm lea eax, [ebp - 0x1c8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d0cae:
  ;
}
