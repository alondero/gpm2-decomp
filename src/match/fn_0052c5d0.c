// MATCH: exact
// Oracle function at virtual address 0x0052c5d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00645d00;
extern int DAT_0066d24e;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_0067d9d6;
extern int DAT_0067d9d8;
extern int DAT_00695f00;
extern int DAT_006dd4f8;
extern int DAT_006e8ef0;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004037b0();
int FUN_004039a0();
int FUN_00407d40();
int FUN_004087b0();
int FUN_004091c0();
int FUN_0044d6a0();
int FUN_0044ff50();
int FUN_00476150();
int FUN_0049d850();
int FUN_004a0a20();
int FUN_0051ef20();
int FUN_00520450();
int sprintf();
int strcpy();

int FUN_0052c5d0()
{
  unsigned char local_pad[196];

  _asm mov dword ptr [ebp - 0x18], 0xf
  _asm mov dword ptr [ebp - 0x14], 0x23
  _asm mov dword ptr [ebp - 0x10], 0x69
  _asm mov dword ptr [ebp - 0xc], 0xa2
  _asm mov dword ptr [ebp - 8], 0xd8
  _asm mov dword ptr [ebp - 0xa4], 1
  _asm movsx eax, word ptr DAT_0067d9d6
  _asm test eax, eax
  _asm jne L0052c61d
  _asm jmp L0052d80e
L0052c61d:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xb
  _asm jne L0052c63d
  _asm cmp dword ptr DAT_00695f00, 0x52c400
  _asm je L0052c642
L0052c63d:
  _asm jmp L0052d80e
L0052c642:
  _asm mov dword ptr [ebp - 0x98], 0
  _asm jmp L0052c657
L0052c651:
  _asm inc dword ptr [ebp - 0x98]
L0052c657:
  _asm cmp dword ptr [ebp - 0x98], 2
  _asm jge L0052ce83
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm movsx eax, word ptr [eax*2 + 0x67d9d0]
  _asm mov dword ptr [ebp - 0xa0], eax
  _asm cmp dword ptr [ebp - 0xa0], -1
  _asm je L0052ce7e
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov word ptr DAT_00645d00, ax
  _asm movsx eax, word ptr DAT_00645d00
  _asm test eax, eax
  _asm jl L0052c6c7
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm call FUN_0051ef20
  _asm add esp, 4
  _asm test eax, eax
  _asm je L0052c6c7
  _asm mov dword ptr [ebp - 0xa4], 1
  _asm jmp L0052c6d1
L0052c6c7:
  _asm mov dword ptr [ebp - 0xa4], 0
L0052c6d1:
  _asm test byte ptr [ebp + 8], 1
  _asm je L0052c81a
  _asm push 0x3c
  _asm call FUN_0044ff50
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov dword ptr [ebp - 0x80], 0x148
  _asm cmp dword ptr [ebp - 0x98], 1
  _asm sbb eax, eax
  _asm and eax, 0xffffff3a
  _asm add eax, 0x1c2
  _asm dec eax
  _asm mov dword ptr [ebp - 0x7c], eax
  _asm push 0x19
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm mov ecx, dword ptr [ebp - 0x78]
  _asm shl ecx, 6
  _asm sub eax, dword ptr [ecx + 0x692f78]
  _asm mov dword ptr [ebp - 0x74], eax
  _asm cmp dword ptr [ebp - 0xa4], 0
  _asm je L0052c7f6
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x6e]
  _asm add eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x70]
  _asm add eax, dword ptr [ebp - 0x7c]
  _asm add eax, 0x3c
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm push 0x680420
  _asm push 0x15
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x72]
  _asm add eax, dword ptr [ebp - 0x7c]
  _asm add eax, 0x78
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
L0052c7f6:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052c81a
  _asm push 0x19
  _asm push 0xb4
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052c81a:
  _asm mov dword ptr [ebp - 0x80], 0x130
  _asm cmp dword ptr [ebp - 0x98], 0
  _asm jne L0052c83a
  _asm mov dword ptr [ebp - 0x7c], 0xfc
  _asm jmp L0052c841
L0052c83a:
  _asm mov dword ptr [ebp - 0x7c], 0x1c2
L0052c841:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm test byte ptr [ebp + 8], 4
  _asm je L0052c98e
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm cmp eax, 1
  _asm jg L0052c87e
  _asm mov eax, 1
L0052c87e:
  _asm mov dword ptr [ebp - 0x50], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm cmp eax, ecx
  _asm jl L0052c8b0
  _asm mov eax, ecx
L0052c8b0:
  _asm mov dword ptr [ebp - 0x78], eax
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x71c5e8
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0x11
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xa4], 0
  _asm je L0052c970
  _asm push 0x1c
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1e]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x11
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm add eax, 0x15
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm add eax, 3
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0x7c]
  _asm add ebx, 0x32
  _asm push 0
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052c970:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052c98e
  _asm push 0x12
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052c98e:
  _asm add dword ptr [ebp - 0x7c], 0x3c
  _asm test byte ptr [ebp + 8], 0x10
  _asm je L0052cb0f
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm movsx ecx, byte ptr [ecx + edx + 0x7f]
  _asm cmp eax, ecx
  _asm jle L0052ca1a
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x7f]
  _asm movsx ecx, word ptr DAT_00645d00
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x7e], al
L0052ca1a:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7e]
  _asm cmp eax, 0x64
  _asm jl L0052ca46
  _asm mov eax, 0x64
L0052ca46:
  _asm test eax, eax
  _asm jg L0052ca50
  _asm xor eax, eax
L0052ca50:
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x71c5f0
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x11
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xa4], 0
  _asm je L0052caf1
  _asm push 0x1c
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x7f]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x11
  _asm push 0x1d
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm add eax, 0x16
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm add eax, 3
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0x7c]
  _asm add ebx, 0x32
  _asm push 0
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052caf1:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052cb0f
  _asm push 0x12
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052cb0f:
  _asm add dword ptr [ebp - 0x7c], 0x3c
  _asm test byte ptr [ebp + 8], 8
  _asm je L0052cc1e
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
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, byte ptr [eax + ecx + 0x519]
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm cmp eax, 0x64
  _asm jl L0052cb7c
  _asm mov eax, 0x64
L0052cb7c:
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x71c5f4
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x11
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0xa4], 0
  _asm je L0052cc00
  _asm push 0x1c
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm push 0x11
  _asm push 0x21
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm add eax, 0x13
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm add eax, 3
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0x7c]
  _asm add ebx, 0x32
  _asm push 0
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052cc00:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052cc1e
  _asm push 0x12
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052cc1e:
  _asm test byte ptr [ebp + 8], 0x40
  _asm je L0052ce7e
  _asm mov dword ptr [ebp - 0x80], 0x11d
  _asm cmp dword ptr [ebp - 0x98], 0
  _asm jne L0052cc48
  _asm mov dword ptr [ebp - 0x7c], 0x196
  _asm jmp L0052cc4f
L0052cc48:
  _asm mov dword ptr [ebp - 0x7c], 0x257
L0052cc4f:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0x10
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8e
  _asm je L0052ccbf
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L0052ccdb
L0052ccbf:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm push 0x71c5fc
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052ce5d
L0052ccdb:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 4
  _asm jl L0052ccfb
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L0052cd17
L0052ccfb:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm push 0x71c600
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052ce5d
L0052cd17:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L0052cd5c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm push 0x71c604
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052ce5d
L0052cd5c:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L0052cdd7
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm je L0052cdd7
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm jne L0052cdf3
L0052cdd7:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm push 0x71c608
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052ce5d
L0052cdf3:
  _asm movsx eax, word ptr DAT_00645d00
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm movsx ecx, word ptr DAT_0066d24e
  _asm add eax, ecx
  _asm mov dword ptr [ebp - 0x78], eax
  _asm cmp dword ptr [ebp - 0x78], 9
  _asm jge L0052ce46
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm jmp L0052ce5d
L0052ce46:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
L0052ce5d:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052ce7e
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm sub eax, 2
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052ce7e:
  _asm jmp L0052c651
L0052ce83:
  _asm test byte ptr [ebp + 9], 1
  _asm je L0052cf20
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm mov dword ptr [ebp - 0x80], 0xf
  _asm mov dword ptr [ebp - 0x78], 0
  _asm jmp L0052ceaa
L0052cea7:
  _asm inc dword ptr [ebp - 0x78]
L0052ceaa:
  _asm cmp dword ptr [ebp - 0x78], 5
  _asm jge L0052ceff
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm add eax, 0x3ace
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052cea7
L0052ceff:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052cf20
  _asm push 0x10
  _asm push 0xc8
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052cf20:
  _asm test byte ptr [ebp + 8], 2
  _asm je L0052d80e
  _asm push 0x190
  _asm push 0xe6
  _asm push 0x20
  _asm push 0xb
  _asm call FUN_0049d850
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_0067d9d8
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov dword ptr [ebp - 0x80], 0x1d
  _asm push 0
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x90], eax
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L0052cfe1
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2 - 3]
  _asm mov ecx, dword ptr [ebp - 0x90]
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea eax, [ecx + eax*4]
  _asm add eax, 0x662c80
  _asm lea ecx, [ebp - 0x70]
  _asm mov edx, dword ptr [eax]
  _asm mov dword ptr [ecx], edx
  _asm mov edx, dword ptr [eax + 4]
  _asm mov dword ptr [ecx + 4], edx
  _asm mov eax, dword ptr [eax + 8]
  _asm mov dword ptr [ecx + 8], eax
  _asm jmp L0052cfff
L0052cfe1:
  _asm mov word ptr [ebp - 0x68], 0
  _asm mov ax, word ptr [ebp - 0x68]
  _asm mov word ptr [ebp - 0x6a], ax
  _asm mov ax, word ptr [ebp - 0x6a]
  _asm mov word ptr [ebp - 0x6c], ax
  _asm mov ax, word ptr [ebp - 0x6c]
  _asm mov word ptr [ebp - 0x6e], ax
L0052cfff:
  _asm mov dword ptr [ebp - 0x9c], 0
  _asm jmp L0052d01b
L0052d00e:
  _asm inc dword ptr [ebp - 0x9c]
  _asm inc dword ptr [ebp - 0x78]
  _asm add dword ptr [ebp - 0x80], 0xf
L0052d01b:
  _asm cmp dword ptr [ebp - 0x9c], 0x1a
  _asm jge L0052d7ee
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm call FUN_004a0a20
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x64], eax
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm cmp eax, dword ptr [ebp - 0x78]
  _asm jne L0052d0e5
  _asm mov eax, dword ptr [ebp - 0x64]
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
  _asm je L0052d0bf
  _asm mov eax, dword ptr [ebp - 0x64]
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
  _asm jne L0052d0ce
L0052d0bf:
  _asm mov dword ptr [ebp - 0xb0], 1
  _asm jmp L0052d0d8
L0052d0ce:
  _asm mov dword ptr [ebp - 0xb0], 0
L0052d0d8:
  _asm cmp dword ptr [ebp - 0xb0], 0
  _asm jne L0052d0ea
L0052d0e5:
  _asm jmp L0052d7ee
L0052d0ea:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov dword ptr [ebp - 0x50], eax
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, dword ptr [ebp - 0x9c]
  _asm mov word ptr [ecx*2 + 0x67d9da], ax
  _asm mov eax, dword ptr [ebp - 0x50]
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
  _asm jne L0052d166
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm jmp L0052d19e
L0052d166:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L0052d197
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm jmp L0052d19e
L0052d197:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L0052d19e:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_00520450
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x64]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb30]
  _asm and eax, 0xff
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69e0f0
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm push eax
  _asm push 0x71c60c
  _asm lea eax, [ebp - 0x8c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm jne L0052d2f3
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c00
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c01
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052d7e9
L0052d2f3:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm inc eax
  _asm push eax
  _asm call FUN_004037b0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L0052d381
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2 - 3]
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea eax, [ecx + eax*4]
  _asm add eax, 0x662c80
  _asm lea ecx, [ebp - 0x5c]
  _asm mov edx, dword ptr [eax]
  _asm mov dword ptr [ecx], edx
  _asm mov edx, dword ptr [eax + 4]
  _asm mov dword ptr [ecx + 4], edx
  _asm mov eax, dword ptr [eax + 8]
  _asm mov dword ptr [ecx + 8], eax
  _asm jmp L0052d39f
L0052d381:
  _asm mov word ptr [ebp - 0x54], 0
  _asm mov ax, word ptr [ebp - 0x54]
  _asm mov word ptr [ebp - 0x56], ax
  _asm mov ax, word ptr [ebp - 0x56]
  _asm mov word ptr [ebp - 0x58], ax
  _asm mov ax, word ptr [ebp - 0x58]
  _asm mov word ptr [ebp - 0x5a], ax
L0052d39f:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x1a]
  _asm test eax, eax
  _asm jge L0052d3e8
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jg L0052d47c
L0052d3e8:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x8d
  _asm je L0052d47c
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x84
  _asm je L0052d47c
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x86
  _asm je L0052d47c
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x85
  _asm jne L0052d4cd
L0052d47c:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c01
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x71c610
  _asm lea eax, [ebp - 0x8c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0052d7b7
L0052d4cd:
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x87
  _asm jne L0052d580
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4f0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ee]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x4ea]
  _asm push eax
  _asm push 0x71c614
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L0052d7b7
L0052d580:
  _asm cmp dword ptr [ebp - 0x78], 0
  _asm jne L0052d5b4
  _asm movsx eax, word ptr [ebp - 0x68]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x6a]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x6c]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x6e]
  _asm push eax
  _asm push 0x71c628
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x18
  _asm jmp L0052d7b7
L0052d5b4:
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x21]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm jne L0052d73c
  _asm movsx eax, word ptr [ebp - 0x5a]
  _asm movsx ecx, word ptr [ebp - 0x6e]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0xa8], eax
  _asm movsx eax, word ptr [ebp - 0x58]
  _asm movsx ecx, word ptr [ebp - 0x6c]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x94], eax
  _asm movsx eax, word ptr [ebp - 0x56]
  _asm movsx ecx, word ptr [ebp - 0x6a]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 4], eax
  _asm movsx eax, word ptr [ebp - 0x54]
  _asm movsx ecx, word ptr [ebp - 0x68]
  _asm sub eax, ecx
  _asm mov dword ptr [ebp - 0x60], eax
L0052d636:
  _asm cmp dword ptr [ebp - 0x60], 0
  _asm jge L0052d64f
  _asm dec dword ptr [ebp - 4]
  _asm add dword ptr [ebp - 0x60], 0x3e8
  _asm jmp L0052d636
L0052d64f:
  _asm cmp dword ptr [ebp - 4], 0
  _asm jge L0052d668
  _asm dec dword ptr [ebp - 0x94]
  _asm add dword ptr [ebp - 4], 0x3c
  _asm jmp L0052d64f
L0052d668:
  _asm cmp dword ptr [ebp - 0x94], 0
  _asm jge L0052d687
  _asm add dword ptr [ebp - 0x94], 0x3c
  _asm dec dword ptr [ebp - 0xa8]
  _asm jmp L0052d668
L0052d687:
  _asm cmp dword ptr [ebp - 0xa8], 0
  _asm jge L0052d69f
  _asm inc dword ptr [ebp - 0xa8]
  _asm jmp L0052d687
L0052d69f:
  _asm cmp dword ptr [ebp - 0x94], 0x32
  _asm jle L0052d6fd
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c01
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x71c63c
  _asm lea eax, [ebp - 0x8c]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm jmp L0052d737
L0052d6fd:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm sub eax, 5
  _asm push eax
  _asm push 0x71c640
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm push 0x71c644
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
L0052d737:
  _asm jmp L0052d7b7
L0052d73c:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3adc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x21]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x64]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov cl, byte ptr [ecx + edx + 0x21]
  _asm and ecx, 0xff
  _asm sub eax, ecx
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L0052d7b7:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm lea eax, [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 4
  _asm push eax
  _asm lea eax, [ebp - 0x8c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0052d7e9:
  _asm jmp L0052d00e
L0052d7ee:
  _asm cmp dword ptr [ebp + 0xc], 0
  _asm je L0052d80e
  _asm push 0x190
  _asm push 0xe8
  _asm push 0x20
  _asm push 0xb
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
L0052d80e:
  ;
}
