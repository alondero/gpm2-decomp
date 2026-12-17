// MATCH: exact
// Oracle function at virtual address 0x005210b0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00403d00();
int FUN_00407d40();
int FUN_004087b0();
int FUN_0040bd30();
int FUN_00521d40();
int sprintf();

int FUN_005210b0()
{
  unsigned char local_pad[220];

  _asm mov dword ptr [ebp - 0xa8], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm push 0x68
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23ae
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm push 9
  _asm push 0x3f
  _asm push 0x13e
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xe0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23ae
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm push 9
  _asm push 0x3d
  _asm push 0x140
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x145
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x8e
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc4], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x1cc
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22f9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc8], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0xe4
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22f9
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xcc], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x223
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd0], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x125
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1b9c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6dace0
  _asm push 0
  _asm push 0x88
  _asm push 0x263
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052136e
L00521368:
  _asm inc dword ptr [ebp - 0xa8]
L0052136e:
  _asm cmp dword ptr [ebp - 0xa8], 0x1a
  _asm jge L00521708
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x66dc42]
  _asm cmp eax, -1
  _asm je L00521703
  _asm cmp dword ptr [ebp - 0xa8], 0xd
  _asm jl L005213b5
  _asm mov dword ptr [ebp - 0xa0], 0x145
  _asm jmp L005213bf
L005213b5:
  _asm mov dword ptr [ebp - 0xa0], 7
L005213bf:
  _asm cmp dword ptr [ebp - 0xa8], 0xd
  _asm jl L005213e3
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm sub eax, 0xd
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0xd8], eax
  _asm jmp L005213f2
L005213e3:
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm shl eax, 4
  _asm mov dword ptr [ebp - 0xd8], eax
L005213f2:
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm add eax, 0x98
  _asm mov dword ptr [ebp - 0xa4], eax
  _asm mov dword ptr [ebp - 0xac], 0
  _asm jmp L00521418
L00521412:
  _asm inc dword ptr [ebp - 0xac]
L00521418:
  _asm cmp dword ptr [ebp - 0xac], 0x27
  _asm jge L00521469
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, dword ptr [ebp - 0xa8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm movsx ecx, word ptr [ecx*2 + 0x66dc40]
  _asm cmp eax, ecx
  _asm jne L00521464
  _asm jmp L00521469
L00521464:
  _asm jmp L00521412
L00521469:
  _asm cmp dword ptr [ebp - 0xac], 0x27
  _asm jl L0052147b
  _asm jmp L00521368
L0052147b:
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm je L005214b8
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm test eax, eax
  _asm je L005214c4
L005214b8:
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm jmp L005214cb
L005214c4:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L005214cb:
  _asm mov eax, dword ptr [ebp - 0xac]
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
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L00521514
  _asm mov byte ptr DAT_006dd4f8, 0xdc
L00521514:
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm inc eax
  _asm push eax
  _asm push 0x71c310
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm add eax, 0x16
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x66dc40]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm add eax, 0x87
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x66dc42]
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
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 6]
  _asm cmp eax, 0x82
  _asm je L00521620
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm test eax, eax
  _asm je L00521642
L00521620:
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm movsx eax, byte ptr [eax + 0x647460]
  _asm push eax
  _asm call FUN_00521d40
  _asm add esp, 8
  _asm jmp L0052167d
L00521642:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2333
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L0052167d:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm add eax, 0xdf
  _asm push eax
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax*2 + 0x66dc44]
  _asm push eax
  _asm push 0x71c318
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 0xa0]
  _asm add ebx, 0x12e
  _asm push 0
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x9c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00521703:
  _asm jmp L00521368
L00521708:
  ;
}
