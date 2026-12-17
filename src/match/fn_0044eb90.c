// MATCH: exact
// Oracle function at virtual address 0x0044eb90. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00692f6c;
extern int DAT_00695f14;
extern int DAT_006dd4f8;
extern int DAT_006f7350;
extern int DAT_006f7378;
int FUN_004039a0();
int FUN_00405530();
int FUN_004091c0();
int FUN_004097f0();
int FUN_00409980();
int FUN_0044ac50();
int FUN_0044d670();
int FUN_0044d6a0();
int FUN_0044f3c0();
int FUN_0046f3a0();

int FUN_0044eb90()
{
  unsigned char local_pad[48];

  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm mov dword ptr [ebp - 0x20], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f98]
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp - 8], 0
  _asm cmp dword ptr [ebp + 8], -1
  _asm je L0044ec17
  _asm cmp dword ptr [ebp + 8], 0x270f
  _asm je L0044ec17
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm test byte ptr [eax + 0x692fac], 1
  _asm je L0044ec1c
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm test byte ptr [eax + 0x692fac], 2
  _asm jne L0044ec1c
L0044ec17:
  _asm jmp L0044f3b2
L0044ec1c:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 4
  _asm je L0044f364
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 9
  _asm je L0044f364
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 0xa
  _asm je L0044f364
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm mov dword ptr [ebp - 0x28], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm sub eax, dword ptr [ebp - 0x28]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm sub eax, dword ptr [ebp - 0x2c]
  _asm mov dword ptr [ebp - 0x24], eax
  _asm test byte ptr [ebp + 0xc], 0x40
  _asm je L0044ecc3
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f90]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov dword ptr [ebp - 4], 1
  _asm mov dword ptr [ebp - 8], 1
  _asm jmp L0044ecd2
L0044ecc3:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f94]
  _asm mov dword ptr [ebp - 0x10], eax
L0044ecd2:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 8
  _asm je L0044ed0b
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 0x10
  _asm je L0044ed0b
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 0x20
  _asm jne L0044ed67
L0044ed0b:
  _asm push 0x6db300
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044ed37
  _asm jmp L0044f3b2
L0044ed37:
  _asm push 0x14
  _asm push 0x14
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L0044f3b2
  _asm jmp L0044f043
L0044ed67:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 0x11
  _asm jne L0044ede1
  _asm push 0x651b80
  _asm push 0x1c
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044eda6
  _asm jmp L0044f3b2
L0044eda6:
  _asm push 0x1e
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L0044f3b2
  _asm jmp L0044f043
L0044ede1:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 0xffff8000
  _asm jne L0044ee76
  _asm mov eax, dword ptr DAT_006f7350
  _asm push eax
  _asm push 0x14
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm shl ecx, 6
  _asm sub eax, dword ptr [ecx + 0x692f74]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044ee3b
  _asm jmp L0044f3b2
L0044ee3b:
  _asm push 0x14
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f7c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L0044f3b2
  _asm jmp L0044f043
L0044ee76:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 2
  _asm jne L0044ef27
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f98], -2
  _asm jne L0044ef27
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm test byte ptr [eax + 0x692fac], 1
  _asm je L0044eeb4
  _asm jmp L0044f3b2
L0044eeb4:
  _asm push 0x6dfb10
  _asm push 0x20
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044eee0
  _asm jmp L0044f3b2
L0044eee0:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d670
  _asm add esp, 0x10
  _asm jmp L0044f3b2
  _asm jmp L0044f043
L0044ef27:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 3
  _asm jne L0044efc7
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f90]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x690a10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f8c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0046f3a0
  _asm add esp, 0x10
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044ef80
  _asm jmp L0044f3b2
L0044ef80:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d670
  _asm add esp, 0x10
  _asm jmp L0044f3b2
  _asm jmp L0044f043
L0044efc7:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 0xb
  _asm jne L0044f043
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0044ac50
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp + 8]
  _asm cmp dword ptr DAT_00695f14, eax
  _asm jne L0044f009
  _asm push 0
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0044f3c0
  _asm add esp, 0xc
L0044f009:
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044f018
  _asm jmp L0044f3b2
L0044f018:
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm jmp L0044f3b2
L0044f043:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f84], 0
  _asm jne L0044f0ea
  _asm push 0x6dfb10
  _asm push 0x20
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm inc dword ptr [ebp - 0x10]
  _asm cmp dword ptr [ebp - 0x1c], 0
  _asm jle L0044f0c1
  _asm mov dword ptr [ebp - 0x30], 0
  _asm jmp L0044f08f
L0044f08c:
  _asm inc dword ptr [ebp - 0x30]
L0044f08f:
  _asm mov eax, dword ptr [ebp - 0x30]
  _asm cmp dword ptr [ebp - 0x1c], eax
  _asm jle L0044f0c1
  _asm add dword ptr [ebp - 0x14], 0x20
  _asm push 0x6dfb10
  _asm push 0x20
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm jmp L0044f08c
L0044f0c1:
  _asm inc dword ptr [ebp - 0x10]
  _asm add dword ptr [ebp - 0x14], 0x20
  _asm push 0x6dfb10
  _asm push 0x20
  _asm push 0x20
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm jmp L0044f20a
L0044f0ea:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f9c], 0x81
  _asm jne L0044f157
  _asm cmp dword ptr [ebp - 0x10], 0
  _asm jl L0044f12f
  _asm push 0xe
  _asm mov eax, dword ptr DAT_00692f6c
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_00409980
  _asm add esp, 0x1c
  _asm jmp L0044f152
L0044f12f:
  _asm push 0xe
  _asm mov eax, dword ptr DAT_006f7378
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm neg eax
  _asm dec eax
  _asm push eax
  _asm call FUN_00409980
  _asm add esp, 0x1c
L0044f152:
  _asm jmp L0044f1a5
L0044f157:
  _asm cmp dword ptr [ebp - 0x10], 0
  _asm jl L0044f184
  _asm mov eax, dword ptr DAT_00692f6c
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
  _asm jmp L0044f1a5
L0044f184:
  _asm mov eax, dword ptr DAT_006f7378
  _asm push eax
  _asm push 0x2c
  _asm push 0x3c
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm neg eax
  _asm dec eax
  _asm push eax
  _asm call FUN_004097f0
  _asm add esp, 0x18
L0044f1a5:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm test byte ptr [eax + 0x692fac], 2
  _asm je L0044f1d9
  _asm push 0x6b9560
  _asm push 0x24
  _asm push 0x28
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add eax, 0xa
  _asm push eax
  _asm push 0
  _asm call FUN_004091c0
  _asm add esp, 0x18
L0044f1d9:
  _asm mov eax, dword ptr [ebp + 8]
  _asm cmp dword ptr DAT_00695f14, eax
  _asm jne L0044f20a
  _asm sub dword ptr [ebp - 0x28], 5
  _asm sub dword ptr [ebp - 0x2c], 5
  _asm add dword ptr [ebp - 0x18], 0xa
  _asm add dword ptr [ebp - 0x24], 0xa
  _asm push 0
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0044f3c0
  _asm add esp, 0xc
L0044f20a:
  _asm mov byte ptr DAT_006dd4f8, 0xb
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692f70], 2
  _asm jne L0044f253
  _asm add dword ptr [ebp - 0xc], 0x28
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0x20]
  _asm add eax, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x690a10]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
  _asm jmp L0044f297
L0044f253:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f8c]
  _asm add eax, dword ptr [ebp - 4]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm push 0xb
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, dword ptr [ebp - 8]
  _asm add eax, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax*2 + 0x690a10]
  _asm push eax
  _asm call FUN_004039a0
  _asm add esp, 0x10
L0044f297:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm cmp dword ptr [eax + 0x692fa0], 0
  _asm je L0044f364
  _asm push 0xa
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, dword ptr [ebp - 8]
  _asm add eax, 0x13
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa0]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm shl ecx, 6
  _asm add eax, dword ptr [ecx + 0x692fa4]
  _asm add eax, dword ptr [ebp - 0xc]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, dword ptr [ebp - 8]
  _asm add eax, 0x13
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa4]
  _asm add eax, dword ptr [ebp - 0xc]
  _asm dec eax
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
  _asm push 0xb
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, dword ptr [ebp - 8]
  _asm add eax, 0x14
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa0]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm shl ecx, 6
  _asm add eax, dword ptr [ecx + 0x692fa4]
  _asm add eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm add eax, dword ptr [ebp - 8]
  _asm add eax, 0x14
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa4]
  _asm add eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_00405530
  _asm add esp, 0x14
L0044f364:
  _asm test byte ptr [ebp + 0xc], 4
  _asm je L0044f373
  _asm jmp L0044f3b2
L0044f373:
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f80]
  _asm add eax, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692fa8]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f78]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f74]
  _asm push eax
  _asm call FUN_0044d670
  _asm add esp, 0x10
L0044f3b2:
  ;
}
