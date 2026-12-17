// MATCH: exact
// Oracle function at virtual address 0x005032e0. Assembly-lifted by tools/match_asmlift.py.

int FUN_00441650();
int FUN_004416b0();
int FUN_00441710();
int FUN_00441770();

int FUN_005032e0()
{
  unsigned char local_pad[3856];

  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xf10], eax
  _asm mov al, byte ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6b3d31], al
  _asm mov al, byte ptr [ebp + 8]
  _asm mov ecx, dword ptr [ebp - 0xf10]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6b3d31], al
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xf10], eax
  _asm mov al, byte ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ac4e1], al
  _asm mov al, byte ptr [ebp + 8]
  _asm mov ecx, dword ptr [ebp - 0xf10]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ac4e1], al
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xf10], eax
  _asm mov al, byte ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ad151], al
  _asm mov al, byte ptr [ebp + 8]
  _asm mov ecx, dword ptr [ebp - 0xf10]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ad151], al
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0xf10], eax
  _asm mov al, byte ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx + ecx*2 + 0x69d241], al
  _asm mov al, byte ptr [ebp + 8]
  _asm mov ecx, dword ptr [ebp - 0xf10]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx + ecx*2 + 0x69d241], al
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L00503437
L00503434:
  _asm inc dword ptr [ebp - 4]
L00503437:
  _asm cmp dword ptr [ebp - 4], 0x4e
  _asm jge L005034cd
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp + 8]
  _asm jne L00503487
  _asm mov al, byte ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov byte ptr [ecx + 0x6adb21], al
  _asm jmp L005034c8
L00503487:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm cmp eax, dword ptr [ebp + 0xc]
  _asm jne L005034c8
  _asm mov al, byte ptr [ebp + 8]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov byte ptr [ecx + 0x6adb21], al
L005034c8:
  _asm jmp L00503434
L005034cd:
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L005034dc
L005034d9:
  _asm inc dword ptr [ebp - 4]
L005034dc:
  _asm cmp dword ptr [ebp - 4], 0x10
  _asm jge L0050353a
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69df00]
  _asm cmp eax, dword ptr [ebp + 8]
  _asm jne L00503510
  _asm mov al, byte ptr [ebp + 0xc]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm shl ecx, 5
  _asm mov byte ptr [ecx + 0x69df00], al
  _asm jmp L00503535
L00503510:
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 5
  _asm movsx eax, byte ptr [eax + 0x69df00]
  _asm cmp eax, dword ptr [ebp + 0xc]
  _asm jne L00503535
  _asm mov al, byte ptr [ebp + 8]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm shl ecx, 5
  _asm mov byte ptr [ecx + 0x69df00], al
L00503535:
  _asm jmp L005034d9
L0050353a:
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a4]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 4], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a4]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xf10], eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea edi, [ebp - 0xf0c]
  _asm lea esi, [eax*4 + 0x69eb30]
  _asm mov ecx, 0x39e
  _asm rep movsd
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm lea edi, [ecx*4 + 0x69eb30]
  _asm lea esi, [eax*4 + 0x69eb30]
  _asm mov ecx, 0x39e
  _asm rep movsd
  _asm lea esi, [ebp - 0xf0c]
  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm lea edi, [eax*4 + 0x69eb30]
  _asm mov ecx, 0x39e
  _asm rep movsd
  _asm mov al, byte ptr [ebp - 4]
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a4], al
  _asm mov al, byte ptr [ebp - 0xf10]
  _asm mov ecx, dword ptr [ebp + 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a4], al
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L00503656
L00503653:
  _asm inc dword ptr [ebp - 4]
L00503656:
  _asm cmp dword ptr [ebp - 4], 3
  _asm jge L005036f6
  _asm mov eax, dword ptr [ebp - 4]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp + 8]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea edi, [ebp - 0x94]
  _asm lea esi, [eax + ecx + 0x6b4780]
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm mov eax, dword ptr [ebp - 4]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm mov edx, dword ptr [ebp - 4]
  _asm lea edx, [edx + edx*8]
  _asm shl edx, 4
  _asm mov ebx, dword ptr [ebp + 8]
  _asm lea ebx, [ebx + ebx*2]
  _asm lea ebx, [ebx + ebx*8]
  _asm shl ebx, 4
  _asm lea edi, [edx + ebx + 0x6b4780]
  _asm lea esi, [eax + ecx + 0x6b4780]
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 4]
  _asm lea eax, [eax + eax*8]
  _asm shl eax, 4
  _asm mov ecx, dword ptr [ebp + 0xc]
  _asm lea ecx, [ecx + ecx*2]
  _asm lea ecx, [ecx + ecx*8]
  _asm shl ecx, 4
  _asm lea edi, [eax + ecx + 0x6b4780]
  _asm mov ecx, 0x24
  _asm rep movsd
  _asm jmp L00503653
L005036f6:
  ;
}
