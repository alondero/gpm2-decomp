// MATCH: exact
// Oracle function at virtual address 0x004b00d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00720610;

int FUN_004b00d0()
{
  unsigned char local_pad[4];

  _asm mov word ptr [ebp - 4], 1
  _asm push 2
  _asm lea eax, [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b00ff
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b00ff:
  _asm mov word ptr [ebp - 4], 3
  _asm push 2
  _asm lea eax, [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0125
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0125:
  _asm push 0x132
  _asm push 0x716118
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0149
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0149:
  _asm push 0x60
  _asm push 0x69ced0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b016a
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b016a:
  _asm push 2
  _asm push 0x6dc7e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b018b
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b018b:
  _asm push 0x14
  _asm push 0x5b0af0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b01ac
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b01ac:
  _asm push 0x2a4
  _asm push 0x6b2e30
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b01d0
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b01d0:
  _asm push 0x17a0
  _asm push 0x6b4780
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b01f4
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b01f4:
  _asm push 0xb4
  _asm push 0x6bec10
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0218
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0218:
  _asm push 0xb4
  _asm push 0x6be750
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b023c
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b023c:
  _asm push 0xd8
  _asm push 0x6dfa30
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0260
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0260:
  _asm push 0x154
  _asm push 0x6b2cd0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0284
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0284:
  _asm push 0x94
  _asm push 0x6ac440
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b02a8
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b02a8:
  _asm push 0xb90
  _asm push 0x6b65f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b02cc
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b02cc:
  _asm push 0x94
  _asm push 0x66d110
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b02f0
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b02f0:
  _asm push 2
  _asm push 0x69eb24
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0311
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0311:
  _asm push 1
  _asm push 0x6adb1e
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0332
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0332:
  _asm push 0x1a
  _asm push 0x5c80e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0353
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0353:
  _asm push 0x954c
  _asm push 0x5beb90
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0377
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0377:
  _asm push 1
  _asm push 0x71ac6c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0398
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0398:
  _asm push 0x69
  _asm push 0x5b7980
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b03b9
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b03b9:
  _asm push 0xb4
  _asm push 0x6e8b10
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b03dd
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b03dd:
  _asm push 0x222
  _asm push 0x66dc40
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0401
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0401:
  _asm push 6
  _asm push 0x66d3c0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0422
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0422:
  _asm push 0xb6
  _asm push 0x6514e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0446
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0446:
  _asm push 0x3662
  _asm push 0x5b4300
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b046a
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b046a:
  _asm push 0x3662
  _asm push 0x5b7ae0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b048e
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b048e:
  _asm push 0x3662
  _asm push 0x5bb150
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b04b2
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b04b2:
  _asm push 0xa488
  _asm push 0x66e540
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b04d6
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b04d6:
  _asm push 0xa488
  _asm push 0x662c80
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b04fa
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b04fa:
  _asm push 0x126
  _asm push 0x67d9d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b051e
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b051e:
  _asm push 0x27
  _asm push 0x647460
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b053f
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b053f:
  _asm push 0x30e
  _asm push 0x69cbb0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0563
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0563:
  _asm push 0x27
  _asm push 0x661110
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0584
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b0584:
  _asm push 1
  _asm push 0x66dc37
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b05a5
  _asm xor eax, eax
  _asm jmp L004b05a5
L004b05a5:
  ;
}
