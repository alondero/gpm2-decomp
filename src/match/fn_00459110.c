// MATCH: exact
// Oracle function at virtual address 0x00459110. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7378;
extern int DAT_0071505c;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00407d40();
int FUN_004091c0();
int FUN_0040bd30();
int FUN_00454370();
int FUN_00459650();
int FUN_0045a1d0();
int FUN_004654a0();
int FUN_00476150();
int sprintf();
int strcpy();

int FUN_00459110()
{
  unsigned char local_pad[152];

  _asm mov dword ptr [ebp - 0x84], 0
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp - 0x34], 0x87
  _asm mov dword ptr [ebp - 0x30], 0x12c
  _asm mov dword ptr [ebp - 0x2c], 0x1d1
  _asm mov dword ptr [ebp - 0x28], 0x87
  _asm mov dword ptr [ebp - 0x24], 0x12c
  _asm mov dword ptr [ebp - 0x20], 0x1d1
  _asm mov dword ptr [ebp - 0x1c], 0x87
  _asm mov dword ptr [ebp - 0x18], 0x12c
  _asm mov dword ptr [ebp - 0x14], 0x1d1
  _asm mov dword ptr [ebp - 0x74], 0x78
  _asm mov dword ptr [ebp - 0x70], 0x78
  _asm mov dword ptr [ebp - 0x6c], 0x78
  _asm mov dword ptr [ebp - 0x68], 0xd7
  _asm mov dword ptr [ebp - 0x64], 0xd7
  _asm mov dword ptr [ebp - 0x60], 0xd7
  _asm mov dword ptr [ebp - 0x5c], 0x136
  _asm mov dword ptr [ebp - 0x58], 0x136
  _asm mov dword ptr [ebp - 0x54], 0x136
  _asm mov dword ptr [ebp - 0x50], 0
  _asm mov byte ptr [ebp - 0x44], 0
  _asm mov byte ptr [ebp - 0x43], 0
  _asm push 0xa
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm call FUN_004654a0
  _asm mov byte ptr DAT_006dd4f8, 0xe0
  _asm push 0
  _asm push 0x31
  _asm push 0xf
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0045a1d0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x7c], 5
  _asm jmp L004591fc
L004591f6:
  _asm inc dword ptr [ebp - 0x84]
L004591fc:
  _asm cmp dword ptr [ebp - 0x84], 9
  _asm jge L004595d9
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x34]
  _asm add eax, 0x1e
  _asm mov dword ptr [ebp - 8], eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x74]
  _asm sub eax, 0x12
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 8]
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [eax*4 + 0x71e6f8]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sar eax, 1
  _asm sub ebx, eax
  _asm push ebx
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [eax*4 + 0x71e6f8]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm cmp eax, dword ptr DAT_0069c994
  _asm je L00459299
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0071505c
  _asm test eax, eax
  _asm jne L00459299
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm jne L0045930c
L00459299:
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x84]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x80], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23a4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x94], 0x6dace0
  _asm mov ecx, 0xa
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm cdq
  _asm idiv ecx
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x94]
  _asm push eax
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L00459476
L0045930c:
  _asm push 0x717958
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x80], 0x64
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x74]
  _asm add eax, 0x2f
  _asm mov dword ptr [ebp - 0x78], eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x84]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x4c], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x84]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x48], eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm cmp dword ptr [ebp - 0x48], eax
  _asm jne L0045939f
  _asm mov byte ptr [ebp - 0x44], 0x3d
  _asm jmp L004593c4
L0045939f:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm cmp dword ptr [ebp - 0x48], eax
  _asm jge L004593b4
  _asm mov byte ptr [ebp - 0x44], 0x2b
  _asm jmp L004593c4
L004593b4:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm cmp dword ptr [ebp - 0x48], eax
  _asm jle L004593c4
  _asm mov byte ptr [ebp - 0x44], 0x2d
L004593c4:
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x10], eax
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov byte ptr DAT_006dd4f8, 0xa
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm sub eax, 0x28
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm add ecx, 2
  _asm sub eax, ecx
  _asm inc eax
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 0x2b
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xe0
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm sub eax, 0x28
  _asm mov ecx, dword ptr [ebp - 0x10]
  _asm add ecx, 2
  _asm sub eax, ecx
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm add eax, 0x2a
  _asm push eax
  _asm lea eax, [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov al, byte ptr [ebp - 0xc]
  _asm mov byte ptr DAT_006dd4f8, al
L00459476:
  _asm push 4
  _asm push 0x64
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm push 0xc
  _asm push 0x46
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x74]
  _asm add eax, 0x2f
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm sub eax, 0x24
  _asm push eax
  _asm call FUN_00476150
  _asm add esp, 0x1c
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x74]
  _asm add eax, 0x2e
  _asm push eax
  _asm mov ebx, dword ptr [ebp - 8]
  _asm push 0
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call FUN_00407d40
  _asm add esp, 8
  _asm sar eax, 1
  _asm sub ebx, eax
  _asm push ebx
  _asm lea eax, [ebp - 0x40]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm call FUN_00459650
  _asm add esp, 8
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm jne L004595d4
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x84]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x90], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x84]
  _asm mov al, byte ptr [ecx + eax*4 + 0x69f050]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x8c], eax
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm cmp dword ptr [ebp - 0x8c], eax
  _asm jge L0045956d
  _asm mov byte ptr [ebp - 0x88], 0
  _asm jmp L00459592
L0045956d:
  _asm mov eax, dword ptr [ebp - 0x90]
  _asm cmp dword ptr [ebp - 0x8c], eax
  _asm jle L0045958b
  _asm mov byte ptr [ebp - 0x88], 1
  _asm jmp L00459592
L0045958b:
  _asm mov byte ptr [ebp - 0x88], 2
L00459592:
  _asm mov eax, dword ptr DAT_006f7378
  _asm add eax, 0x9060
  _asm push eax
  _asm push 0x10
  _asm push 0x10
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, 0x2d
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm add eax, 0x46
  _asm push eax
  _asm movsx eax, byte ptr [ebp - 0x88]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm inc dword ptr [ebp - 0x7c]
L004595d4:
  _asm jmp L004591f6
L004595d9:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm je L00459630
  _asm mov byte ptr DAT_006dd4f8, 0xdc
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a21
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x98], 0x6dace0
  _asm push 0
  _asm push 0x184
  _asm push 0xf5
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00459630:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 6
  _asm je L0045964a
  _asm push 0
  _asm call FUN_00454370
  _asm add esp, 4
L0045964a:
  ;
}
