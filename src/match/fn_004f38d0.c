// MATCH: exact
// Oracle function at virtual address 0x004f38d0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_00406e20();
int FUN_00407a50();
int FUN_0044d760();
int FUN_0044ead0();
int FUN_004a6370();
int FUN_004de2e0();
int FUN_004f07e0();
int FUN_004f0f30();
int FUN_004f1dc0();
int FUN_00504890();
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

int FUN_004f38d0()
{
  unsigned char local_pad[340];

  _asm mov dword ptr [ebp - 8], 0
  _asm mov eax, 0x6dd500
  _asm add eax, 0xc8
  _asm push eax
  _asm call atoi
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x13c], eax
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004f07e0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xc], eax
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L004f3d3b
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3c]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L004f3994
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3f]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr DAT_0069c994
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm imul eax, dword ptr [ecx*4 + 0x69eb40]
  _asm mov dword ptr [ebp - 8], eax
L004f3994:
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm call FUN_004f0f30
  _asm add esp, 8
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, 0x6dd500
  _asm add eax, 0xfa
  _asm push eax
  _asm call atol
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x140], eax
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x270d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x144], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x140]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x144]
  _asm push eax
  _asm lea eax, [ebp - 0x138]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3c]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm je L004f3b0c
  _asm cmp dword ptr [ebp - 8], 0
  _asm je L004f3b0c
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3f]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jle L004f3b0c
  _asm push 0x71b304
  _asm lea eax, [ebp - 0x138]
  _asm push eax
  _asm call strcat
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2711
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x148], 0x6dace0
  _asm mov eax, dword ptr DAT_0069c994
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3c]
  _asm and eax, 0xff
  _asm shl eax, 2
  _asm lea eax, [eax + eax*8]
  _asm add eax, 0x6bec10
  _asm push eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x148]
  _asm push eax
  _asm push 0
  _asm lea eax, [ebp - 0x138]
  _asm push eax
  _asm call strchr
  _asm add esp, 8
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
L004f3b0c:
  _asm push 0x64
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, word ptr [eax*4 + 0x69f968]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm call FUN_004f1dc0
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm cmp dword ptr [ebp - 0x140], eax
  _asm jb L004f3cd3
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2221
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x14c], 0x6e8a00
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x14c]
  _asm push eax
  _asm lea eax, [ebp - 0x138]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 1
  _asm jne L004f3cce
  _asm cmp dword ptr [ebp - 8], 0
  _asm je L004f3bb8
  _asm mov eax, dword ptr [ebp - 8]
  _asm neg eax
  _asm push eax
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00407a50
  _asm add esp, 8
L004f3bb8:
  _asm mov al, byte ptr [ebp - 0x13c]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb3e], al
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3e]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb3f], al
  _asm mov al, byte ptr DAT_0069c998
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69eb3c], al
  _asm mov eax, dword ptr [ebp - 0x140]
  _asm movsx ecx, word ptr DAT_006dc7e0
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69eb40], eax
  _asm push -1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3c]
  _asm and eax, 0xff
  _asm push eax
  _asm push 2
  _asm push 0xe
  _asm push 0
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
  _asm mov eax, dword ptr [ebp - 0x13c]
  _asm push eax
  _asm mov eax, dword ptr DAT_0069c998
  _asm push eax
  _asm push 1
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm push eax
  _asm call FUN_00504890
  _asm add esp, 0x10
  _asm push 0
  _asm call FUN_00406e20
  _asm add esp, 4
  _asm push 0
  _asm call FUN_0044ead0
  _asm add esp, 4
L004f3cce:
  _asm jmp L004f3d3b
L004f3cd3:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x2221
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x150], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3aa8
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x154], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x150]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x154]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L004f3d3b:
  ;
}
