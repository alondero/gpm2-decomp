// MATCH: exact
// Oracle function at virtual address 0x0047da40. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_0044d760();
int FUN_0047de60();
int FUN_004a6370();
int FUN_004de2e0();
int sprintf();

int FUN_0047da40()
{
  unsigned char local_pad[240];

  _asm mov dword ptr [ebp - 0xd0], 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xcc], eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov al, byte ptr [eax + 0x680380]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0047db00
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1fa5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd4], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fa4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xd8], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xd4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm xor eax, eax
  _asm jmp L0047de56
L0047db00:
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov al, byte ptr [eax + 0x718480]
  _asm and eax, 0xff
  _asm test al, 8
  _asm je L0047dc67
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fa6
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xdc], 0x6dace0
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xdc]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1fa5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe0], 0x6e8a00
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0xe0]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 6
  _asm jne L0047dc60
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm mov byte ptr [ecx + eax*4 + 0x69ee10], 0x1a
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm shl edx, 2
  _asm mov dword ptr [edx + ecx*4 + 0x69ee24], eax
  _asm mov al, byte ptr [ebp + 0x14]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm mov byte ptr [edx + ecx*4 + 0x69ee74], al
  _asm mov al, byte ptr [ebp + 0x14]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm mov byte ptr [edx + ecx*4 + 0x69ee88], al
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm push 0
  _asm push 6
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x1c
  _asm mov eax, 1
  _asm jmp L0047de56
  _asm jmp L0047dc67
L0047dc60:
  _asm xor eax, eax
  _asm jmp L0047de56
L0047dc67:
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0047de60
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0xd0], eax
  _asm cmp dword ptr [ebp - 0xd0], 0
  _asm jne L0047dde3
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fa7
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe4], 0x6dace0
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm call FUN_004a6370
  _asm add esp, 4
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xe4]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0x10
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1fa5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xe8], 0x6e8a00
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0xe8]
  _asm push eax
  _asm lea eax, [ebp - 0xc8]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
  _asm cmp eax, 6
  _asm jne L0047ddd4
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm mov byte ptr [ecx + eax*4 + 0x69ee10], 0
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm shl edx, 2
  _asm mov dword ptr [edx + ecx*4 + 0x69ee24], eax
  _asm mov al, byte ptr [ebp + 0x14]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm mov byte ptr [edx + ecx*4 + 0x69ee74], al
  _asm mov al, byte ptr [ebp + 0x14]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov edx, dword ptr [ebp + 0xc]
  _asm mov byte ptr [edx + ecx*4 + 0x69ee88], al
  _asm xor eax, eax
  _asm mov al, byte ptr [ebp + 0x14]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm push 1
  _asm push 6
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x1c
  _asm mov dword ptr [ebp - 0xd0], 1
  _asm jmp L0047ddde
L0047ddd4:
  _asm mov dword ptr [ebp - 0xd0], 0
L0047ddde:
  _asm jmp L0047de4b
L0047dde3:
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1fa5
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xec], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1fa4
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xf0], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xec]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xf0]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d760
  _asm add esp, 0x10
L0047de4b:
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm jmp L0047de56
L0047de56:
  ;
}
