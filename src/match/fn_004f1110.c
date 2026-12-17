// MATCH: exact
// Oracle function at virtual address 0x004f1110. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c874;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_00406de0();
int FUN_0040bd30();
int FUN_00429f90();
int FUN_004f05b0();
int FUN_004f16f0();
int sprintf();

int FUN_004f1110()
{
  unsigned char local_pad[132];

  _asm mov dword ptr [ebp - 0x58], 0
  _asm mov dword ptr [ebp - 0x54], 0x43
  _asm push 0x26
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm call FUN_00429f90
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3af6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x64], 0x6dace0
  _asm push 0xb
  _asm push 4
  _asm push 0x35
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x64]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm add eax, 0xa
  _asm mov dword ptr [ebp - 0x50], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a32
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x68], 0x6dace0
  _asm push 0xb
  _asm push 6
  _asm push 0x35
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x68]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a2d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x6c], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0xe4
  _asm mov eax, dword ptr [ebp - 0x6c]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a2e
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x70], 0x6dace0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069c874
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x70]
  _asm push eax
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x140
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x50], 0x18b
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a2f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x74], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x74]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1a30
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x78], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm add eax, 0xc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22f3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x7c], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x1d2
  _asm mov eax, dword ptr [ebp - 0x7c]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22f4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x80], 0x6dace0
  _asm push 0xdc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm add eax, 0xc
  _asm push eax
  _asm push 0x1d2
  _asm mov eax, dword ptr [ebp - 0x80]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x54], 0x19
  _asm jmp L004f1350
L004f134d:
  _asm inc dword ptr [ebp - 0x58]
L004f1350:
  _asm cmp dword ptr [ebp - 0x58], 5
  _asm jge L004f1629
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x58]
  _asm jne L004f1392
  _asm mov byte ptr DAT_006dd4f8, 0x64
  _asm jmp L004f1399
L004f1392:
  _asm mov byte ptr DAT_006dd4f8, 0xb
L004f1399:
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0xe4
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm shl eax, 2
  _asm movsx eax, word ptr [eax + eax*8 + 0x6e8b2e]
  _asm mov eax, dword ptr [eax*4 + 0x71ce00]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x58]
  _asm jne L004f142b
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov eax, dword ptr [eax*4 + 0x69eb4c]
  _asm push eax
  _asm push 0x71b2b8
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm jmp L004f144a
L004f142b:
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm shl eax, 2
  _asm mov eax, dword ptr [eax + eax*8 + 0x6e8b30]
  _asm push eax
  _asm push 0x71b2bc
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
L004f144a:
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x14f
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp - 0x5c], 0
  _asm jmp L004f147d
L004f147a:
  _asm inc dword ptr [ebp - 0x5c]
L004f147d:
  _asm cmp dword ptr [ebp - 0x5c], 0xd
  _asm jge L004f14df
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004f14da
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp - 0x58]
  _asm jne L004f14da
  _asm inc dword ptr [ebp - 4]
L004f14da:
  _asm jmp L004f147a
L004f14df:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004f16f0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x4c], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x71b2c0
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm movsx eax, byte ptr DAT_006dd4f8
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x195
  _asm lea eax, [ebp - 0x48]
  _asm push eax
  _asm call FUN_00406de0
  _asm add esp, 0x14
  _asm cmp dword ptr [ebp - 0x4c], 0x10
  _asm jge L004f1577
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69df02]
  _asm cmp eax, dword ptr [ebp - 0x58]
  _asm jne L004f1577
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x1d2
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69def0]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69e890
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004f1620
L004f1577:
  _asm mov dword ptr [ebp - 0x60], 0
L004f157e:
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69df02]
  _asm cmp eax, dword ptr [ebp - 0x58]
  _asm je L004f15a6
  _asm cmp dword ptr [ebp - 0x60], 0x10
  _asm jge L004f15a6
  _asm inc dword ptr [ebp - 0x60]
  _asm jmp L004f157e
L004f15a6:
  _asm cmp dword ptr [ebp - 0x60], 0x10
  _asm jl L004f15f4
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x22f5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x84], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x1d2
  _asm mov eax, dword ptr [ebp - 0x84]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L004f1620
L004f15f4:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm push 0x1d2
  _asm mov eax, dword ptr [ebp - 0x60]
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69def0]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69e890
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004f1620:
  _asm add dword ptr [ebp - 0x54], 0x26
  _asm jmp L004f134d
L004f1629:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L004f16d9
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb4b]
  _asm and eax, 0xff
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x6e8b10
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb48]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004f05b0
  _asm add esp, 0xc
  _asm jmp L004f16e7
L004f16d9:
  _asm push 0
  _asm push 0
  _asm push -1
  _asm call FUN_004f05b0
  _asm add esp, 0xc
L004f16e7:
  ;
}
