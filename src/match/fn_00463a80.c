// MATCH: exact
// Oracle function at virtual address 0x00463a80. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006909da;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern int DAT_006b7414;
extern int DAT_006be6f4;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006e5738;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00406770();
int FUN_00406e20();
int FUN_00407470();
int FUN_0044d760();
int FUN_00450270();
int FUN_00463ea0();
int FUN_00464470();
int FUN_004644d0();
int FUN_00475390();
int FUN_00476d50();
int FUN_004a63f0();
int FUN_004de2e0();
int FUN_004e5950();
int FUN_004e80b0();
int sprintf();
int strcpy();

int FUN_00463a80()
{
  unsigned char local_pad[228];

  _asm mov eax, dword ptr DAT_00715090
  _asm mov dword ptr [ebp - 0xe4], eax
  _asm jmp L00463e83
L00463a9c:
  _asm push 0
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm jmp L00463e95
L00463aab:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00463ad3
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr DAT_0069c99c, eax
  _asm jmp L00463ae6
L00463ad3:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr DAT_0069c99c, eax
L00463ae6:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006909da
  _asm cmp eax, 1
  _asm jne L00463b0a
  _asm push 0
  _asm call FUN_00406770
  _asm add esp, 4
  _asm call FUN_004644d0
  _asm jmp L00463e95
L00463b0a:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00464470
  _asm add esp, 0xc
  _asm cmp eax, 1
  _asm jne L00463cc1
  _asm push 4
  _asm call FUN_00406770
  _asm add esp, 4
  _asm cmp dword ptr DAT_00695f00, 0x459110
  _asm jne L00463b6b
  _asm mov eax, dword ptr DAT_0069c99c
  _asm sub eax, 0x13
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00476d50
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm jmp L00463bd6
L00463b6b:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2 - 3]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm sar eax, 3
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm cmp dword ptr DAT_0069c99c, 0xf
  _asm jne L00463bd6
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2 - 6]
  _asm mov eax, dword ptr [eax*2 + 0x6b2250]
  _asm sar eax, 3
  _asm mov dword ptr [ebp - 0xd0], eax
L00463bd6:
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm mov dword ptr DAT_006b7414, eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f38
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6dace0
  _asm mov eax, dword ptr DAT_006b7414
  _asm push eax
  _asm push 0x717ad8
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0
  _asm push 0x140
  _asm push 0xaf
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x12f5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm push 0x6dd500
  _asm call strcpy
  _asm add esp, 8
  _asm mov dword ptr DAT_006e5738, 0x6e
  _asm push 1
  _asm push 0
  _asm call FUN_00450270
  _asm add esp, 8
  _asm push 1
  _asm push 1
  _asm call FUN_00450270
  _asm add esp, 8
  _asm mov dword ptr DAT_006be6f4, 0x464030
  _asm call FUN_00407470
  _asm jmp L00463e79
L00463cc1:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00463ea0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L00463d89
  _asm push 4
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0x28
  _asm call FUN_004e5950
  _asm add esp, 0xc
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f624]
  _asm and eax, 0xffff
  _asm mov ecx, eax
  _asm shl eax, 5
  _asm sub eax, ecx
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 3
  _asm add eax, 0x186a0
  _asm mov dword ptr [ebp - 4], eax
  _asm mov ecx, 0x3e8
  _asm mov eax, dword ptr [ebp - 4]
  _asm sub edx, edx
  _asm div ecx
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0x27
  _asm call FUN_004e5950
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 4]
  _asm neg eax
  _asm push eax
  _asm push 0x18
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 0x475710
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x20
  _asm call FUN_004e80b0
  _asm add esp, 0xc
  _asm jmp L00463e5a
L00463d89:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1f39
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c994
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
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm push 0x21
  _asm call FUN_004e5950
  _asm add esp, 0xc
  _asm push -1
  _asm push 8
  _asm push 0
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x10
L00463e5a:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc word ptr [eax*4 + 0x69f624]
L00463e79:
  _asm jmp L00463e95
  _asm jmp L00463e95
L00463e83:
  _asm cmp dword ptr [ebp - 0xe4], 0
  _asm je L00463a9c
  _asm jmp L00463aab
L00463e95:
  ;
}
