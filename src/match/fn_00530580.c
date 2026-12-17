// MATCH: exact
// Oracle function at virtual address 0x00530580. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0058abe0;
extern int DAT_00638ba8;
extern int DAT_00645d00;
extern int DAT_006e8ef0;
int FUN_004112e0();
int FUN_00411d80();
int FUN_00412760();
int FUN_0044d6a0();
int FUN_00481230();
int FUN_004940e0();
int FUN_00494860();
int FUN_0049d850();
int FUN_004a2100();
int FUN_004f54e0();
int FUN_004f58c0();
int FUN_004f6bb0();
int FUN_004f86d0();
int FUN_004f8830();

int FUN_00530580()
{
  unsigned char local_pad[36];

  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 8], eax
  _asm mov dword ptr [ebp - 0x20], 0
  _asm cmp dword ptr DAT_0058abe0, 0x481250
  _asm jne L005305bd
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xb
  _asm jne L005305bd
  _asm mov dword ptr [ebp - 0x20], 1
L005305bd:
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L00530607
  _asm call FUN_004112e0
  _asm test eax, eax
  _asm je L005305d9
  _asm jmp L005305fd
L005305d9:
  _asm push 0x407550
  _asm call FUN_004a2100
  _asm add esp, 4
  _asm push 0x104
  _asm push 0x71c798
  _asm call FUN_00411d80
  _asm add esp, 8
  _asm call FUN_00412760
L005305fd:
  _asm push 0
  _asm call FUN_004f86d0
  _asm add esp, 4
L00530607:
  _asm mov dword ptr [ebp - 0x1c], 0
  _asm jmp L00530616
L00530613:
  _asm inc dword ptr [ebp - 0x1c]
L00530616:
  _asm cmp dword ptr [ebp - 0x1c], 0x27
  _asm jge L00530630
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [eax*4 + 0x645d13], 0
  _asm jmp L00530613
L00530630:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x10], eax
  _asm inc dword ptr [ebp + 8]
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x18], eax
  _asm inc dword ptr [ebp + 8]
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L0053076d
  _asm cmp dword ptr [ebp - 0x18], 1
  _asm jne L00530678
  _asm call FUN_00494860
  _asm push 0
  _asm call FUN_00481230
  _asm add esp, 4
  _asm jmp L0053076d
L00530678:
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm jne L0053076d
  _asm mov dword ptr [ebp - 0x24], 0
  _asm jmp L00530691
L0053068e:
  _asm inc dword ptr [ebp - 0x24]
L00530691:
  _asm cmp dword ptr [ebp - 0x24], 0x27
  _asm jge L0053076d
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx]
  _asm test eax, eax
  _asm jl L00530768
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx]
  _asm cmp eax, 0x278
  _asm jg L00530768
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm test eax, eax
  _asm jl L00530768
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm cmp eax, 0x190
  _asm jg L00530768
  _asm push 8
  _asm push 8
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 2]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx]
  _asm push eax
  _asm call FUN_0049d850
  _asm add esp, 0x10
L00530768:
  _asm jmp L0053068e
L0053076d:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 8], eax
  _asm mov dword ptr [ebp - 0x14], 0
  _asm mov dword ptr [ebp - 4], 0xffffffff
  _asm mov dword ptr [ebp - 0x24], 0
  _asm jmp L00530790
L0053078d:
  _asm inc dword ptr [ebp - 0x24]
L00530790:
  _asm mov eax, dword ptr [ebp - 0x24]
  _asm cmp dword ptr [ebp - 0x10], eax
  _asm jle L0053091e
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm inc dword ptr [ebp + 8]
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm and eax, 0xf
  _asm mov dword ptr [ebp - 0xc], eax
  _asm sar dword ptr [ebp - 0x1c], 4
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm cmp dword ptr [ebp - 4], eax
  _asm jl L005307c9
  _asm add dword ptr [ebp - 0x14], 0x10
L005307c9:
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm add dword ptr [ebp - 0x1c], eax
  _asm js L005307e5
  _asm cmp dword ptr [ebp - 0x1c], 0x27
  _asm jl L005307ea
L005307e5:
  _asm jmp L00530919
L005307ea:
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx], ax
  _asm inc dword ptr [ebp + 8]
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xff
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 2], ax
  _asm inc dword ptr [ebp + 8]
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xa], ax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov al, byte ptr [eax]
  _asm and eax, 0xffff00ff
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 6], ax
  _asm inc dword ptr [ebp + 8]
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [eax*4 + 0x645d13], 1
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [ecx*4 + 0x645d10], al
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 2]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [ecx*4 + 0x645d11], al
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0xa]
  _asm mov ecx, dword ptr [ebp - 0x1c]
  _asm mov byte ptr [ecx*4 + 0x645d12], al
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L00530919
  _asm movsx eax, byte ptr DAT_006e8ef0
  _asm cmp eax, 0xb
  _asm jne L00530919
  _asm mov eax, dword ptr [ebp - 0x1c]
  _asm push eax
  _asm call FUN_004940e0
  _asm add esp, 4
L00530919:
  _asm jmp L0053078d
L0053091e:
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L00530968
  _asm push 0x190
  _asm push 0x280
  _asm push 0
  _asm push 0
  _asm call FUN_0044d6a0
  _asm add esp, 0x10
  _asm call FUN_004f8830
  _asm push 1
  _asm call FUN_004f58c0
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004f54e0
  _asm add esp, 4
  _asm push 0
  _asm movsx eax, word ptr DAT_00645d00
  _asm push eax
  _asm call FUN_004f6bb0
  _asm add esp, 8
L00530968:
  ;
}
