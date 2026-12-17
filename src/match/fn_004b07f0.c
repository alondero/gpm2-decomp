// MATCH: exact
// Oracle function at virtual address 0x004b07f0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_0066e53c;
extern int DAT_00720610;
int _msize();

int FUN_004b07f0()
{
  unsigned char local_pad[8];

  _asm mov word ptr [ebp - 4], 1
  _asm push 2
  _asm lea eax, [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b081f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b081f:
  _asm mov word ptr [ebp - 4], 0
  _asm push 2
  _asm lea eax, [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0845
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0845:
  _asm mov eax, dword ptr DAT_0066e53c
  _asm push eax
  _asm call _msize
  _asm add esp, 4
  _asm mov word ptr [ebp - 8], ax
  _asm push 2
  _asm lea eax, [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0877
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0877:
  _asm mov eax, dword ptr [ebp - 8]
  _asm and eax, 0xffff
  _asm push eax
  _asm mov eax, dword ptr DAT_00638ba8
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b08a0
  _asm xor eax, eax
  _asm jmp L004b1804
L004b08a0:
  _asm mov word ptr [ebp - 8], 0x55c
  _asm push 2
  _asm lea eax, [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b08c6
  _asm xor eax, eax
  _asm jmp L004b1804
L004b08c6:
  _asm mov eax, dword ptr [ebp - 8]
  _asm and eax, 0xffff
  _asm push eax
  _asm push 0x6515b0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b08ee
  _asm xor eax, eax
  _asm jmp L004b1804
L004b08ee:
  _asm push 0x1f8
  _asm push 0x6907e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0912
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0912:
  _asm push 0x1f8
  _asm push 0x680f90
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0936
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0936:
  _asm push 2
  _asm push 0x64745c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0957
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0957:
  _asm push 1
  _asm push 0x66d3b6
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0978
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0978:
  _asm push 1
  _asm push 0x661137
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0999
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0999:
  _asm push 1
  _asm push 0x651240
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b09ba
  _asm xor eax, eax
  _asm jmp L004b1804
L004b09ba:
  _asm push 2
  _asm push 0x645d00
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b09db
  _asm xor eax, eax
  _asm jmp L004b1804
L004b09db:
  _asm push 2
  _asm push 0x67db2c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b09fc
  _asm xor eax, eax
  _asm jmp L004b1804
L004b09fc:
  _asm push 2
  _asm push 0x638cf0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0a1d
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0a1d:
  _asm push 2
  _asm push 0x718778
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0a3e
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0a3e:
  _asm push 2
  _asm push 0x662c78
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0a5f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0a5f:
  _asm push 0x12c
  _asm push 0x651110
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0a83
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0a83:
  _asm push 0x222
  _asm push 0x66dc40
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0aa7
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0aa7:
  _asm push 0x222
  _asm push 0x651250
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0acb
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0acb:
  _asm push 0x222
  _asm push 0x638810
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0aef
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0aef:
  _asm push 0xdb6
  _asm push 0x646670
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0b13
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0b13:
  _asm push 0x27
  _asm push 0x66dc10
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0b34
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0b34:
  _asm push 0x27
  _asm push 0x647460
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0b55
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0b55:
  _asm push 0x27
  _asm push 0x645de0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0b76
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0b76:
  _asm push 2
  _asm push 0x645fc6
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0b97
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0b97:
  _asm push 4
  _asm push 0x67dbd0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0bb8
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0bb8:
  _asm push 2
  _asm push 0x66e508
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0bd9
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0bd9:
  _asm push 0x4e
  _asm push 0x66d200
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0bfa
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0bfa:
  _asm push 1
  _asm push 0x661137
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0c1b
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0c1b:
  _asm push 0x138
  _asm push 0x638a40
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0c3f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0c3f:
  _asm push 0x27
  _asm push 0x651b50
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0c60
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0c60:
  _asm push 1
  _asm push 0x67db2a
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0c81
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0c81:
  _asm push 1
  _asm push 0x645dda
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0ca2
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0ca2:
  _asm push 1
  _asm push 0x67d9c6
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0cc3
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0cc3:
  _asm push 1
  _asm push 0x66d268
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0ce4
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0ce4:
  _asm push 1
  _asm push 0x718768
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0d05
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0d05:
  _asm push 1
  _asm push 0x71876c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0d26
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0d26:
  _asm push 4
  _asm push 0x651474
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0d47
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0d47:
  _asm push 2
  _asm push 0x66d264
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0d68
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0d68:
  _asm push 2
  _asm push 0x64745c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0d89
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0d89:
  _asm push 2
  _asm push 0x66d24e
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0daa
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0daa:
  _asm push 1
  _asm push 0x638a32
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0dcb
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0dcb:
  _asm push 0xb6
  _asm push 0x6514e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0def
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0def:
  _asm push 4
  _asm push 0x67dbd0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0e10
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0e10:
  _asm push 2
  _asm push 0x661208
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0e31
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0e31:
  _asm push 0x5e6
  _asm push 0x646080
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0e55
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0e55:
  _asm push 2
  _asm push 0x67dbd4
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0e76
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0e76:
  _asm push 0x27
  _asm push 0x647430
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0e97
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0e97:
  _asm push 1
  _asm push 0x66d3b2
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0eb8
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0eb8:
  _asm push 2
  _asm push 0x645dd8
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0ed9
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0ed9:
  _asm push 0x10
  _asm push 0x6515a0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0efa
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0efa:
  _asm push 2
  _asm push 0x651b78
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0f1b
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0f1b:
  _asm push 2
  _asm push 0x66d26c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0f3c
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0f3c:
  _asm push 2
  _asm push 0x66d408
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0f5d
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0f5d:
  _asm push 1
  _asm push 0x67db2b
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0f7e
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0f7e:
  _asm push 4
  _asm push 0x66d40c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0f9f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0f9f:
  _asm push 1
  _asm push 0x61b26c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0fc0
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0fc0:
  _asm push 1
  _asm push 0x6510d1
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b0fe1
  _asm xor eax, eax
  _asm jmp L004b1804
L004b0fe1:
  _asm push 1
  _asm push 0x638a33
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1002
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1002:
  _asm push 1
  _asm push 0x66d261
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1023
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1023:
  _asm push 1
  _asm push 0x6610f8
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1044
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1044:
  _asm push 0x140
  _asm push 0x638bb0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1068
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1068:
  _asm push 0x12c
  _asm push 0x651110
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b108c
  _asm xor eax, eax
  _asm jmp L004b1804
L004b108c:
  _asm push 1
  _asm push 0x651240
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b10ad
  _asm xor eax, eax
  _asm jmp L004b1804
L004b10ad:
  _asm push 0xdb6
  _asm push 0x646670
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b10d1
  _asm xor eax, eax
  _asm jmp L004b1804
L004b10d1:
  _asm push 2
  _asm push 0x66d3cc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b10f2
  _asm xor eax, eax
  _asm jmp L004b1804
L004b10f2:
  _asm push 2
  _asm push 0x66d262
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1113
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1113:
  _asm push 2
  _asm push 0x6514ce
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1134
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1134:
  _asm push 2
  _asm push 0x66d250
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1155
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1155:
  _asm push 1
  _asm push 0x66d3d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1176
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1176:
  _asm push 1
  _asm push 0x647457
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1197
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1197:
  _asm push 1
  _asm push 0x66d260
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b11b8
  _asm xor eax, eax
  _asm jmp L004b1804
L004b11b8:
  _asm push 1
  _asm push 0x67d82e
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b11d9
  _asm xor eax, eax
  _asm jmp L004b1804
L004b11d9:
  _asm push 1
  _asm push 0x645fca
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b11fa
  _asm xor eax, eax
  _asm jmp L004b1804
L004b11fa:
  _asm push 2
  _asm push 0x66d3bc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b121b
  _asm xor eax, eax
  _asm jmp L004b1804
L004b121b:
  _asm push 1
  _asm push 0x66d3b6
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b123c
  _asm xor eax, eax
  _asm jmp L004b1804
L004b123c:
  _asm push 1
  _asm push 0x6510d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b125d
  _asm xor eax, eax
  _asm jmp L004b1804
L004b125d:
  _asm push 0x28
  _asm push 0x66de70
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b127e
  _asm xor eax, eax
  _asm jmp L004b1804
L004b127e:
  _asm push 2
  _asm push 0x66d3c0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b129f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b129f:
  _asm push 2
  _asm push 0x67d82c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b12c0
  _asm xor eax, eax
  _asm jmp L004b1804
L004b12c0:
  _asm push 1
  _asm push 0x66e507
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b12e1
  _asm xor eax, eax
  _asm jmp L004b1804
L004b12e1:
  _asm push 2
  _asm push 0x651596
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1302
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1302:
  _asm push 2
  _asm push 0x651b0c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1323
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1323:
  _asm push 2
  _asm push 0x6510d2
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1344
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1344:
  _asm push 2
  _asm push 0x64745a
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1365
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1365:
  _asm push 2
  _asm push 0x66120a
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1386
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1386:
  _asm push 2
  _asm push 0x66d266
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b13a7
  _asm xor eax, eax
  _asm jmp L004b1804
L004b13a7:
  _asm push 2
  _asm push 0x66d1ac
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b13c8
  _asm xor eax, eax
  _asm jmp L004b1804
L004b13c8:
  _asm push 1
  _asm push 0x661100
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b13e9
  _asm xor eax, eax
  _asm jmp L004b1804
L004b13e9:
  _asm push 2
  _asm push 0x66d26a
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b140a
  _asm xor eax, eax
  _asm jmp L004b1804
L004b140a:
  _asm push 0xe
  _asm push 0x651b10
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b142b
  _asm xor eax, eax
  _asm jmp L004b1804
L004b142b:
  _asm push 0x30e
  _asm push 0x69cbb0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b144f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b144f:
  _asm push 0x30e
  _asm push 0x6b1ca0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1473
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1473:
  _asm push 0x30e
  _asm push 0x6b3380
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1497
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1497:
  _asm push 0x30e
  _asm push 0x69cf30
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b14bb
  _asm xor eax, eax
  _asm jmp L004b1804
L004b14bb:
  _asm push 0x186
  _asm push 0x67d840
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b14df
  _asm xor eax, eax
  _asm jmp L004b1804
L004b14df:
  _asm push 0x186
  _asm push 0x645e40
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1503
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1503:
  _asm push 0x27
  _asm push 0x6789d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1524
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1524:
  _asm push 0x27
  _asm push 0x645db0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1545
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1545:
  _asm push 0x27
  _asm push 0x645e10
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1566
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1566:
  _asm push 0x27
  _asm push 0x638b80
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1587
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1587:
  _asm push 0x27
  _asm push 0x651b20
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b15a8
  _asm xor eax, eax
  _asm jmp L004b1804
L004b15a8:
  _asm push 0x27
  _asm push 0x66e510
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b15c9
  _asm xor eax, eax
  _asm jmp L004b1804
L004b15c9:
  _asm push 0x27
  _asm push 0x67db00
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b15ea
  _asm xor eax, eax
  _asm jmp L004b1804
L004b15ea:
  _asm push 0x27
  _asm push 0x67dbe0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b160b
  _asm xor eax, eax
  _asm jmp L004b1804
L004b160b:
  _asm push 2
  _asm push 0x66d252
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b162c
  _asm xor eax, eax
  _asm jmp L004b1804
L004b162c:
  _asm push 2
  _asm push 0x645d02
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b164d
  _asm xor eax, eax
  _asm jmp L004b1804
L004b164d:
  _asm push 2
  _asm push 0x6514d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b166e
  _asm xor eax, eax
  _asm jmp L004b1804
L004b166e:
  _asm push 2
  _asm push 0x645dac
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b168f
  _asm xor eax, eax
  _asm jmp L004b1804
L004b168f:
  _asm push 2
  _asm push 0x66d3b0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b16b0
  _asm xor eax, eax
  _asm jmp L004b1804
L004b16b0:
  _asm push 2
  _asm push 0x638800
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b16d1
  _asm xor eax, eax
  _asm jmp L004b1804
L004b16d1:
  _asm push 2
  _asm push 0x645fc8
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b16f2
  _asm xor eax, eax
  _asm jmp L004b1804
L004b16f2:
  _asm push 2
  _asm push 0x66e508
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1713
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1713:
  _asm push 2
  _asm push 0x662c78
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1734
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1734:
  _asm push 2
  _asm push 0x645d00
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1755
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1755:
  _asm push 2
  _asm push 0x638cf0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1776
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1776:
  _asm push 2
  _asm push 0x67db2c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b1797
  _asm xor eax, eax
  _asm jmp L004b1804
L004b1797:
  _asm push 1
  _asm push 0x638ba7
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b17b8
  _asm xor eax, eax
  _asm jmp L004b1804
L004b17b8:
  _asm push 2
  _asm push 0x61b26e
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b17d9
  _asm xor eax, eax
  _asm jmp L004b1804
L004b17d9:
  _asm push 2
  _asm push 0x61b262
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720610
  _asm cmp eax, -1
  _asm jne L004b17fa
  _asm xor eax, eax
  _asm jmp L004b1804
L004b17fa:
  _asm mov eax, 1
  _asm jmp L004b1804
L004b1804:
  ;
}
