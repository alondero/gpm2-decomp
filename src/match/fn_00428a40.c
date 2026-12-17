// MATCH: exact
// Oracle function at virtual address 0x00428a40. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c920;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern int DAT_006b7414;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern int DAT_006dc7e0;
extern int DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006e8eec;
extern int DAT_006e9328;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004087b0();
int FUN_004290b0();
int FUN_00429720();
int FUN_0042b270();
int FUN_0042b350();
int FUN_004417d0();
int FUN_00477ad0();
int FUN_004a6370();
int FUN_004a63f0();
int sprintf();

int FUN_00428a40()
{
  unsigned char local_pad[444];

  _asm mov dword ptr [ebp - 0x138], 0x54
  _asm mov eax, dword ptr DAT_006e8eec
  _asm add eax, 0x19
  _asm mov dword ptr [ebp - 0x134], eax
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm movsx eax, byte ptr DAT_006e9328
  _asm cmp eax, 8
  _asm jne L004290a6
  _asm mov eax, dword ptr DAT_006b7568
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x140], eax
  _asm mov eax, dword ptr DAT_006b7568
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb22]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x140]
  _asm push eax
  _asm call FUN_0042b270
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x13c], eax
  _asm cmp dword ptr DAT_006e8b04, 0xe
  _asm jne L00428d52
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_0042b350
  _asm add esp, 4
  _asm test eax, eax
  _asm je L00428b4e
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3bb2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x198], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x198]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00428b99
L00428b4e:
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x220c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x19c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x19c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00428b99:
  _asm cmp dword ptr DAT_006b7414, 0
  _asm je L00428d4d
  _asm lea eax, [ebp - 0x190]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c920
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1feb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a0], 0x6dace0
  _asm lea eax, [ebp - 0x190]
  _asm push eax
  _asm mov eax, dword ptr DAT_006b7414
  _asm push eax
  _asm push 0x715f3c
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a0]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fec
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a4]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm cmp dword ptr [ebp - 0x13c], 0
  _asm je L00428d4d
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fe0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1a8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm add eax, 4
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x140]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm shl ecx, 2
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eee4]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm lea eax, [ebp - 0x190]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1a8]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L00428d4d:
  _asm jmp L004290a6
L00428d52:
  _asm mov eax, dword ptr DAT_0069c99c
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x194], eax
  _asm mov eax, dword ptr DAT_006b7424
  _asm push eax
  _asm call FUN_00429720
  _asm add esp, 4
  _asm test eax, eax
  _asm jne L00428e55
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3b8a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1ac], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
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
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1ac]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm jmp L004290a6
  _asm jmp L00428f53
L00428e55:
  _asm mov eax, dword ptr [ebp - 0x194]
  _asm push eax
  _asm call FUN_004290b0
  _asm add esp, 4
  _asm test eax, eax
  _asm je L00428e79
  _asm cmp dword ptr [ebp - 0x194], 0
  _asm jge L00428ec2
L00428e79:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fea
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L00428f53
L00428ec2:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2782
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x194]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb29]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c994
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x138], 0x10
L00428f53:
  _asm add dword ptr [ebp - 0x138], 0x20
  _asm cmp dword ptr DAT_006b7414, 0
  _asm je L00428fe2
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1feb
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1b8], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c920
  _asm push eax
  _asm mov eax, dword ptr DAT_006b7414
  _asm push eax
  _asm push 0x715f40
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1b8]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm add dword ptr [ebp - 0x138], 0x20
L00428fe2:
  _asm cmp dword ptr [ebp - 0x13c], 0
  _asm je L004290a6
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fe0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1bc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c99c
  _asm add eax, 4
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x140]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm shl ecx, 2
  _asm mov al, byte ptr [ecx + eax*4 + 0x69eee4]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm push eax
  _asm lea eax, [ebp - 0x190]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1bc]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x14
  _asm add dword ptr [ebp - 0x138], 0x10
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x134]
  _asm push eax
  _asm lea eax, [ebp - 0x130]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L004290a6:
  ;
}
