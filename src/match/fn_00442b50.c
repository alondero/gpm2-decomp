// MATCH: exact
// Oracle function at virtual address 0x00442b50. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_006973d8;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_00443160();
int FUN_00443340();
int FUN_0044d6a0();
int FUN_004a6290();
int FUN_004a63f0();
int FUN_004a6420();
int sprintf();
int strcpy();
int strncmp();

int FUN_00442b50()
{
  unsigned char local_pad[180];

  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm mov dword ptr [ebp - 0x88], eax
  _asm mov ecx, 5
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm cdq
  _asm idiv ecx
  _asm lea eax, [edx + edx*8]
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x21
  _asm mov dword ptr [ebp - 0x8c], eax
  _asm mov ecx, 5
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm cdq
  _asm idiv ecx
  _asm and eax, 3
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x32
  _asm mov dword ptr [ebp - 0x90], eax
  _asm mov dword ptr [ebp - 0x94], 0
  _asm mov dword ptr [ebp - 0x9c], 0x66
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm add dword ptr [ebp - 0x9c], 0x20
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x9c], 0x20
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b6604]
  _asm mov eax, dword ptr [eax*4 + 0x71e800]
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x9c], 0x20
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x32
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa4], 0x6dace0
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x64
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L00442d2c
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b6652]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b6650]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b664e]
  _asm push eax
  _asm push 0x717188
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm jmp L00442d40
L00442d2c:
  _asm push 0x717198
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L00442d40:
  _asm add dword ptr [ebp - 0x9c], 0x20
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa8], 0x6dace0
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x1e
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L00442e00
  _asm add dword ptr [ebp - 0x9c], 0x10
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x64
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm jmp L00442e27
L00442e00:
  _asm add dword ptr [ebp - 0x9c], 0x10
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm push 0x7171a0
  _asm call FUN_00443340
  _asm add esp, 0x14
L00442e27:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x1e
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L00442edc
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b660c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b660a]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b6608]
  _asm push eax
  _asm push 0x7171a8
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm jmp L00442ef0
L00442edc:
  _asm push 0x7171b8
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L00442ef0:
  _asm add dword ptr [ebp - 0x9c], 0x20
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x1e
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L00442fb0
  _asm add dword ptr [ebp - 0x9c], 0x10
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax*4 + 0x6b65f0]
  _asm add eax, 0x1e
  _asm push eax
  _asm call FUN_00443340
  _asm add esp, 0x14
  _asm jmp L00442fd7
L00442fb0:
  _asm add dword ptr [ebp - 0x9c], 0x10
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm push 0x7171c0
  _asm call FUN_00443340
  _asm add esp, 0x14
L00442fd7:
  _asm movsx eax, word ptr DAT_00645d02
  _asm test eax, eax
  _asm jne L00443082
  _asm mov dword ptr [ebp - 0x98], 0
  _asm jmp L00442ffb
L00442ff5:
  _asm inc dword ptr [ebp - 0x98]
L00442ffb:
  _asm cmp dword ptr [ebp - 0x98], 0x10
  _asm jge L0044304f
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm movsx eax, word ptr [eax*4 + 0x6b6604]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x98]
  _asm movsx ecx, word ptr [ecx*2 + 0x69cf0e]
  _asm shl ecx, 2
  _asm mov eax, dword ptr [ecx + eax*4 + 0x7168d8]
  _asm add eax, dword ptr [ebp - 0x94]
  _asm mov dword ptr [ebp - 0x94], eax
  _asm jmp L00442ff5
L0044304f:
  _asm add dword ptr [ebp - 0x9c], 0x30
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm push 0x7171c8
  _asm call FUN_004a6290
  _asm add esp, 0x18
  _asm jmp L00443131
L00443082:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006973d8
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00443160
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x129a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm push 0x7d0
  _asm push 0x7171cc
  _asm call FUN_004a6420
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm push 0x7171d0
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm lea eax, [ebp - 0x84]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x9c], 0x20
  _asm push 0x700
  _asm push 0x6a
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm push 0x1f4
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm push 0x7171d4
  _asm call FUN_004a6290
  _asm add esp, 0x18
L00443131:
  _asm cmp dword ptr [ebp + 8], 0
  _asm je L00443154
  _asm push 0x172
  _asm push 0x96
  _asm push 0x37
  _asm push 0x1d6
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L00443154:
  ;
}
