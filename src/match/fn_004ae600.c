// MATCH: exact
// Oracle function at virtual address 0x004ae600. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00720610;
int FUN_004adac0();

int FUN_004ae600()
{
  unsigned char local_pad[12];

  _asm mov dword ptr [ebp - 8], 0
  _asm push 0xe
  _asm push 0x7191a8
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae631
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae631:
  _asm mov word ptr [ebp - 0xc], 1
  _asm push 2
  _asm lea eax, [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm mov word ptr [ebp - 4], 3
  _asm push 2
  _asm lea eax, [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm mov dword ptr [ebp - 8], 0x12
  _asm push 0x60
  _asm push 0x69ced0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae685
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae685:
  _asm add dword ptr [ebp - 8], 0x60
  _asm push 0xc
  _asm push 0x716250
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae6aa
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae6aa:
  _asm add dword ptr [ebp - 8], 0xc
  _asm push 0x2c
  _asm push 0x6b37d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae6cf
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae6cf:
  _asm add dword ptr [ebp - 8], 0x2c
  _asm push 0x118
  _asm push 0x69e0f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae6f7
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae6f7:
  _asm add dword ptr [ebp - 8], 0x118
  _asm push 0x67b
  _asm push 0x6b1620
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae722
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae722:
  _asm add dword ptr [ebp - 8], 0x67b
  _asm push 0x294
  _asm push 0x6b10e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae74d
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae74d:
  _asm add dword ptr [ebp - 8], 0x294
  _asm push 0x294
  _asm push 0x6aceb0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae778
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae778:
  _asm add dword ptr [ebp - 8], 0x294
  _asm push 0x294
  _asm push 0x69dc50
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae7a3
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae7a3:
  _asm add dword ptr [ebp - 8], 0x294
  _asm push 0x294
  _asm push 0x6b30e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae7ce
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae7ce:
  _asm add dword ptr [ebp - 8], 0x294
  _asm push 0x140
  _asm push 0x69e890
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae7f9
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae7f9:
  _asm add dword ptr [ebp - 8], 0x140
  _asm push 0x140
  _asm push 0x6b60d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae824
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae824:
  _asm add dword ptr [ebp - 8], 0x140
  _asm push 0x10
  _asm push 0x71d168
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004adac0
  _asm add esp, 0xc
  _asm mov word ptr [ebp - 0xc], 0
  _asm jmp L004ae84d
L004ae849:
  _asm inc word ptr [ebp - 0xc]
L004ae84d:
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm cmp eax, 0xe
  _asm jge L004aeac9
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae892
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae892:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae8ce
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae8ce:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 5
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae90c
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae90c:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae94a
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae94a:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 3
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae988
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae988:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004ae9c6
  _asm xor eax, eax
  _asm jmp L004af1c9
L004ae9c6:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x28
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aea04
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aea04:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0x29
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aea42
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aea42:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0xb
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aea80
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aea80:
  _asm inc dword ptr [ebp - 8]
  _asm push 3
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax*4 + 0x69eb30]
  _asm add eax, 0xaee
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aeac0
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aeac0:
  _asm add dword ptr [ebp - 8], 3
  _asm jmp L004ae849
L004aeac9:
  _asm mov word ptr [ebp - 0xc], 0
  _asm jmp L004aead8
L004aead4:
  _asm inc word ptr [ebp - 0xc]
L004aead8:
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm cmp eax, 0x4e
  _asm jge L004aeedb
  _asm push 0xc
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0xb
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aeb1d
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aeb1d:
  _asm add dword ptr [ebp - 8], 0xc
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aeb56
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aeb56:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aeb8f
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aeb8f:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aebca
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aebca:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0xa
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aec05
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aec05:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x30
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aec40
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aec40:
  _asm inc dword ptr [ebp - 8]
  _asm push 4
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x2c
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aec7b
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aec7b:
  _asm add dword ptr [ebp - 8], 4
  _asm push 4
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aecb7
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aecb7:
  _asm add dword ptr [ebp - 8], 4
  _asm push 4
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x18
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aecf3
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aecf3:
  _asm add dword ptr [ebp - 8], 4
  _asm push 4
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x1c
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aed2f
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aed2f:
  _asm add dword ptr [ebp - 8], 4
  _asm push 2
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x20
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aed6b
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aed6b:
  _asm add dword ptr [ebp - 8], 2
  _asm push 2
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x22
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aeda7
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aeda7:
  _asm add dword ptr [ebp - 8], 2
  _asm push 2
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x24
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aede3
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aede3:
  _asm add dword ptr [ebp - 8], 2
  _asm push 2
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x26
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aee1f
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aee1f:
  _asm add dword ptr [ebp - 8], 2
  _asm push 2
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x28
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aee5b
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aee5b:
  _asm add dword ptr [ebp - 8], 2
  _asm push 2
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x2a
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aee97
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aee97:
  _asm add dword ptr [ebp - 8], 2
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm add eax, 0x6adb20
  _asm add eax, 0x64
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aeed3
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aeed3:
  _asm inc dword ptr [ebp - 8]
  _asm jmp L004aead4
L004aeedb:
  _asm mov word ptr [ebp - 0xc], 0
  _asm jmp L004aeeea
L004aeee6:
  _asm inc word ptr [ebp - 0xc]
L004aeeea:
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm cmp eax, 0x10
  _asm jge L004aef2b
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm shl eax, 5
  _asm add eax, 0x69def0
  _asm add eax, 0x11
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aef23
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aef23:
  _asm inc dword ptr [ebp - 8]
  _asm jmp L004aeee6
L004aef2b:
  _asm mov word ptr [ebp - 0xc], 0
  _asm jmp L004aef3a
L004aef36:
  _asm inc word ptr [ebp - 0xc]
L004aef3a:
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm cmp eax, 0x20
  _asm jge L004af1c9
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6b3d30]
  _asm add eax, 0x10
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aef7a
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aef7a:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6b3d30]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aefae
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aefae:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6b3d30]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004aefe1
  _asm xor eax, eax
  _asm jmp L004af1c9
L004aefe1:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6ac4e0]
  _asm add eax, 0x10
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af017
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af017:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6ac4e0]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af04b
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af04b:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6ac4e0]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af07e
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af07e:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6ad150]
  _asm add eax, 0x10
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af0b4
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af0b4:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6ad150]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af0e8
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af0e8:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax*4 + 0x6ad150]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af11b
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af11b:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, 0x69d240
  _asm add eax, 0x10
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af154
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af154:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, 0x69d240
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af18b
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af18b:
  _asm inc dword ptr [ebp - 8]
  _asm push 1
  _asm movsx eax, word ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm add eax, 0x69d240
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004af1c1
  _asm xor eax, eax
  _asm jmp L004af1c9
L004af1c1:
  _asm inc dword ptr [ebp - 8]
  _asm jmp L004aef36
L004af1c9:
  ;
}
