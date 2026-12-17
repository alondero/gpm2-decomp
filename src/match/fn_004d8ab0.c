// MATCH: exact
// Oracle function at virtual address 0x004d8ab0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c99c;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00427c40();
int FUN_004417d0();
int sprintf();
int strcpy();

int FUN_004d8ab0()
{
  unsigned char local_pad[392];

  _asm mov dword ptr [ebp - 0x138], 0x6e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa14
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x140], 0x6dace0
  _asm push 0
  _asm push 0x64
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x140]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa15
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x144], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb92]
  _asm mov eax, dword ptr [eax*4 + 0x71e380]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x144]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0
  _asm push 0x57
  _asm push 0x78
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x138], 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x8fd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x148], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x148]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov eax, dword ptr DAT_0069c99c
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm lea ecx, [ecx + ecx*4]
  _asm mov eax, dword ptr [ecx + eax*2 + 0x5beb96]
  _asm mov dword ptr [ebp - 0x13c], eax
  _asm test byte ptr [ebp - 0x13c], 1
  _asm je L004d8c47
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x66
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x14c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x14c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d8c47:
  _asm test byte ptr [ebp - 0x13c], 2
  _asm je L004d8c9a
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x67
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x150], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x150]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d8c9a:
  _asm test byte ptr [ebp - 0x13c], 4
  _asm je L004d8ced
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x68
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x154], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x154]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d8ced:
  _asm test byte ptr [ebp - 0x13c], 8
  _asm je L004d8d40
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x69
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x158], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x158]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d8d40:
  _asm test byte ptr [ebp - 0x13c], 0x10
  _asm je L004d8e63
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x134
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x15c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x15c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 8], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa16
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x160], 0x6dace0
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x160]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr [ebp - 8], 1
  _asm jne L004d8e46
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x8fc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x164], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x164]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004d8e46:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x10e
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d8e63:
  _asm test byte ptr [ebp - 0x13c], 0x20
  _asm je L004d8f86
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x135
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x168], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x168]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 8], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa16
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x16c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x16c]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr [ebp - 8], 1
  _asm jne L004d8f69
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x8fc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x170], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x170]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004d8f69:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x10e
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d8f86:
  _asm test byte ptr [ebp - 0x13c], 0x40
  _asm je L004d90b9
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x136
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x174], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x96
  _asm mov eax, dword ptr [ebp - 0x174]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 2
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 4], eax
  _asm cmp dword ptr [ebp - 4], 0
  _asm jl L004d90b9
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 8], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa16
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x178], 0x6dace0
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x178]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr [ebp - 8], 1
  _asm jne L004d909c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x8fc
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x17c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x17c]
  _asm push eax
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
L004d909c:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x10e
  _asm lea eax, [ebp - 0x134]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d90b9:
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x8fe
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x180], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm push 0x78
  _asm mov eax, dword ptr [ebp - 0x180]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x184], 0x6dace0
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm add eax, 0x20
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp - 0x184]
  _asm push eax
  _asm call FUN_00427c40
  _asm add esp, 0x10
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0xa18
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x188], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm add eax, 0x32
  _asm push eax
  _asm push 0x122
  _asm mov eax, dword ptr [ebp - 0x188]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004d9190:
  ;
}
