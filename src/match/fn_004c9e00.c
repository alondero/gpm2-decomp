// MATCH: exact
// Oracle function at virtual address 0x004c9e00. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2ee;
extern int DAT_0069eb24;
extern int DAT_006adb1e;
extern int DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_007208a0;
int FUN_0041de80();
int FUN_0041fa00();
int FUN_00426e40();
int FUN_00441650();
int FUN_004416b0();
int FUN_00441710();
int FUN_00441770();
int FUN_0044d8a0();
int FUN_00477ad0();
int FUN_004c3c40();
int FUN_004cbb90();
int FUN_004cce10();
int FUN_004cd1d0();
int FUN_004de2e0();
int FUN_00506c40();
int sprintf();

int FUN_004c9e00()
{
  unsigned char local_pad[2112];

  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004c9e21
L004c9e1b:
  _asm inc dword ptr [ebp - 0x7c4]
L004c9e21:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004c9f61
  _asm mov dword ptr [ebp - 0x7c0], 0
  _asm jmp L004c9e43
L004c9e3d:
  _asm inc dword ptr [ebp - 0x7c0]
L004c9e43:
  _asm cmp dword ptr [ebp - 0x7c0], 5
  _asm jge L004c9f5c
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm add eax, eax
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6b3d4c]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x7c4]
  _asm lea edx, [edx + edx*4]
  _asm shl edx, 4
  _asm lea ecx, [edx + ecx*4]
  _asm mov dword ptr [ebp + ecx - 0x460], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm add eax, eax
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6ac4fc]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x7c4]
  _asm lea edx, [edx + edx*4]
  _asm shl edx, 4
  _asm lea ecx, [edx + ecx*4]
  _asm mov dword ptr [ebp + ecx - 0x44c], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm add eax, eax
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6ad16c]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x7c4]
  _asm lea edx, [edx + edx*4]
  _asm shl edx, 4
  _asm lea ecx, [edx + ecx*4]
  _asm mov dword ptr [ebp + ecx - 0x438], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm lea ecx, [ecx + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm movsx eax, word ptr [ecx + eax*2 + 0x69d25e]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x7c4]
  _asm lea edx, [edx + edx*4]
  _asm shl edx, 4
  _asm lea ecx, [edx + ecx*4]
  _asm mov dword ptr [ebp + ecx - 0x424], eax
  _asm jmp L004c9e3d
L004c9f5c:
  _asm jmp L004c9e1b
L004c9f61:
  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004c9f76
L004c9f70:
  _asm inc dword ptr [ebp - 0x7c4]
L004c9f76:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004ca4d2
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x670], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x498], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x634], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x7bc], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x800], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x6a8], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x700], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + eax*4 - 0x5fc], 0xffffffff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004ca4cd
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec byte ptr [eax*4 + 0x6b3d3c]
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6b3d3c]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ca10a
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x670], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eee4]
  _asm and eax, 0xff
  _asm cmp eax, 0x20
  _asm jg L004ca0ef
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eee4]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x800], eax
L004ca0ef:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6b3d31], 0xd
  _asm jmp L004ca11d
L004ca10a:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x800], eax
L004ca11d:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec byte ptr [eax*4 + 0x6ac4ec]
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6ac4ec]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ca1f1
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x498], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef18]
  _asm and eax, 0xff
  _asm cmp eax, 0x20
  _asm jg L004ca1d6
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef18]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x6a8], eax
L004ca1d6:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6ac4e1], 0xd
  _asm jmp L004ca204
L004ca1f1:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x6a8], eax
L004ca204:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec byte ptr [eax*4 + 0x6ad15c]
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6ad15c]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ca2d8
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x634], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef4c]
  _asm and eax, 0xff
  _asm cmp eax, 0x20
  _asm jg L004ca2bd
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef4c]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x700], eax
L004ca2bd:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6ad151], 0xd
  _asm jmp L004ca2eb
L004ca2d8:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x700], eax
L004ca2eb:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm dec byte ptr [eax + eax*2 + 0x69d24c]
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax + eax*2 + 0x69d24c]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ca3c5
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x7bc], eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef80]
  _asm and eax, 0xff
  _asm cmp eax, 0x20
  _asm jg L004ca3a8
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69ef80]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x5fc], eax
L004ca3a8:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax + eax*2 + 0x69d241], 0xd
  _asm jmp L004ca3d8
L004ca3c5:
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm mov dword ptr [ebp + ecx*4 - 0x5fc], eax
L004ca3d8:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm dec byte ptr [eax*4 + 0x69eb37]
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb37]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004ca4cd
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb38]
  _asm and eax, 0xff
  _asm cmp eax, 0x10
  _asm jne L004ca4cd
  _asm push -1
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb37]
  _asm and eax, 0xff
  _asm push eax
  _asm push 7
  _asm push 0xe
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004de2e0
  _asm add esp, 0x18
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004ca4a3
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004ca4cd
L004ca4a3:
  _asm push -1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm push 0x13
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm push -1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm push 0x13
  _asm call FUN_004cbb90
  _asm add esp, 0x10
L004ca4cd:
  _asm jmp L004c9f70
L004ca4d2:
  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004ca4e7
L004ca4e1:
  _asm inc dword ptr [ebp - 0x7c4]
L004ca4e7:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004cab25
  _asm lea eax, [ebp - 0x780]
  _asm mov dword ptr [ebp - 0x638], eax
  _asm mov dword ptr [ebp - 0x784], 0
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm je L004ca53a
  _asm jmp L004ca4e1
L004ca53a:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004ca559
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004cab20
L004ca559:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x670], -1
  _asm je L004ca6bb
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], -1
  _asm jne L004ca6bb
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x670]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6b3d30]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x6b10e0
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23fd
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x804], 0x6dace0
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x804]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm jne L004ca676
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004ca676
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2201
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x808], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x808]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d8a0
  _asm add esp, 0x10
L004ca676:
  _asm mov eax, dword ptr [ebp - 0x638]
  _asm mov dword ptr [eax], 0
  _asm add dword ptr [ebp - 0x638], 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x670]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6b3d30]
  _asm mov ecx, dword ptr [ebp - 0x638]
  _asm mov dword ptr [ecx], eax
  _asm add dword ptr [ebp - 0x638], 4
  _asm inc dword ptr [ebp - 0x784]
L004ca6bb:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x498], -1
  _asm je L004ca81d
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], -1
  _asm jne L004ca81d
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x498]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ac4e0]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x6aceb0
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23fe
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x80c], 0x6dace0
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x80c]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm jne L004ca7d8
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004ca7d8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2201
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x810], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x810]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d8a0
  _asm add esp, 0x10
L004ca7d8:
  _asm mov eax, dword ptr [ebp - 0x638]
  _asm mov dword ptr [eax], 1
  _asm add dword ptr [ebp - 0x638], 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x498]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ac4e0]
  _asm mov ecx, dword ptr [ebp - 0x638]
  _asm mov dword ptr [ecx], eax
  _asm add dword ptr [ebp - 0x638], 4
  _asm inc dword ptr [ebp - 0x784]
L004ca81d:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x634], -1
  _asm je L004ca97f
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], -1
  _asm jne L004ca97f
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x634]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ad150]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x69dc50
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x23ff
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x814], 0x6dace0
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x814]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm jne L004ca93a
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004ca93a
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2201
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x818], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x818]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d8a0
  _asm add esp, 0x10
L004ca93a:
  _asm mov eax, dword ptr [ebp - 0x638]
  _asm mov dword ptr [eax], 2
  _asm add dword ptr [ebp - 0x638], 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x634]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ad150]
  _asm mov ecx, dword ptr [ebp - 0x638]
  _asm mov dword ptr [ecx], eax
  _asm add dword ptr [ebp - 0x638], 4
  _asm inc dword ptr [ebp - 0x784]
L004ca97f:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x7bc], -1
  _asm je L004caae5
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], -1
  _asm jne L004caae5
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x7bc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax + eax*2 + 0x69d240]
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add eax, 0x6b30e0
  _asm push eax
  _asm call FUN_00477ad0
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2400
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x81c], 0x6dace0
  _asm lea eax, [ebp - 0x6c8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x81c]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm call sprintf
  _asm add esp, 0xc
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm jne L004caa9e
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004caa9e
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x2201
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x820], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x820]
  _asm push eax
  _asm lea eax, [ebp - 0x5c4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm call FUN_0044d8a0
  _asm add esp, 0x10
L004caa9e:
  _asm mov eax, dword ptr [ebp - 0x638]
  _asm mov dword ptr [eax], 3
  _asm add dword ptr [ebp - 0x638], 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x7bc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax + eax*2 + 0x69d240]
  _asm mov ecx, dword ptr [ebp - 0x638]
  _asm mov dword ptr [ecx], eax
  _asm add dword ptr [ebp - 0x638], 4
  _asm inc dword ptr [ebp - 0x784]
L004caae5:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004cab20
  _asm cmp dword ptr [ebp - 0x7c4], 0
  _asm jl L004cab20
  _asm push 0x84
  _asm lea eax, [ebp - 0x784]
  _asm push eax
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm push 0
  _asm push 0x54
  _asm call FUN_00506c40
  _asm add esp, 0x18
L004cab20:
  _asm jmp L004ca4e1
L004cab25:
  _asm mov dword ptr [ebp - 0x7c0], 0
  _asm jmp L004cab3a
L004cab34:
  _asm inc dword ptr [ebp - 0x7c0]
L004cab3a:
  _asm cmp dword ptr [ebp - 0x7c0], 0xd
  _asm jge L004cacb8
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x670], -1
  _asm je L004caba2
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], 0
  _asm jl L004caba2
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], 0x20
  _asm jge L004caba2
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x800]
  _asm push eax
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004caba2:
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x498], -1
  _asm je L004cabfd
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], 0
  _asm jl L004cabfd
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], 0x20
  _asm jge L004cabfd
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x6a8]
  _asm push eax
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004cabfd:
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x634], -1
  _asm je L004cac58
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], 0
  _asm jl L004cac58
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], 0x20
  _asm jge L004cac58
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x700]
  _asm push eax
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004cac58:
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x7bc], -1
  _asm je L004cacb3
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], 0
  _asm jl L004cacb3
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], 0x20
  _asm jge L004cacb3
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov eax, dword ptr [ebp + eax*4 - 0x5fc]
  _asm push eax
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004cacb3:
  _asm jmp L004cab34
L004cacb8:
  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004caccd
L004cacc7:
  _asm inc dword ptr [ebp - 0x7c4]
L004caccd:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004caf80
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004caf7b
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x670], -1
  _asm je L004cada1
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], -1
  _asm jne L004cad63
  _asm mov byte ptr DAT_006e9328, 4
  _asm call FUN_0041fa00
  _asm push 0
  _asm push 4
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cce10
  _asm add esp, 0xc
L004cad63:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], 0x20
  _asm jne L004cada1
  _asm push 0
  _asm push 4
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004cada1:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x498], -1
  _asm je L004cae43
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], -1
  _asm jne L004cae05
  _asm mov byte ptr DAT_006e9328, 5
  _asm call FUN_0041fa00
  _asm push 0
  _asm movsx eax, byte ptr DAT_006e9328
  _asm push eax
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cce10
  _asm add esp, 0xc
L004cae05:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], 0x20
  _asm jne L004cae43
  _asm push 0
  _asm push 5
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004cae43:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x634], -1
  _asm je L004caedf
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], -1
  _asm jne L004caea1
  _asm mov byte ptr DAT_006e9328, 6
  _asm call FUN_0041fa00
  _asm push 0
  _asm push 6
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cce10
  _asm add esp, 0xc
L004caea1:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], 0x20
  _asm jne L004caedf
  _asm push 0
  _asm push 6
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004caedf:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x7bc], -1
  _asm je L004caf7b
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], -1
  _asm jne L004caf3d
  _asm mov byte ptr DAT_006e9328, 7
  _asm call FUN_0041fa00
  _asm push 0
  _asm push 7
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cce10
  _asm add esp, 0xc
L004caf3d:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], 0x20
  _asm jne L004caf7b
  _asm push 0
  _asm push 7
  _asm call FUN_00426e40
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm push eax
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004cd1d0
  _asm add esp, 0xc
L004caf7b:
  _asm jmp L004cacc7
L004caf80:
  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004caf95
L004caf8f:
  _asm inc dword ptr [ebp - 0x7c4]
L004caf95:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004cb110
  _asm mov dword ptr [ebp - 0x7c0], 0
  _asm jmp L004cafb7
L004cafb1:
  _asm inc dword ptr [ebp - 0x7c0]
L004cafb7:
  _asm cmp dword ptr [ebp - 0x7c0], 5
  _asm jge L004cb10b
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x824], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm mov eax, dword ptr [ebp + eax - 0x460]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x824]
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*2]
  _asm shl edx, 2
  _asm mov word ptr [edx + ecx*2 + 0x6b3d4c], ax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x828], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm mov eax, dword ptr [ebp + eax - 0x44c]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x828]
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*2]
  _asm shl edx, 2
  _asm mov word ptr [edx + ecx*2 + 0x6ac4fc], ax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x82c], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm mov eax, dword ptr [ebp + eax - 0x438]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x82c]
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*8]
  _asm lea edx, [ebx + edx*2]
  _asm shl edx, 2
  _asm mov word ptr [edx + ecx*2 + 0x6ad16c], ax
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x830], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x7c4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm lea eax, [ecx + eax*4]
  _asm mov eax, dword ptr [ebp + eax - 0x424]
  _asm mov ecx, dword ptr [ebp - 0x7c0]
  _asm mov edx, dword ptr [ebp - 0x830]
  _asm mov ebx, edx
  _asm lea edx, [edx + edx*4]
  _asm lea edx, [edx + edx*4]
  _asm add edx, ebx
  _asm lea edx, [edx + edx*2]
  _asm mov word ptr [edx + ecx*2 + 0x69d25e], ax
  _asm jmp L004cafb1
L004cb10b:
  _asm jmp L004caf8f
L004cb110:
  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004cb125
L004cb11f:
  _asm inc dword ptr [ebp - 0x7c4]
L004cb125:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004cb2bc
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004cb2b7
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6b3d3c]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004cb1b3
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eee4], 0x21
L004cb1b3:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6ac4ec]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004cb209
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ef18], 0x21
L004cb209:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6ad15c]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004cb25f
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ef4c], 0x21
L004cb25f:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x7c8], eax
  _asm mov eax, dword ptr [ebp - 0x7c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax + eax*2 + 0x69d24c]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004cb2b7
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ef80], 0x21
L004cb2b7:
  _asm jmp L004cb11f
L004cb2bc:
  _asm mov dword ptr [ebp - 0x7c4], 0
  _asm jmp L004cb2d1
L004cb2cb:
  _asm inc dword ptr [ebp - 0x7c4]
L004cb2d1:
  _asm cmp dword ptr [ebp - 0x7c4], 0xd
  _asm jge L004cb64a
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004cb645
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], -1
  _asm je L004cb331
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x800], 0x20
  _asm jne L004cb3d8
L004cb331:
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm cmp eax, 1
  _asm jle L004cb3d8
  _asm mov dword ptr [ebp - 0x7c0], 4
  _asm jmp L004cb360
L004cb35a:
  _asm dec dword ptr [ebp - 0x7c0]
L004cb360:
  _asm cmp dword ptr [ebp - 0x7c0], 0
  _asm jl L004cb3d8
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm add eax, eax
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6b3d4c]
  _asm test eax, eax
  _asm je L004cb3d3
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x834], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x834]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm dec word ptr [ecx + eax*2 + 0x6b3d4c]
  _asm jmp L004cb3d8
L004cb3d3:
  _asm jmp L004cb35a
L004cb3d8:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], -1
  _asm je L004cb400
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x6a8], 0x20
  _asm jne L004cb4a7
L004cb400:
  _asm push 5
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm cmp eax, 2
  _asm jle L004cb4a7
  _asm mov dword ptr [ebp - 0x7c0], 4
  _asm jmp L004cb42f
L004cb429:
  _asm dec dword ptr [ebp - 0x7c0]
L004cb42f:
  _asm cmp dword ptr [ebp - 0x7c0], 0
  _asm jl L004cb4a7
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm add eax, eax
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6ac4fc]
  _asm test eax, eax
  _asm je L004cb4a2
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x838], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x838]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm dec word ptr [ecx + eax*2 + 0x6ac4fc]
  _asm jmp L004cb4a7
L004cb4a2:
  _asm jmp L004cb429
L004cb4a7:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], -1
  _asm je L004cb4cf
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x700], 0x20
  _asm jne L004cb571
L004cb4cf:
  _asm push 6
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm cmp eax, 3
  _asm jle L004cb571
  _asm mov dword ptr [ebp - 0x7c0], 4
  _asm jmp L004cb4fe
L004cb4f8:
  _asm dec dword ptr [ebp - 0x7c0]
L004cb4fe:
  _asm cmp dword ptr [ebp - 0x7c0], 0
  _asm jl L004cb571
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm add eax, eax
  _asm movsx eax, word ptr [eax + ecx*4 + 0x6ad16c]
  _asm test eax, eax
  _asm je L004cb56c
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x83c], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x83c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm shl ecx, 2
  _asm dec word ptr [ecx + eax*2 + 0x6ad16c]
L004cb56c:
  _asm jmp L004cb4f8
L004cb571:
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], -1
  _asm je L004cb599
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm cmp dword ptr [ebp + eax*4 - 0x5fc], 0x20
  _asm jne L004cb645
L004cb599:
  _asm push 7
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_0041de80
  _asm add esp, 8
  _asm cmp eax, 1
  _asm jle L004cb645
  _asm mov dword ptr [ebp - 0x7c0], 4
  _asm jmp L004cb5c8
L004cb5c2:
  _asm dec dword ptr [ebp - 0x7c0]
L004cb5c8:
  _asm cmp dword ptr [ebp - 0x7c0], 0
  _asm jl L004cb645
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm lea ecx, [ecx + ecx*2]
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm movsx eax, word ptr [ecx + eax*2 + 0x69d25e]
  _asm test eax, eax
  _asm je L004cb640
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x840], eax
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, dword ptr [ebp - 0x840]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm dec word ptr [ecx + eax*2 + 0x69d25e]
  _asm jmp L004cb645
L004cb640:
  _asm jmp L004cb5c2
L004cb645:
  _asm jmp L004cb2cb
L004cb64a:
  _asm mov dword ptr [ebp - 0x7c0], 0
  _asm jmp L004cb65f
L004cb659:
  _asm inc dword ptr [ebp - 0x7c0]
L004cb65f:
  _asm cmp dword ptr [ebp - 0x7c0], 0x20
  _asm jge L004cb704
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax + eax*2 + 0x69d241]
  _asm mov dword ptr [ebp - 0x7c4], eax
  _asm cmp dword ptr [ebp - 0x7c4], 0xe
  _asm jge L004cb6ff
  _asm mov eax, dword ptr [ebp - 0x7c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm je L004cb6ff
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax + eax*2 + 0x69d254]
  _asm and eax, 0xff
  _asm cmp eax, 5
  _asm jle L004cb6ff
  _asm mov eax, dword ptr [ebp - 0x7c0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax + eax*2 + 0x69d254], 1
L004cb6ff:
  _asm jmp L004cb659
L004cb704:
  ;
}
