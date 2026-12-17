// MATCH: exact
// Oracle function at virtual address 0x00525f40. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00638ba8;
extern int DAT_00693034;
extern int DAT_00693038;
extern int DAT_00693074;
extern int DAT_00693078;
extern int DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_004039a0();
int FUN_004087b0();
int FUN_004091c0();
int FUN_00409430();
int FUN_0040bd30();
int FUN_0040d810();
int FUN_00526450();

int FUN_00525f40()
{
  unsigned char local_pad[80];

  _asm push 0x65
  _asm call FUN_0040bd30
  _asm add esp, 4
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x233f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x30], 0x6dace0
  _asm push 0
  _asm push 0
  _asm push 0xa
  _asm push 0x16
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm push eax
  _asm call FUN_0040d810
  _asm add esp, 0x18
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x233f
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x34], 0x6dace0
  _asm push 0
  _asm push 0
  _asm push 0xdc
  _asm push 0x14
  _asm push 9
  _asm mov eax, dword ptr [ebp - 0x34]
  _asm push eax
  _asm call FUN_0040d810
  _asm add esp, 0x18
  _asm mov dword ptr [ebp - 0x24], 0xd
  _asm mov dword ptr [ebp - 0x20], 0
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm jmp L00525fe3
L00525fe0:
  _asm inc dword ptr [ebp - 0x1c]
L00525fe3:
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm cmp dword ptr [ebp - 0x1c], eax
  _asm jge L00526068
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L00526063
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax*4 + 0x69f621]
  _asm test eax, eax
  _asm jl L0052603d
  _asm inc dword ptr [ebp - 0x20]
L0052603d:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax*4 + 0x69f622]
  _asm test eax, eax
  _asm jl L00526063
  _asm inc dword ptr [ebp - 0x20]
L00526063:
  _asm jmp L00525fe0
L00526068:
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm and eax, 0xfffffffe
  _asm mov dword ptr [ebp - 0x20], eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov dword ptr [ebp - 0x28], 0
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm jmp L00526096
L00526093:
  _asm inc dword ptr [ebp - 0x1c]
L00526096:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm cmp dword ptr [ebp - 0x10], eax
  _asm jle L0052622b
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm and eax, 0xfffffffe
  _asm sar eax, 0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*2 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L00526226
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm and eax, 0xfffffffe
  _asm sar eax, 0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm and ecx, 1
  _asm movsx eax, byte ptr [ecx + eax*2 + 0x69f621]
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm cmp dword ptr [ebp - 0x2c], 0
  _asm jl L00526226
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x22]
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov dword ptr [ebp - 0x24], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_004087b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cmp dword ptr [ebp - 0x28], eax
  _asm jl L00526165
  _asm mov dword ptr [ebp - 0x14], 0x14a
  _asm jmp L0052616c
L00526165:
  _asm mov dword ptr [ebp - 0x14], 0x14
L0052616c:
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cmp dword ptr [ebp - 0x28], eax
  _asm jl L0052618c
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm sub eax, dword ptr [ebp - 0x20]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [ebp - 0x38], eax
  _asm jmp L00526198
L0052618c:
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [ebp - 0x38], eax
L00526198:
  _asm mov eax, dword ptr DAT_006f7344
  _asm push eax
  _asm push 0x20
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0x38]
  _asm add eax, 0x57
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm and eax, 0xfffffffe
  _asm sar eax, 0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*2 + 0x69eb32]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_00409430
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm cmp dword ptr [ebp - 0x28], eax
  _asm jl L005261fb
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm sub eax, dword ptr [ebp - 0x20]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [ebp - 0x3c], eax
  _asm jmp L00526207
L005261fb:
  _asm mov eax, dword ptr [ebp - 0x28]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [ebp - 0x3c], eax
L00526207:
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm add eax, 0x57
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0x14
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm inc dword ptr [ebp - 0x28]
L00526226:
  _asm jmp L00526093
L0052622b:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2749
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x40], 0x6dace0
  _asm push 0
  _asm push 0x159
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x40]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L00526271
L0052626e:
  _asm inc dword ptr [ebp - 4]
L00526271:
  _asm cmp dword ptr [ebp - 4], 3
  _asm jge L0052636d
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x96
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr DAT_006f7344
  _asm add eax, 0xa000
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm push 0x3e
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x1cc
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr DAT_006f7344
  _asm add eax, 0xa000
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm push 0x3e
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
  _asm cmp dword ptr [ebp - 4], 3
  _asm jge L00526326
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*4]
  _asm add eax, 0x16b
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov dword ptr [ebp - 0x14], 0x14
  _asm mov eax, dword ptr DAT_006f7344
  _asm add eax, 0xa000
  _asm push eax
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm call FUN_004091c0
  _asm add esp, 0x18
L00526326:
  _asm push 0xff
  _asm push 0x6dace0
  _asm mov eax, dword ptr [ebp - 4]
  _asm add eax, 0x206c
  _asm push eax
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x44], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0x19
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x44]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0052626e
L0052636d:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2521
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x48], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr DAT_00693038
  _asm sub eax, 0x14
  _asm push eax
  _asm mov eax, dword ptr DAT_00693034
  _asm add eax, 0x1c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2685
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x4c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr DAT_00693038
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_00693034
  _asm add eax, 0x1c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2686
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x50], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr DAT_00693078
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr DAT_00693074
  _asm add eax, 0x1c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm push 0
  _asm call FUN_00526450
  _asm add esp, 4
L0052643d:
  ;
}
