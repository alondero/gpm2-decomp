// MATCH: exact
// Oracle function at virtual address 0x005185e0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00651b78;
extern int DAT_0066d26a;
extern int DAT_0066d26c;
extern int DAT_0066d408;
extern int DAT_0066dc37;
extern int DAT_0069c994;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_00411d80();
int FUN_0050b630();
int FUN_00527180();
int sprintf();

int FUN_005185e0()
{
  unsigned char local_pad[268];

  _asm mov dword ptr [ebp - 0xdc], 0x80
  _asm mov dword ptr [ebp - 0xe4], 0x15a
  _asm mov dword ptr [ebp - 0xd8], 0x15a
  _asm mov dword ptr [ebp - 0xec], 0
  _asm mov dword ptr [ebp - 0xf0], 0xffffffff
  _asm mov dword ptr [ebp - 0xe0], 0xffffffff
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x638818]
  _asm mov word ptr DAT_00651b78, ax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x63881a]
  _asm mov word ptr DAT_0066d26c, ax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax*2 + 0x63881c]
  _asm mov word ptr DAT_0066d408, ax
  _asm push 0x34
  _asm push 0x71c0c8
  _asm call FUN_00411d80
  _asm add esp, 8
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm push 0x66d110
  _asm call FUN_0050b630
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23bd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xe4], 0x19
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_0050b630
  _asm add esp, 0xc
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L005187b3
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm inc eax
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23be
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm add dword ptr [ebp - 0xe4], 0x1b
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_0050b630
  _asm add esp, 0xc
  _asm jmp L005187ba
L005187b3:
  _asm add dword ptr [ebp - 0xe4], 0x1b
L005187ba:
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x638818]
  _asm mov dword ptr [ebp - 0xe8], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x63881a]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x63881c]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23bf
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0xe4], 0x1a
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_0050b630
  _asm add esp, 0xc
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov dword ptr [ebp - 0xec], 0
  _asm jmp L005188ad
L005188a7:
  _asm inc dword ptr [ebp - 0xec]
L005188ad:
  _asm movsx eax, word ptr DAT_0066d26a
  _asm cmp eax, dword ptr [ebp - 0xec]
  _asm jle L0051893a
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp - 0xd0]
  _asm dec ecx
  _asm cmp eax, ecx
  _asm jne L005188fd
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov dword ptr [ebp - 0xf0], eax
  _asm jmp L00518935
L005188fd:
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0xc]
  _asm mov ecx, dword ptr [ebp - 0xd0]
  _asm inc ecx
  _asm cmp eax, ecx
  _asm jne L00518935
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm mov dword ptr [ebp - 0xe0], eax
L00518935:
  _asm jmp L005188a7
L0051893a:
  _asm mov dword ptr [ebp - 0xdc], 0xd8
  _asm mov dword ptr [ebp - 0xe4], 0x158
  _asm cmp dword ptr [ebp - 0xf0], -1
  _asm je L005189bb
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L005189bb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23c0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L005189f6
L005189bb:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23c2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L005189f6:
  _asm add dword ptr [ebp - 0xe4], 0x1b
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_0050b630
  _asm add esp, 0xc
  _asm cmp dword ptr [ebp - 0xe0], -1
  _asm je L00518a87
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm jne L00518a87
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23c1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm call FUN_00527180
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L00518ac2
L00518a87:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23c3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L00518ac2:
  _asm add dword ptr [ebp - 0xe4], 0x1b
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xcc]
  _asm push eax
  _asm call FUN_0050b630
  _asm add esp, 0xc
L00518ae6:
  ;
}
