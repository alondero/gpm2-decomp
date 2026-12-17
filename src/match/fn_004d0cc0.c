// MATCH: exact
// Oracle function at virtual address 0x004d0cc0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00645d02;
extern int DAT_006adb1e;
extern int DAT_006dc7e0;
extern int DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715080;
extern int DAT_00715090;
extern int DAT_00716120;
extern int DAT_00717610;
extern int DAT_007208a0;
int FUN_00409dc0();
int FUN_0044d760();
int FUN_0044ead0();
int FUN_00450ad0();
int FUN_004695a0();
int FUN_00475390();
int FUN_004a63f0();
int FUN_004c3df0();
int FUN_004d0030();
int FUN_004d0200();
int FUN_004d15d0();
int FUN_004d1de0();
int sprintf();

int FUN_004d0cc0()
{
  unsigned char local_pad[288];

  _asm movsx eax, word ptr DAT_00716120
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm mov eax, dword ptr DAT_00717610
  _asm mov dword ptr [ebp - 0x120], eax
  _asm jmp L004d14c5
L004d0cf6:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm je L004d0d10
  _asm push 0
  _asm call FUN_00409dc0
  _asm add esp, 4
L004d0d10:
  _asm jmp L004d14e4
L004d0d15:
  _asm mov dword ptr [ebp - 0xe0], 0
  _asm mov dword ptr [ebp - 0xd8], 0
  _asm jmp L004d0d34
L004d0d2e:
  _asm inc dword ptr [ebp - 0xd8]
L004d0d34:
  _asm cmp dword ptr [ebp - 0xd8], 3
  _asm jge L004d0d7c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xd8]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm cmp eax, dword ptr [ebp - 0xd0]
  _asm jge L004d0d77
  _asm inc dword ptr [ebp - 0xe0]
L004d0d77:
  _asm jmp L004d0d2e
L004d0d7c:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jl L004d0ec2
  _asm cmp dword ptr [ebp - 0xe0], 0
  _asm jne L004d0ec2
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69eb66]
  _asm and eax, 0xffff
  _asm cmp eax, dword ptr [ebp - 0xcc]
  _asm jge L004d0ec2
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eb6c], 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax*4 + 0x69eb68], 0
  _asm mov eax, dword ptr [ebp - 0xcc]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov word ptr [ecx*4 + 0x69eb66], ax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004d15d0
  _asm add esp, 4
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004d0ec2:
  _asm movsx eax, word ptr DAT_00645d02
  _asm cmp eax, 0xa
  _asm jne L004d0f0b
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004d0f01
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je L004d0f01
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm push 0xfe
  _asm call FUN_004d1de0
  _asm add esp, 8
L004d0f01:
  _asm call FUN_004c3df0
  _asm jmp L004d0f17
L004d0f0b:
  _asm mov byte ptr DAT_00715080, 0xff
  _asm call FUN_004695a0
L004d0f17:
  _asm jmp L004d14e4
L004d0f1c:
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L004d0f45
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0xec], eax
  _asm jmp L004d0f59
L004d0f45:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0xec], eax
L004d0f59:
  _asm cmp dword ptr [ebp - 0xec], 0x64
  _asm jge L004d14b6
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xa
  _asm jne L004d0f8f
  _asm mov eax, dword ptr DAT_00715090
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x6e574c]
  _asm mov dword ptr [ebp - 0xe0], eax
  _asm jmp L004d0fa3
L004d0f8f:
  _asm mov eax, dword ptr DAT_00717610
  _asm shl eax, 6
  _asm mov eax, dword ptr [eax + 0x692f9c]
  _asm mov dword ptr [ebp - 0xe0], eax
L004d0fa3:
  _asm test byte ptr DAT_00717610, 1
  _asm je L004d1207
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov al, byte ptr [eax + ecx + 0x6b4808]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm je L004d1056
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26ee
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf4], 0x6dace0
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 2
  _asm jne L004d1056
  _asm jmp L004d14e4
L004d1056:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm mov eax, dword ptr [eax + 0x69def6]
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jbe L004d119a
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f3
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x719a08
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf8]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xfc], 0x6e8a00
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xfc]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 1
  _asm jne L004d1195
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov byte ptr [eax + ecx + 0x6b4808], 1
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
L004d1195:
  _asm jmp L004d1202
L004d119a:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x100], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x104], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x100]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x104]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004d1202:
  _asm jmp L004d14b1
L004d1207:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp - 0xe0]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm movsx eax, word ptr [eax + ecx + 0x6b47fa]
  _asm cmp eax, dword ptr [ebp - 0xd0]
  _asm jne L004d12ad
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x108], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f0
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10c], 0x6dace0
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x108]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 2
  _asm jne L004d12ad
  _asm jmp L004d14e4
L004d12ad:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb6c]
  _asm and eax, 0xff
  _asm cmp eax, 0x64
  _asm jl L004d12ea
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm mov dword ptr [ebp - 0xdc], eax
  _asm jmp L004d1319
L004d12ea:
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69eb66]
  _asm and eax, 0xffff
  _asm sub eax, 0x7cc
  _asm mov dword ptr [ebp - 0xdc], eax
L004d1319:
  _asm push 1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004d0030
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xd4], eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xd4]
  _asm cmp dword ptr [eax*4 + 0x69f4ec], ecx
  _asm jbe L004d1449
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f2
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x110], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0x719a0c
  _asm call FUN_004a63f0
  _asm add esp, 8
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm add eax, 0x7cc
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x110]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x114], 0x6e8a00
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 1
  _asm jne L004d1444
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004d0200
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm push 0xf
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
L004d1444:
  _asm jmp L004d14b1
L004d1449:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x26ef
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x118], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x26f1
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x11c], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x118]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x11c]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004d14b1:
  _asm jmp L004d14bb
L004d14b6:
  _asm call FUN_00450ad0
L004d14bb:
  _asm jmp L004d14e4
  _asm jmp L004d14e4
L004d14c5:
  _asm cmp dword ptr [ebp - 0x120], 0
  _asm je L004d0cf6
  _asm cmp dword ptr [ebp - 0x120], 1
  _asm je L004d0d15
  _asm jmp L004d0f1c
L004d14e4:
  ;
}
