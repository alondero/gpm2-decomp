// MATCH: exact
// Oracle function at virtual address 0x004771b0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_006dc7e0;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_007208a0;
int FUN_00407a50();
int FUN_00409dc0();
int FUN_0040d630();
int FUN_0044d6a0();
int FUN_0044d760();
int FUN_00450ad0();
int FUN_004752c0();
int FUN_004757b0();
int FUN_00477030();
int FUN_004777f0();
int FUN_00477b50();
int FUN_004a6370();
int sprintf();

int FUN_004771b0()
{
  unsigned char local_pad[260];

  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr [ebp - 0x104], eax
  _asm jmp L004777b1
L004771cc:
  _asm push 0
  _asm call FUN_00409dc0
  _asm add esp, 4
  _asm jmp L004777dd
L004771db:
  _asm cmp dword ptr DAT_0069c994, -1
  _asm jne L00477255
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xcc], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1edf
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L0047769f
L00477255:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ec10]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jle L004772ed
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1edd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm jmp L0047769f
L004772ed:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1ee0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm mov eax, 6
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb50]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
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
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6e8a00
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 6
  _asm jne L0047769f
  _asm mov eax, 6
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb50]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm push eax
  _asm push 0x16
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004752c0
  _asm add esp, 0xc
  _asm mov eax, 6
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb50]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm cmp eax, dword ptr [ecx*4 + 0x69f4ec]
  _asm jae L0047762d
  _asm mov eax, 6
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69eb50]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 4
  _asm neg eax
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00407a50
  _asm add esp, 8
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004777f0
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004775b6
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1ee1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov edx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [edx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, edx
  _asm mov ax, word ptr [eax*4 + 0x69f626]
  _asm and eax, 0xffff
  _asm mov edx, 1
  _asm mov cl, byte ptr DAT_0069c994
  _asm shl edx, cl
  _asm or eax, edx
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov word ptr [ecx*4 + 0x69f626], ax
  _asm jmp L00477628
L004775b6:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x25ee
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm call FUN_00477b50
  _asm jmp L004777dd
L00477628:
  _asm jmp L00477695
L0047762d:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1ede
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b6a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L00477695:
  _asm push 1
  _asm call FUN_0040d630
  _asm add esp, 4
L0047769f:
  _asm jmp L004777dd
L004776a4:
  _asm call FUN_004757b0
  _asm jmp L004777dd
L004776ae:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L004776d7
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0xfc], eax
  _asm jmp L004776eb
L004776d7:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0xfc], eax
L004776eb:
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm cmp dword ptr DAT_0069c994, eax
  _asm je L004777a2
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L00477726
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0x100], eax
  _asm jmp L0047773a
L00477726:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0x100], eax
L0047773a:
  _asm cmp dword ptr [ebp - 0x100], 0x64
  _asm jge L004777a2
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L0047776f
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr DAT_0069c994, eax
  _asm jmp L00477782
L0047776f:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr DAT_0069c994, eax
L00477782:
  _asm call FUN_00477030
  _asm push 0x100
  _asm push 0x140
  _asm push 0x6e
  _asm push 0x32
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L004777a7
L004777a2:
  _asm call FUN_00450ad0
L004777a7:
  _asm jmp L004777dd
  _asm jmp L004777dd
L004777b1:
  _asm cmp dword ptr [ebp - 0x104], 0
  _asm je L004771cc
  _asm cmp dword ptr [ebp - 0x104], 1
  _asm je L004771db
  _asm cmp dword ptr [ebp - 0x104], 2
  _asm je L004776a4
  _asm jmp L004776ae
L004777dd:
  ;
}
