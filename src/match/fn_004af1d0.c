// MATCH: exact
// Oracle function at virtual address 0x004af1d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_00589fa8;
extern int DAT_0061b33c;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00720620;
extern int DAT_007208a0;
int FUN_00430c60();
int FUN_0044c070();
int FUN_0044d760();
int FUN_004ada40();
int FUN_005032e0();
int FUN_00506c40();
int memcpy();
int sprintf();
int strcat();
int strcmp();
int strcpy();
int strncmp();

int FUN_004af1d0()
{
  unsigned char local_pad[672];

  _asm mov word ptr [ebp - 0x3c], 0xe
  _asm movsx eax, word ptr [ebp - 0x3c]
  _asm push eax
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 5
  _asm push 0x7191b8
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L004af28a
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x17b4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x280], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x17b3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x284], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x280]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x284]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm jmp L004af9ad
  _asm jmp L004af9ad
L004af28a:
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm push 0x61b270
  _asm call strcpy
  _asm add esp, 8
  _asm push 2
  _asm lea eax, [ebp - 0x27c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 2
  _asm lea eax, [ebp - 0x150]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 2
  _asm lea eax, [ebp - 0x27c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm mov ax, word ptr [ebp - 0x27c]
  _asm mov word ptr [ebp - 0x40], ax
  _asm push 2
  _asm lea eax, [ebp - 0x3c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm test eax, eax
  _asm je L004af45e
  _asm mov word ptr DAT_0061b33c, 1
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x3b1b
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x288], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b16
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x28c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x288]
  _asm push eax
  _asm movsx eax, word ptr [ebp - 0x3c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x28c]
  _asm push eax
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp dword ptr DAT_0057b2ee, eax
  _asm jne L004af3d9
  _asm movsx eax, word ptr [ebp - 0x3c]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jne L004af3d9
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b1e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x290], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x290]
  _asm push eax
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm call strcat
  _asm add esp, 8
  _asm jmp L004af45e
L004af3d9:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b1f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x294], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x294]
  _asm push eax
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm call strcat
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x3b17
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x298], 0x6e8a00
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x298]
  _asm push eax
  _asm lea eax, [ebp - 0x14c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm jmp L004af9ad
L004af45e:
  _asm push 0x118
  _asm push 0x54ccb0
  _asm lea eax, [ebp - 0x268]
  _asm push eax
  _asm call memcpy
  _asm add esp, 0xc
  _asm mov word ptr [ebp - 0x27c], 0
  _asm jmp L004af48c
L004af485:
  _asm inc word ptr [ebp - 0x27c]
L004af48c:
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp eax, 4
  _asm jge L004af4b3
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + eax*4 - 0x278], 0
  _asm jmp L004af485
L004af4b3:
  _asm mov word ptr [ebp - 0x27c], 0
  _asm jmp L004af4c8
L004af4c1:
  _asm inc word ptr [ebp - 0x27c]
L004af4c8:
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp eax, 4
  _asm jge L004af564
  _asm push 0x14
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + eax*4 - 0x50], 0xffffffff
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004af506
L004af503:
  _asm inc dword ptr [ebp - 0x38]
L004af506:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle L004af55f
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x54ccb0]
  _asm push eax
  _asm lea eax, [ebp - 0x34]
  _asm push eax
  _asm call strcmp
  _asm add esp, 8
  _asm test eax, eax
  _asm jne L004af55a
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm movsx ecx, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + ecx*4 - 0x50], eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp + eax*4 - 0x278], 1
L004af55a:
  _asm jmp L004af503
L004af55f:
  _asm jmp L004af4c1
L004af564:
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004af66c
  _asm cmp dword ptr DAT_0057b2ea, 3
  _asm jl L004af66c
  _asm movsx eax, word ptr [ebp - 0x150]
  _asm test eax, eax
  _asm jne L004af5d8
  _asm mov word ptr [ebp - 0x27c], 0
  _asm jmp L004af5a2
L004af59b:
  _asm inc word ptr [ebp - 0x27c]
L004af5a2:
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp eax, 4
  _asm jge L004af5d8
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + eax*4 - 0x50], 0xffffffff
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + eax*4 - 0x278], 0
  _asm jmp L004af59b
L004af5d8:
  _asm mov word ptr [ebp - 0x27c], 0
  _asm jmp L004af5ed
L004af5e6:
  _asm inc word ptr [ebp - 0x27c]
L004af5ed:
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle L004af66c
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp dword ptr [ebp + eax*4 - 0x50], -1
  _asm jne L004af667
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004af621
L004af61e:
  _asm inc dword ptr [ebp - 0x38]
L004af621:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle L004af667
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm cmp dword ptr [ebp + eax*4 - 0x278], 0
  _asm jne L004af662
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm movsx ecx, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + ecx*4 - 0x50], eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp + eax*4 - 0x278], 1
  _asm jmp L004af667
L004af662:
  _asm jmp L004af61e
L004af667:
  _asm jmp L004af5e6
L004af66c:
  _asm mov word ptr DAT_0061b33c, 0
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004af71f
  _asm movsx eax, word ptr [ebp - 0x40]
  _asm test eax, eax
  _asm jne L004af71f
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x3b17
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x29c], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b1c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x2a0], 0x6dace0
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x29c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x2a0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 7
  _asm jne L004af706
  _asm xor eax, eax
  _asm jmp L004af9ad
L004af706:
  _asm push 2
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm push 0
  _asm push 0xfe
  _asm push 0
  _asm push 0x73
  _asm call FUN_00506c40
  _asm add esp, 0x18
L004af71f:
  _asm push 0xca90
  _asm push 0x69eb30
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x3504
  _asm push 0x6adb20
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0xc
  _asm push 0x716250
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x2c
  _asm push 0x6b37d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x118
  _asm push 0x69e0f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x67b
  _asm push 0x6b1620
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x294
  _asm push 0x6b10e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x294
  _asm push 0x6aceb0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x294
  _asm push 0x69dc50
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x294
  _asm push 0x6b30e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x140
  _asm push 0x69e890
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x140
  _asm push 0x6b60d0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x10
  _asm push 0x71d168
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004ada40
  _asm add esp, 0xc
  _asm push 0x980
  _asm push 0x6b3d30
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x980
  _asm push 0x6ac4e0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x980
  _asm push 0x6ad150
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x9c0
  _asm push 0x69d240
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x3504
  _asm push 0x6adb20
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x200
  _asm push 0x69def0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720620
  _asm push 0x7191c8
  _asm push 0x61b270
  _asm call strcmp
  _asm add esp, 8
  _asm test eax, eax
  _asm je L004af8b3
  _asm call FUN_00430c60
L004af8b3:
  _asm cmp dword ptr DAT_0057b2ee, 2
  _asm jne L004af9a3
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004af9a3
  _asm mov word ptr [ebp - 0x27c], 0
  _asm jmp L004af8e2
L004af8db:
  _asm inc word ptr [ebp - 0x27c]
L004af8e2:
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle L004af991
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm movsx ecx, word ptr [ebp - 0x27c]
  _asm cmp dword ptr [ebp + eax*4 - 0x50], ecx
  _asm je L004af98c
  _asm mov dword ptr [ebp - 0x38], 0
  _asm jmp L004af91c
L004af919:
  _asm inc dword ptr [ebp - 0x38]
L004af91c:
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle L004af98c
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm movsx ecx, word ptr [ebp - 0x27c]
  _asm cmp dword ptr [ebp + eax*4 - 0x50], ecx
  _asm jne L004af987
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm push eax
  _asm call FUN_005032e0
  _asm add esp, 8
  _asm movsx eax, word ptr [ebp - 0x27c]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x50]
  _asm mov word ptr [ebp - 0x3c], ax
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x50]
  _asm movsx ecx, word ptr [ebp - 0x27c]
  _asm mov dword ptr [ebp + ecx*4 - 0x50], eax
  _asm movsx eax, word ptr [ebp - 0x3c]
  _asm mov ecx, dword ptr [ebp - 0x38]
  _asm mov dword ptr [ebp + ecx*4 - 0x50], eax
  _asm mov eax, dword ptr DAT_0057b2ea
  _asm mov dword ptr [ebp - 0x38], eax
L004af987:
  _asm jmp L004af919
L004af98c:
  _asm jmp L004af8db
L004af991:
  _asm cmp dword ptr DAT_00589fa8, 0
  _asm je L004af9a3
  _asm call FUN_0044c070
L004af9a3:
  _asm mov eax, 1
  _asm jmp L004af9ad
L004af9ad:
  ;
}
