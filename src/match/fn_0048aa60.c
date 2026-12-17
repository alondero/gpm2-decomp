// MATCH: exact
// Oracle function at virtual address 0x0048aa60. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_00645ddc;
extern int DAT_00647458;
extern int DAT_0066d1b0;
extern int DAT_006b75f0;
extern int DAT_006dd4f4;
int FUN_0044d670();
int FUN_0048aa60();

int FUN_0048aa60()
{
  unsigned char local_pad[40];

  _asm cmp dword ptr [ebp + 8], 0x190
  _asm jae L0048aa97
  _asm cmp dword ptr [ebp + 8], 2
  _asm jbe L0048aa97
  _asm cmp dword ptr [ebp + 0xc], 2
  _asm jbe L0048aa97
  _asm cmp dword ptr [ebp + 0xc], 0x190
  _asm jb L0048aa9c
L0048aa97:
  _asm jmp L0048b294
L0048aa9c:
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm lea eax, [eax + eax*4]
  _asm shl eax, 7
  _asm add eax, dword ptr [ebp + 8]
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx]
  _asm and eax, 0xffff00ff
  _asm mov word ptr DAT_00645ddc, ax
  _asm movsx eax, word ptr DAT_00645ddc
  _asm cmp eax, 0x60
  _asm jl L0048aae2
  _asm movsx eax, word ptr DAT_00645ddc
  _asm cmp eax, 0x6d
  _asm jle L0048ab22
L0048aae2:
  _asm movsx eax, word ptr DAT_00645ddc
  _asm cmp eax, 0x70
  _asm je L0048ab22
  _asm movsx eax, word ptr DAT_00645ddc
  _asm cmp eax, 0x71
  _asm je L0048ab22
  _asm movsx eax, word ptr DAT_00645ddc
  _asm cmp eax, 0x72
  _asm je L0048ab22
  _asm movsx eax, word ptr DAT_00645ddc
  _asm cmp eax, 0x73
  _asm jne L0048ab2e
L0048ab22:
  _asm mov dword ptr [ebp - 8], 1
  _asm jmp L0048ab35
L0048ab2e:
  _asm mov dword ptr [ebp - 8], 0
L0048ab35:
  _asm cmp dword ptr [ebp - 8], 0
  _asm je L0048aba4
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov byte ptr [eax + ecx], 0x10
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006dd4f4
  _asm mov byte ptr [eax + ecx], 0xff
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm add eax, 2
  _asm push eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0044d670
  _asm add esp, 0x10
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0066d1b0
  _asm mov word ptr [ecx], ax
  _asm add dword ptr DAT_0066d1b0, 2
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov ecx, dword ptr DAT_0066d1b0
  _asm mov word ptr [ecx], ax
  _asm add dword ptr DAT_0066d1b0, 2
  _asm inc word ptr DAT_00647458
L0048aba4:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048abda
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048ac46
L0048abda:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048ac46
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048ac46
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048ac46
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048ac52
L0048ac46:
  _asm mov dword ptr [ebp - 0xc], 1
  _asm jmp L0048ac59
L0048ac52:
  _asm mov dword ptr [ebp - 0xc], 0
L0048ac59:
  _asm cmp dword ptr [ebp - 0xc], 0
  _asm je L0048ac74
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm dec eax
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048ac74:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048acaa
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048ad16
L0048acaa:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048ad16
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048ad16
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048ad16
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 1]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048ad22
L0048ad16:
  _asm mov dword ptr [ebp - 0x10], 1
  _asm jmp L0048ad29
L0048ad22:
  _asm mov dword ptr [ebp - 0x10], 0
L0048ad29:
  _asm cmp dword ptr [ebp - 0x10], 0
  _asm je L0048ad44
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm inc eax
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048ad44:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048ad80
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048adf8
L0048ad80:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048adf8
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048adf8
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048adf8
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048ae04
L0048adf8:
  _asm mov dword ptr [ebp - 0x14], 1
  _asm jmp L0048ae0b
L0048ae04:
  _asm mov dword ptr [ebp - 0x14], 0
L0048ae0b:
  _asm cmp dword ptr [ebp - 0x14], 0
  _asm je L0048ae26
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048ae26:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048ae62
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048aeda
L0048ae62:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048aeda
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048aeda
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048aeda
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x280]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048aee6
L0048aeda:
  _asm mov dword ptr [ebp - 0x18], 1
  _asm jmp L0048aeed
L0048aee6:
  _asm mov dword ptr [ebp - 0x18], 0
L0048aeed:
  _asm cmp dword ptr [ebp - 0x18], 0
  _asm je L0048af08
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048af08:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048af44
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048afbc
L0048af44:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048afbc
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048afbc
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048afbc
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048afc8
L0048afbc:
  _asm mov dword ptr [ebp - 0x1c], 1
  _asm jmp L0048afcf
L0048afc8:
  _asm mov dword ptr [ebp - 0x1c], 0
L0048afcf:
  _asm cmp dword ptr [ebp - 0x1c], 0
  _asm je L0048afeb
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm dec eax
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048afeb:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048b027
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048b09f
L0048b027:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048b09f
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048b09f
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048b09f
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x281]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048b0ab
L0048b09f:
  _asm mov dword ptr [ebp - 0x20], 1
  _asm jmp L0048b0b2
L0048b0ab:
  _asm mov dword ptr [ebp - 0x20], 0
L0048b0b2:
  _asm cmp dword ptr [ebp - 0x20], 0
  _asm je L0048b0ce
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm inc eax
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048b0ce:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048b10a
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048b182
L0048b10a:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048b182
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048b182
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048b182
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx - 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048b18e
L0048b182:
  _asm mov dword ptr [ebp - 0x24], 1
  _asm jmp L0048b195
L0048b18e:
  _asm mov dword ptr [ebp - 0x24], 0
L0048b195:
  _asm cmp dword ptr [ebp - 0x24], 0
  _asm je L0048b1b1
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm dec eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm inc eax
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048b1b1:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x60
  _asm jl L0048b1ed
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x6d
  _asm jle L0048b265
L0048b1ed:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x70
  _asm je L0048b265
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x71
  _asm je L0048b265
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x72
  _asm je L0048b265
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, dword ptr DAT_006b75f0
  _asm mov al, byte ptr [eax + ecx + 0x27f]
  _asm and eax, 0xff
  _asm cmp eax, 0x73
  _asm jne L0048b271
L0048b265:
  _asm mov dword ptr [ebp - 0x28], 1
  _asm jmp L0048b278
L0048b271:
  _asm mov dword ptr [ebp - 0x28], 0
L0048b278:
  _asm cmp dword ptr [ebp - 0x28], 0
  _asm je L0048b294
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm inc eax
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm dec eax
  _asm push eax
  _asm call FUN_0048aa60
  _asm add esp, 8
L0048b294:
  ;
}
