// MATCH: exact
// Oracle function at virtual address 0x004a42c0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_005c80fa;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069eb24;
extern int DAT_006ac454;
extern int DAT_006ac458;
extern int DAT_006ac45a;
extern int DAT_006ac45c;
extern int DAT_006ac49e;
extern int DAT_006ac4a0;
extern int DAT_006ac4a2;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_00403460();
int FUN_004039a0();
int FUN_00406de0();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_004a4260();
int FUN_004a4af0();
int FUN_004e0fa0();
int sprintf();
int strcpy();
int strncmp();

int FUN_004a42c0()
{
  unsigned char local_pad[196];

  _asm mov dword ptr [ebp - 0x74], 0
  _asm mov ax, word ptr DAT_006ac454
  _asm push eax
  _asm push 0x800
  _asm push 0x66d410
  _asm push 0x718ab4
  _asm call FUN_00403460
  _asm add esp, 0x10
  _asm push 0x31
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm push 0x66d410
  _asm push 0x20
  _asm push 0x40
  _asm push 0x41
  _asm push 0x140
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L004a4362
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c0f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x78], 0x6dace0
  _asm push 4
  _asm push 0x3f
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004a44eb
L004a4362:
  _asm cmp dword ptr DAT_0069c994, 1
  _asm jne L004a4428
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c10
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x7c], 0x6dace0
  _asm push 4
  _asm push 0x3f
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c11
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x80], 0x6dace0
  _asm push 6
  _asm push 0xcb
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_0069eb24
  _asm movsx eax, word ptr [eax*2 + 0x69cf0e]
  _asm push eax
  _asm push 0x718ac4
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov byte ptr DAT_005c80fa, 0
  _asm push 0xdc
  _asm push 0
  _asm push 0xe3
  _asm push 0x24
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call FUN_004e0fa0
  _asm add esp, 0x14
  _asm jmp L004a44eb
L004a4428:
  _asm cmp dword ptr DAT_0069c994, 2
  _asm jne L004a44eb
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23aa
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x84], 0x6dace0
  _asm push 6
  _asm push 0x3f
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c11
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x88], 0x6dace0
  _asm push 6
  _asm push 0xcb
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0x88]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm push 0x718ad4
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm mov byte ptr DAT_005c80fa, 0
  _asm push 0xdc
  _asm push 0
  _asm push 0xe3
  _asm push 0x24
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call FUN_004e0fa0
  _asm add esp, 0x14
L004a44eb:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x70], 0x56
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c12
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x8c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm push 0x24
  _asm push 0xb
  _asm push 0xdc
  _asm push 0x6ac440
  _asm mov eax, dword ptr [ebp - 0x8c]
  _asm push eax
  _asm call FUN_004a4260
  _asm add esp, 0x1c
  _asm push 0x6ac440
  _asm push 0x5b0af0
  _asm call strcpy
  _asm add esp, 8
  _asm add dword ptr [ebp - 0x70], 0x12
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c13
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x90], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm push 0x24
  _asm push 0xb
  _asm push 0xdc
  _asm movsx eax, word ptr DAT_006ac454
  _asm mov eax, dword ptr [eax*4 + 0x71e800]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm push eax
  _asm call FUN_004a4260
  _asm add esp, 0x1c
  _asm add dword ptr [ebp - 0x70], 0x12
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x94], 0x6dace0
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm mov eax, 0x6ac440
  _asm add eax, 0x64
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L004a4634
  _asm movsx eax, word ptr DAT_006ac49e
  _asm cmp eax, 0x270f
  _asm je L004a4634
  _asm movsx eax, word ptr DAT_006ac4a2
  _asm push eax
  _asm movsx eax, word ptr DAT_006ac4a0
  _asm push eax
  _asm movsx eax, word ptr DAT_006ac49e
  _asm push eax
  _asm push 0x718ae4
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm jmp L004a4645
L004a4634:
  _asm push 0x718af4
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L004a4645:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b00
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x98], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm push 0x24
  _asm push 0xb
  _asm push 0xdc
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm call FUN_004a4260
  _asm add esp, 0x1c
  _asm add eax, 2
  _asm mov dword ptr [ebp - 0x6c], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c16
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x9c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x68], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa0], 0x6dace0
  _asm push 0xa
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm mov eax, 0x6ac440
  _asm add eax, 0x64
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L004a4748
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm mov eax, 0x6ac440
  _asm add eax, 0x64
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004a475f
L004a4748:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm push 0x718afc
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a475f:
  _asm add dword ptr [ebp - 0x70], 0x12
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
  _asm mov eax, 0x6ac440
  _asm add eax, 0x1e
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L004a47ea
  _asm movsx eax, word ptr DAT_006ac49e
  _asm cmp eax, 0x270f
  _asm je L004a47ea
  _asm movsx eax, word ptr DAT_006ac45c
  _asm push eax
  _asm movsx eax, word ptr DAT_006ac45a
  _asm push eax
  _asm movsx eax, word ptr DAT_006ac458
  _asm push eax
  _asm push 0x718b04
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm jmp L004a47fb
L004a47ea:
  _asm push 0x718b14
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm call sprintf
  _asm add esp, 8
L004a47fb:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c15
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm push 0x24
  _asm push 0xb
  _asm push 0xdc
  _asm lea eax, [ebp - 0x64]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm call FUN_004a4260
  _asm add esp, 0x1c
  _asm mov dword ptr [ebp - 0x6c], eax
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c16
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0x68], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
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
  _asm mov eax, 0x6ac440
  _asm add eax, 0x1e
  _asm push eax
  _asm call strncmp
  _asm add esp, 0xc
  _asm test eax, eax
  _asm je L004a48fb
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm mov eax, 0x6ac440
  _asm add eax, 0x1e
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004a4912
L004a48fb:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm push 0x718b1c
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004a4912:
  _asm add dword ptr [ebp - 0x70], 0x12
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c17
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm push 0x24
  _asm push 0xb
  _asm push 0xdc
  _asm mov eax, 0x6ac440
  _asm add eax, 0x32
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004a4260
  _asm add esp, 0x1c
  _asm add dword ptr [ebp - 0x70], 0x12
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm push 0x24
  _asm push 0xb
  _asm push 0xdc
  _asm mov eax, 0x6ac440
  _asm add eax, 0x46
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm call FUN_004a4260
  _asm add esp, 0x1c
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a49e8
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L004a49e8
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L004a49e8
  _asm push 0
  _asm call FUN_004a4af0
  _asm add esp, 4
  _asm jmp L004a4adf
L004a49e8:
  _asm cmp dword ptr DAT_0069c994, 0
  _asm jne L004a4adf
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1c19
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm push 6
  _asm push 0xcb
  _asm push 0x24
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004a4a3a
L004a4a37:
  _asm inc dword ptr [ebp - 0x74]
L004a4a3a:
  _asm cmp dword ptr [ebp - 0x74], 5
  _asm jge L004a4adf
  _asm cmp dword ptr [ebp - 0x74], 3
  _asm jl L004a4a6a
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm sub eax, 3
  _asm shl eax, 4
  _asm lea eax, [eax + eax*2]
  _asm add eax, 0xdc
  _asm mov dword ptr [ebp - 0xc0], eax
  _asm jmp L004a4a7e
L004a4a6a:
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm shl eax, 4
  _asm lea eax, [eax + eax*2]
  _asm add eax, 0xdc
  _asm mov dword ptr [ebp - 0xc0], eax
L004a4a7e:
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm add eax, 0x262
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc4], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm add eax, 8
  _asm push eax
  _asm xor eax, eax
  _asm cmp dword ptr [ebp - 0x74], 3
  _asm setl al
  _asm dec eax
  _asm and eax, 0xaf
  _asm add eax, 0x23
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm jmp L004a4a37
L004a4adf:
  ;
}
