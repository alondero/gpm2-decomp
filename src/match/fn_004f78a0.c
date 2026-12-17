// MATCH: exact
// Oracle function at virtual address 0x004f78a0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006dd4f4;
extern int DAT_006f7380;
extern int DAT_00713cf4;
extern int DAT_00713d40;
extern int DAT_00717604;
extern int DAT_0071b320;
extern int DAT_0071b33c;
extern int DAT_00720590;
extern int DAT_007205fc;
extern int DAT_00720600;
int FUN_004013c0();
int FUN_00408740();
int FUN_0044dfc0();
int FUN_0044e120();
int FUN_004f4bd0();
int FUN_004f50e0();
int FUN_004f5250();
int FUN_004f7d80();
int FUN_004f81f0();
int WinGGetDIBPointer();

int FUN_004f78a0()
{
  unsigned char local_pad[1092];

  _asm mov dword ptr [ebp - 0x440], 0
  _asm mov dword ptr [ebp - 0xc], 1
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov dword ptr [ebp - 4], eax
  _asm jmp L004f78d0
L004f78ca:
  _asm inc dword ptr [ebp - 0x440]
L004f78d0:
  _asm cmp dword ptr [ebp - 0x440], 7
  _asm jge L004f7920
  _asm mov eax, dword ptr [ebp - 0x440]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x58abc8], 0
  _asm jne L004f791b
  _asm mov eax, dword ptr [ebp - 0x440]
  _asm mov dword ptr DAT_0071b33c, eax
  _asm mov dword ptr [ebp - 0xc], 0
  _asm jmp L004f7920
L004f791b:
  _asm jmp L004f78ca
L004f7920:
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004f7931
  _asm xor eax, eax
  _asm jmp L004f7d72
L004f7931:
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov dword ptr [ebp - 0x14], eax
  _asm mov dword ptr [ebp - 0x440], 0
  _asm jmp L004f794e
L004f7948:
  _asm inc dword ptr [ebp - 0x440]
L004f794e:
  _asm cmp dword ptr [ebp - 0x440], 7
  _asm jge L004f79d1
  _asm mov eax, dword ptr [ebp - 0x440]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x58abc8], 0
  _asm je L004f79cc
  _asm mov eax, dword ptr [ebp - 0x440]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm cmp dword ptr [eax + eax*4 + 0x58abc0], ecx
  _asm jne L004f79cc
  _asm mov eax, dword ptr [ebp - 0x440]
  _asm mov dword ptr DAT_0071b33c, eax
  _asm mov eax, dword ptr [ebp - 0x440]
  _asm push eax
  _asm call FUN_004f50e0
  _asm add esp, 4
  _asm xor eax, eax
  _asm jmp L004f7d72
L004f79cc:
  _asm jmp L004f7948
L004f79d1:
  _asm cmp dword ptr DAT_0071b33c, 0
  _asm jne L004f79e5
  _asm xor eax, eax
  _asm jmp L004f7d72
L004f79e5:
  _asm call FUN_0044dfc0
  _asm mov dword ptr [ebp - 0x10], eax
  _asm mov eax, dword ptr DAT_00717604
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call dword ptr DAT_00720590
  _asm push 0
  _asm mov eax, dword ptr DAT_00713cf4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm call FUN_00408740
  _asm add esp, 0xc
  _asm mov dword ptr DAT_00713d40, 0
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov dword ptr DAT_006f7380, eax
  _asm lea eax, [ebp - 0x43c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call WinGGetDIBPointer
  _asm mov dword ptr DAT_006dd4f4, eax
  _asm test byte ptr [ebp + 0x14], 4
  _asm je L004f7a69
  _asm push 0
  _asm mov eax, dword ptr [ebp + 0x20]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x18]
  _asm push eax
  _asm call FUN_0044e120
  _asm add esp, 0x10
L004f7a69:
  _asm push 0
  _asm mov eax, dword ptr DAT_0071b33c
  _asm push eax
  _asm call FUN_004f7d80
  _asm add esp, 8
  _asm cmp dword ptr [ebp + 0x10], 0
  _asm jne L004f7a8a
  _asm mov dword ptr [ebp + 0x10], 0x71b318
L004f7a8a:
  _asm test byte ptr [ebp + 0x14], 4
  _asm je L004f7ac7
  _asm push 0x4f8620
  _asm push 0x4f8570
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0071b33c
  _asm push eax
  _asm call FUN_004f4bd0
  _asm add esp, 0x1c
  _asm mov dword ptr [ebp - 0x444], eax
  _asm jmp L004f7afd
L004f7ac7:
  _asm test byte ptr [ebp + 0x14], 2
  _asm je L004f7afd
  _asm mov eax, dword ptr [ebp + 0x1c]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x18]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm mov eax, dword ptr DAT_0071b33c
  _asm push eax
  _asm call FUN_004f4bd0
  _asm add esp, 0x1c
  _asm mov dword ptr [ebp - 0x444], eax
L004f7afd:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abc0], eax
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x590106], eax
  _asm mov eax, dword ptr [ebp - 0x444]
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abcc], eax
  _asm mov eax, dword ptr DAT_006dd4f4
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x590102], eax
  _asm mov eax, dword ptr [ebp + 0x14]
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abd4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x58abd0], eax
  _asm test byte ptr [ebp + 0x14], 4
  _asm je L004f7c06
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [eax + eax*4 + 0x58abf8], 1
  _asm jmp L004f7c29
L004f7c06:
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov dword ptr [eax + eax*4 + 0x58abf8], 0
L004f7c29:
  _asm push 0x47b80
  _asm push 0
  _asm call dword ptr DAT_00720600
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x59010e], eax
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm mov eax, dword ptr [eax + eax*4 + 0x59010e]
  _asm push eax
  _asm call dword ptr DAT_007205fc
  _asm mov ecx, dword ptr DAT_0071b33c
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*8]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm mov dword ptr [ecx + ecx*4 + 0x59010a], eax
  _asm call FUN_004013c0
  _asm cmp dword ptr [ebp - 0x444], 0
  _asm je L004f7d50
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x590106], 0
  _asm je L004f7d50
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x590102], 0
  _asm je L004f7d50
  _asm mov eax, dword ptr DAT_0071b33c
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm lea eax, [eax + eax*2]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*8]
  _asm add eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm cmp dword ptr [eax + eax*4 + 0x59010a], 0
  _asm je L004f7d50
  _asm mov eax, dword ptr DAT_0071b33c
  _asm push eax
  _asm call FUN_004f81f0
  _asm add esp, 4
  _asm test byte ptr [ebp + 0x15], 1
  _asm je L004f7d44
  _asm mov byte ptr DAT_0071b320, 0
  _asm jmp L004f7d4b
L004f7d44:
  _asm mov byte ptr DAT_0071b320, 1
L004f7d4b:
  _asm jmp L004f7d68
L004f7d50:
  _asm mov eax, dword ptr DAT_0071b33c
  _asm push eax
  _asm call FUN_004f5250
  _asm add esp, 4
  _asm mov dword ptr DAT_0071b33c, 0
L004f7d68:
  _asm mov eax, 1
  _asm jmp L004f7d72
L004f7d72:
  ;
}
