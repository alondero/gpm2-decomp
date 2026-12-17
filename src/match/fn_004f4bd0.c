// MATCH: exact
// Oracle function at virtual address 0x004f4bd0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_005b0210;
extern int DAT_005b0214;
extern int DAT_005b0218;
extern int DAT_005b021c;
extern int DAT_006be6fc;
extern int DAT_006e932c;
extern int DAT_0071b33c;
extern int DAT_007205ec;
extern int DAT_007208e8;
extern int DAT_007208ec;
extern int DAT_007208f4;
int FUN_004f50e0();
int FUN_004f89e0();
int FUN_0050a740();

int FUN_004f4bd0()
{
  unsigned char local_pad[44];

  _asm mov dword ptr [ebp - 4], 0xf0
  _asm mov dword ptr [ebp - 0xc], 0xf0
  _asm mov dword ptr [ebp - 8], 0x80000000
  _asm mov dword ptr [ebp - 0x10], 0x80000000
  _asm mov dword ptr [ebp - 0x28], 0x80000000
  _asm mov dword ptr [ebp - 0x24], 0x80000000
  _asm mov dword ptr [ebp - 0x20], 0xf0
  _asm mov dword ptr [ebp - 0x1c], 0xf0
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x58abcc], 0
  _asm jne L004f4fb3
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm call FUN_004f89e0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 4], eax
  _asm cmp dword ptr [ebp - 4], -1
  _asm je L004f4cef
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x58ab30
  _asm add eax, 4
  _asm mov dword ptr [ebp - 0x18], eax
  _asm call dword ptr DAT_007205ec
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp - 0x2c]
  _asm cmp eax, 4
  _asm jge L004f4c8a
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm and eax, 0xffff
  _asm cmp ah, 0x5f
  _asm jne L004f4caf
L004f4c8a:
  _asm push 7
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm add dword ptr [ecx + 8], eax
  _asm push 8
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm add dword ptr [ecx + 0xc], eax
  _asm jmp L004f4cd7
L004f4caf:
  _asm xor ebx, ebx
  _asm push 7
  _asm call dword ptr DAT_007208e8
  _asm sub ebx, eax
  _asm neg ebx
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub dword ptr [eax + 8], ebx
  _asm xor ebx, ebx
  _asm push 8
  _asm call dword ptr DAT_007208e8
  _asm sub ebx, eax
  _asm neg ebx
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub dword ptr [eax + 0xc], ebx
L004f4cd7:
  _asm mov eax, dword ptr [ebp - 0x2c]
  _asm and eax, 0xffff
  _asm shr eax, 8
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x2c], eax
  _asm jmp L004f4d48
L004f4cef:
  _asm lea eax, [ebp - 0x28]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm cmp dword ptr [ebp + 0x10], 0
  _asm je L004f4d2d
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ecx], eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax + 4]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ecx + 4], eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax + 8]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ecx + 8], eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax + 0xc]
  _asm mov ecx, dword ptr [ebp - 0x18]
  _asm mov dword ptr [ecx + 0xc], eax
L004f4d2d:
  _asm call FUN_0050a740
  _asm test eax, eax
  _asm jne L004f4d48
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub dword ptr [eax + 8], 4
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm sub dword ptr [eax + 0xc], 2
L004f4d48:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax]
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax + 4]
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax + 8]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov eax, dword ptr [eax + 0xc]
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov dword ptr DAT_005b0210, eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov dword ptr DAT_005b0214, eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov dword ptr DAT_005b0218, eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov dword ptr DAT_005b021c, eax
  _asm test byte ptr [ebp + 0x14], 0x10
  _asm je L004f4db2
  _asm push 5
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm add dword ptr [ebp - 4], eax
  _asm push 6
  _asm call dword ptr DAT_007208e8
  _asm add dword ptr [ebp - 0xc], eax
  _asm jmp L004f4ddd
L004f4db2:
  _asm push 7
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm add dword ptr [ebp - 4], eax
  _asm push 8
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm add dword ptr [ebp - 0xc], eax
  _asm xor ebx, ebx
  _asm push 6
  _asm call dword ptr DAT_007208e8
  _asm sub ebx, eax
  _asm neg ebx
  _asm sub dword ptr [ebp - 0xc], ebx
L004f4ddd:
  _asm push 4
  _asm call dword ptr DAT_007208e8
  _asm add dword ptr [ebp - 0xc], eax
  _asm test byte ptr [ebp + 0x14], 0x20
  _asm je L004f4eb6
  _asm cmp dword ptr [ebp + 0x10], 0
  _asm je L004f4eb6
  _asm test byte ptr [ebp + 0x14], 0x10
  _asm je L004f4e29
  _asm push 5
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm add dword ptr [ecx + 8], eax
  _asm push 6
  _asm call dword ptr DAT_007208e8
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm add dword ptr [ecx + 0xc], eax
  _asm jmp L004f4e5d
L004f4e29:
  _asm push 7
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm add dword ptr [ecx + 8], eax
  _asm push 8
  _asm call dword ptr DAT_007208e8
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm add dword ptr [ecx + 0xc], eax
  _asm xor ebx, ebx
  _asm push 6
  _asm call dword ptr DAT_007208e8
  _asm sub ebx, eax
  _asm neg ebx
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm sub dword ptr [eax + 0xc], ebx
L004f4e5d:
  _asm push 4
  _asm call dword ptr DAT_007208e8
  _asm mov ecx, dword ptr [ebp + 0x10]
  _asm add dword ptr [ecx + 0xc], eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax + 8]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x590112], eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov eax, dword ptr [eax + 0xc]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x590116], eax
  _asm jmp L004f4ef8
L004f4eb6:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [eax + eax*4 + 0x590112], 0x27e
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [eax + eax*4 + 0x590116], 0x1cc
L004f4ef8:
  _asm mov dword ptr [ebp - 0x14], 0xcf0000
  _asm test byte ptr [ebp + 0x14], 0x10
  _asm je L004f4f10
  _asm and dword ptr [ebp - 0x14], 0xfffaffff
L004f4f10:
  _asm test byte ptr [ebp + 0x14], 0x40
  _asm je L004f4f21
  _asm and dword ptr [ebp - 0x14], 0xfff7ffff
L004f4f21:
  _asm test byte ptr [ebp + 0x14], 0x80
  _asm je L004f4f32
  _asm and dword ptr [ebp - 0x14], 0xfffdffff
L004f4f32:
  _asm push 0
  _asm mov eax, dword ptr DAT_006be6fc
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x18]
  _asm push eax
  _asm push 0x71b330
  _asm push 0
  _asm call dword ptr DAT_007208ec
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abcc], eax
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abd0], eax
  _asm mov eax, dword ptr [ebp + 0x1c]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov dword ptr [ecx*4 + 0x58ab10], eax
L004f4fb3:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x58abcc], 0
  _asm je L004f5029
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abc0], eax
  _asm push 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov eax, dword ptr [eax + eax*4 + 0x58abcc]
  _asm push eax
  _asm call dword ptr DAT_007208f4
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004f50e0
  _asm add esp, 4
L004f5029:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov eax, dword ptr [eax + eax*4 + 0x58abcc]
  _asm jmp L004f504b
L004f504b:
  ;
}
