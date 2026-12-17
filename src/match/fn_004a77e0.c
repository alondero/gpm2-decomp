// MATCH: exact
// Oracle function at virtual address 0x004a77e0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_005498d8;
extern int DAT_0054cb58;
extern int DAT_0057b294;
extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_006610f8;
extern int DAT_0069c994;
extern int DAT_0069cbb0;
extern int DAT_0069cbca;
extern int DAT_0069cbe4;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006e932c;
extern int DAT_00713cf0;
extern int DAT_00717610;
extern int DAT_0071c800;
extern int DAT_00720898;
int FUN_00403340();
int FUN_004076e0();
int FUN_00407790();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ea90();
int FUN_00450010();
int FUN_004a2100();
int FUN_004b4010();
int FUN_004f4b30();
int FUN_00506c40();
int FUN_00507f90();
int FUN_0050ada0();
int FUN_00533c90();

int FUN_004a77e0()
{
  unsigned char local_pad[60];

  _asm call FUN_004f4b30
  _asm push 0
  _asm call FUN_00533c90
  _asm add esp, 4
  _asm mov dword ptr DAT_0069c994, 0
  _asm mov byte ptr DAT_006610f8, 0
  _asm push 0x6270
  _asm mov eax, dword ptr DAT_00713cf0
  _asm push eax
  _asm push 0x718b70
  _asm call FUN_00403340
  _asm add esp, 0xc
  _asm push 1
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call dword ptr DAT_00720898
  _asm mov eax, dword ptr DAT_006e8ed0
  _asm mov dword ptr DAT_006dc704, eax
  _asm push 0x14a0
  _asm mov eax, dword ptr DAT_006dc704
  _asm push eax
  _asm push 0x718b7c
  _asm call FUN_00403340
  _asm add esp, 0xc
  _asm push 0x407550
  _asm call FUN_004a2100
  _asm add esp, 4
  _asm push 0x407550
  _asm push 0x4a8080
  _asm push 0x4a7c00
  _asm call FUN_0044e0e0
  _asm add esp, 0xc
  _asm push 0
  _asm push 7
  _asm push 1
  _asm push 0x400d
  _asm push 2
  _asm push 0x199
  _asm push 0x23a
  _asm push 0x718b88
  _asm push 2
  _asm call FUN_0044e240
  _asm add esp, 0x24
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a78d7
  _asm push 1
  _asm call FUN_00450010
  _asm add esp, 4
  _asm mov dword ptr DAT_0057b294, 0
  _asm mov dword ptr DAT_005498d8, 0
  _asm mov eax, dword ptr DAT_005498d8
  _asm mov dword ptr DAT_0054cb58, eax
  _asm mov byte ptr DAT_0071c800, 1
L004a78d7:
  _asm push 0
  _asm call FUN_0044ea90
  _asm add esp, 4
  _asm movsx eax, word ptr DAT_0069cbb0
  _asm mov dword ptr [ebp - 0x14], eax
  _asm movsx eax, word ptr DAT_0069cbca
  _asm mov dword ptr [ebp - 0x18], eax
  _asm movsx eax, word ptr DAT_0069cbe4
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a7a12
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004a7a12
  _asm mov dword ptr [ebp - 0x38], 0x4e
  _asm mov dword ptr [ebp - 0x34], 0
  _asm mov dword ptr [ebp - 0x30], 2
  _asm mov dword ptr [ebp - 0x2c], 0
  _asm mov dword ptr [ebp - 0x28], 0
  _asm mov dword ptr [ebp - 0x24], 0
  _asm mov dword ptr [ebp - 0x20], 0
  _asm mov dword ptr [ebp - 0x3c], 0
  _asm jmp L004a7959
L004a7956:
  _asm inc dword ptr [ebp - 0x3c]
L004a7959:
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm cmp dword ptr DAT_0057b2ea, eax
  _asm jle L004a79f5
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm cmp eax, dword ptr [ebp - 0x3c]
  _asm jne L004a7997
  _asm mov dword ptr [ebp - 0x30], 2
  _asm jmp L004a79f0
L004a7997:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm cmp eax, dword ptr [ebp - 0x3c]
  _asm je L004a79dd
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm cmp eax, dword ptr [ebp - 0x3c]
  _asm jne L004a79e9
L004a79dd:
  _asm mov dword ptr [ebp - 0x30], 3
  _asm jmp L004a79f0
L004a79e9:
  _asm mov dword ptr [ebp - 0x30], 5
L004a79f0:
  _asm jmp L004a7956
L004a79f5:
  _asm push 0x1c
  _asm lea eax, [ebp - 0x38]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x3c]
  _asm push eax
  _asm push 0
  _asm push 0x52
  _asm call FUN_00506c40
  _asm add esp, 0x18
  _asm jmp L004a7b1b
L004a7a12:
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004a7a6c
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 2
  _asm push 0
  _asm push 0x4e
  _asm call FUN_004b4010
  _asm add esp, 0x1c
  _asm jmp L004a7b1b
L004a7a6c:
  _asm mov eax, dword ptr [ebp - 0x18]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm je L004a7aea
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004a7b05
L004a7aea:
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 3
  _asm push 0
  _asm push 0x4e
  _asm call FUN_004b4010
  _asm add esp, 0x1c
  _asm jmp L004a7b1b
L004a7b05:
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 0
  _asm push 5
  _asm push 1
  _asm push 0x4e
  _asm call FUN_004b4010
  _asm add esp, 0x1c
L004a7b1b:
  _asm push 0x7d0
  _asm call FUN_00507f90
  _asm add esp, 4
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a7b4f
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004a7b4f
  _asm push 0x1388
  _asm call FUN_00507f90
  _asm add esp, 4
L004a7b4f:
  _asm push 5
  _asm push 0x4a8000
  _asm call FUN_00407790
  _asm add esp, 8
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004a7bdc
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004a7bd7
  _asm mov dword ptr [ebp - 0x10], 3
  _asm movsx eax, word ptr DAT_0069cbb0
  _asm mov dword ptr [ebp - 0xc], eax
  _asm movsx eax, word ptr DAT_0069cbca
  _asm mov dword ptr [ebp - 8], eax
  _asm movsx eax, word ptr DAT_0069cbe4
  _asm mov dword ptr [ebp - 4], eax
  _asm push 0x10
  _asm lea eax, [ebp - 0x10]
  _asm push eax
  _asm push 0
  _asm push 0xfe
  _asm push 0
  _asm push 0x1d
  _asm call FUN_00506c40
  _asm add esp, 0x18
  _asm call FUN_0050ada0
  _asm mov dword ptr DAT_00717610, 1
  _asm push 0x1388
  _asm push 0x4a8080
  _asm call FUN_004076e0
  _asm add esp, 8
L004a7bd7:
  _asm jmp L004a7bee
L004a7bdc:
  _asm push 0x2710
  _asm push 0x4a8080
  _asm call FUN_004076e0
  _asm add esp, 8
L004a7bee:
  ;
}
