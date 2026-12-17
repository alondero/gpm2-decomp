// MATCH: exact
// Oracle function at virtual address 0x004bc6b0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_0069cf0c;
extern int DAT_0069eb24;
extern int DAT_006adb1e;
extern int DAT_006b7428;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00716120;
extern int DAT_00716256;
extern int DAT_007208a0;
int FUN_00411200();
int FUN_00411260();
int FUN_004112b0();
int FUN_004197a0();
int FUN_00427330();
int FUN_00430cf0();
int FUN_00431000();
int FUN_00441650();
int FUN_004416b0();
int FUN_00441710();
int FUN_00441770();
int FUN_004417d0();
int FUN_00456dc0();
int FUN_00475390();
int FUN_004ab680();
int FUN_004bf7b0();
int FUN_004c0fd0();
int FUN_004c3c40();
int FUN_004c9950();
int FUN_004c9e00();
int FUN_004cba90();
int FUN_004cc8c0();
int FUN_004d1de0();
int FUN_004e5330();
int FUN_004e59b0();
int FUN_004f1b80();
int memset();
int qsort();
int rand();

int FUN_004bc6b0()
{
  unsigned char local_pad[488];

  _asm mov dword ptr [ebp - 0x4c], 0
  _asm mov dword ptr [ebp - 0x48], 0
  _asm mov dword ptr [ebp - 0x44], 1
  _asm mov dword ptr [ebp - 0x40], 1
  _asm mov dword ptr [ebp - 0x3c], 2
  _asm mov dword ptr [ebp - 0x38], 2
  _asm mov dword ptr [ebp - 0x34], 3
  _asm mov dword ptr [ebp - 0x30], 3
  _asm mov dword ptr [ebp - 0x2c], 4
  _asm mov dword ptr [ebp - 0x28], 4
  _asm mov dword ptr [ebp - 0x24], 5
  _asm mov dword ptr [ebp - 0x20], 6
  _asm mov dword ptr [ebp - 0x1c], 6
  _asm mov dword ptr [ebp - 0x18], 7
  _asm mov dword ptr [ebp - 0x14], 8
  _asm mov dword ptr [ebp - 0x10], 9
  _asm mov dword ptr [ebp - 0x50], 0
  _asm jmp L004bc73b
L004bc738:
  _asm inc dword ptr [ebp - 0x50]
L004bc73b:
  _asm cmp dword ptr [ebp - 0x50], 0x4e
  _asm jge L004bc8b8
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb58]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bc801
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb20]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006adb1e
  _asm mov byte ptr [ecx + 0x7161aa], al
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb30]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006adb1e
  _asm mov byte ptr [ecx + 0x7161d2], al
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb5a]
  _asm and eax, 0xffff
  _asm push eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm push eax
  _asm call FUN_004112b0
  _asm add esp, 8
L004bc801:
  _asm cmp dword ptr [ebp - 0x50], 0xd
  _asm jge L004bc8b3
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bc8b3
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm je L004bc8b3
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb30]
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_006adb1e
  _asm mov byte ptr [ecx + 0x716132], al
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f61c]
  _asm and eax, 0xffff
  _asm push eax
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm push eax
  _asm call FUN_00411260
  _asm add esp, 8
L004bc8b3:
  _asm jmp L004bc738
L004bc8b8:
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004bc8cd
L004bc8c7:
  _asm inc dword ptr [ebp - 0xb4]
L004bc8cd:
  _asm cmp dword ptr [ebp - 0xb4], 0xe
  _asm jge L004bc919
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004bc914
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004e5330
  _asm add esp, 4
L004bc914:
  _asm jmp L004bc8c7
L004bc919:
  _asm call FUN_004ab680
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 2
  _asm jle L004bd23e
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004bd23e
  _asm push 0xa8
  _asm push 0
  _asm lea eax, [ebp - 0x160]
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004bc96d
L004bc967:
  _asm inc dword ptr [ebp - 0xb4]
L004bc96d:
  _asm cmp dword ptr [ebp - 0xb4], 0x4e
  _asm jge L004bca4d
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb22]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov cl, byte ptr [ecx + 0x6adb21]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm cmp dword ptr [ebp + eax - 0x160], 0
  _asm jne L004bca2c
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb22]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov cl, byte ptr [ecx + 0x6adb21]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*2]
  _asm shl ecx, 2
  _asm lea eax, [ecx + eax*4]
  _asm mov dword ptr [ebp + eax - 0x160], 1
  _asm jmp L004bca48
L004bca2c:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb21], 0xe
L004bca48:
  _asm jmp L004bc967
L004bca4d:
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm call rand
  _asm imul eax, dword ptr [ebp - 0x54]
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x50], eax
  _asm jmp L004bca76
L004bca70:
  _asm inc dword ptr [ebp - 0xb4]
L004bca76:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004bcad1
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bcacc
  _asm mov eax, dword ptr [ebp - 0x50]
  _asm mov dword ptr [ebp - 0x1ac], eax
  _asm dec dword ptr [ebp - 0x50]
  _asm cmp dword ptr [ebp - 0x1ac], 0
  _asm jne L004bcacc
  _asm jmp L004bcad1
L004bcacc:
  _asm jmp L004bca70
L004bcad1:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jg L004bd23e
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eb3b], 0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm push 0x23
  _asm call FUN_004e59b0
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004cc8c0
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69efe4], 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f018], 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f04c], 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 0xe
  _asm jne L004bcc33
  _asm mov dword ptr [ebp - 0x54], 0
  _asm jmp L004bcbb3
L004bcbb0:
  _asm inc dword ptr [ebp - 0x54]
L004bcbb3:
  _asm cmp dword ptr [ebp - 0x54], 0x20
  _asm jge L004bcc33
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6b3d31]
  _asm cmp eax, 0xe
  _asm je L004bcc11
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6b3d31]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bcc2e
L004bcc11:
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6b3d31], al
  _asm jmp L004bcc33
L004bcc2e:
  _asm jmp L004bcbb0
L004bcc33:
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6b3d3c], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6b3d3c]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov dword ptr [ecx*4 + 0x6b3d38], eax
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6b3d40], al
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov word ptr [eax*4 + 0x6b3d42], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6b3d6a], 0
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6b3d32], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69eee4], 0x20
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 0xe
  _asm jne L004bcd9a
  _asm mov dword ptr [ebp - 0x54], 0
  _asm jmp L004bcd1a
L004bcd17:
  _asm inc dword ptr [ebp - 0x54]
L004bcd1a:
  _asm cmp dword ptr [ebp - 0x54], 0x20
  _asm jge L004bcd9a
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ac4e1]
  _asm cmp eax, 0xe
  _asm je L004bcd78
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ac4e1]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bcd95
L004bcd78:
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ac4e1], al
  _asm jmp L004bcd9a
L004bcd95:
  _asm jmp L004bcd17
L004bcd9a:
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6ac4ec], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6ac4ec]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov dword ptr [ecx*4 + 0x6ac4e8], eax
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ac4f0], al
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov word ptr [eax*4 + 0x6ac4f2], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6ac51a], 0
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ac4e2], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ef18], 0x20
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 0xe
  _asm jne L004bcf01
  _asm mov dword ptr [ebp - 0x54], 0
  _asm jmp L004bce81
L004bce7e:
  _asm inc dword ptr [ebp - 0x54]
L004bce81:
  _asm cmp dword ptr [ebp - 0x54], 0x20
  _asm jge L004bcf01
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ad151]
  _asm cmp eax, 0xe
  _asm je L004bcedf
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ad151]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bcefc
L004bcedf:
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ad151], al
  _asm jmp L004bcf01
L004bcefc:
  _asm jmp L004bce7e
L004bcf01:
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6ad15c], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov al, byte ptr [eax*4 + 0x6ad15c]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov dword ptr [ecx*4 + 0x6ad158], eax
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ad160], al
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov word ptr [eax*4 + 0x6ad162], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm mov byte ptr [eax*4 + 0x6ad18a], 0
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*2]
  _asm mov byte ptr [ecx*4 + 0x6ad152], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ef4c], 0x20
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 0xe
  _asm jne L004bd06e
  _asm mov dword ptr [ebp - 0x54], 0
  _asm jmp L004bcfe8
L004bcfe5:
  _asm inc dword ptr [ebp - 0x54]
L004bcfe8:
  _asm cmp dword ptr [ebp - 0x54], 0x20
  _asm jge L004bd06e
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax + eax*2 + 0x69d241]
  _asm cmp eax, 0xe
  _asm je L004bd04a
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax + eax*2 + 0x69d241]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bd069
L004bd04a:
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx + ecx*2 + 0x69d241], al
  _asm jmp L004bd06e
L004bd069:
  _asm jmp L004bcfe5
L004bd06e:
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax + eax*2 + 0x69d24c], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax + eax*2 + 0x69d24c]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx + ecx*2 + 0x69d248], eax
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm inc eax
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx + ecx*2 + 0x69d250], al
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax + eax*2 + 0x69d252], 2
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax + eax*2 + 0x69d27c], 0
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx + ecx*2 + 0x69d242], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69ef80], 0x20
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax*4 + 0x69f2b0], 0
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a6], 0xf
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a8], 0xf
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a7], 0
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a6], 0
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax*4 + 0x69f61c], 0
  _asm mov dword ptr [ebp - 0x54], 0
  _asm jmp L004bd1ed
L004bd1ea:
  _asm inc dword ptr [ebp - 0x54]
L004bd1ed:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, dword ptr [ebp - 0x54]
  _asm jle L004bd23e
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x54]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm shl ecx, 2
  _asm mov word ptr [ecx + eax*4 + 0x69f3e2], 0xf
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm call FUN_00411200
  _asm add esp, 0xc
  _asm jmp L004bd1ea
L004bd23e:
  _asm mov dword ptr [ebp - 0x5c], 0
  _asm jmp L004bd24d
L004bd24a:
  _asm inc dword ptr [ebp - 0x5c]
L004bd24d:
  _asm movsx eax, word ptr DAT_00716256
  _asm add eax, eax
  _asm add eax, 2
  _asm cmp eax, dword ptr [ebp - 0x5c]
  _asm jle L004bd2f2
  _asm call rand
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov ebx, 0x7fff
  _asm add eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm mov dword ptr [ebp - 8], eax
  _asm call rand
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov ebx, 0x7fff
  _asm add eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm mov dword ptr [ebp - 0xb4], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm movsx eax, word ptr [eax + ecx + 0x6b2e40]
  _asm mov dword ptr [ebp - 0x54], eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm mov ax, word ptr [eax + ecx + 0x6b2e40]
  _asm mov ecx, dword ptr [ebp - 8]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b2e40], ax
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm mov word ptr [ecx + edx + 0x6b2e40], ax
  _asm jmp L004bd24a
L004bd2f2:
  _asm call FUN_00431000
  _asm call FUN_00430cf0
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004bd311
L004bd30b:
  _asm inc dword ptr [ebp - 0xb4]
L004bd311:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004be15d
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bd34e
  _asm jmp L004bd30b
L004bd34e:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a2], 0
  _asm mov dword ptr [ebp - 0x54], 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm cmp eax, 3
  _asm jge L004bd3aa
  _asm mov dword ptr [ebp - 0x54], 1
  _asm jmp L004bd423
L004bd3aa:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm cmp eax, 0xc
  _asm jle L004bd3e1
  _asm mov dword ptr [ebp - 0x54], 0xffffffff
  _asm jmp L004bd423
L004bd3e1:
  _asm call rand
  _asm lea ecx, [eax*8]
  _asm sub ecx, eax
  _asm mov ebx, 0x7fff
  _asm mov eax, ecx
  _asm cdq
  _asm idiv ebx
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm cmp dword ptr [ebp - 0x5c], 0
  _asm jne L004bd412
  _asm mov dword ptr [ebp - 0x54], 0xffffffff
  _asm jmp L004bd423
L004bd412:
  _asm cmp dword ptr [ebp - 0x5c], 5
  _asm jne L004bd423
  _asm mov dword ptr [ebp - 0x54], 1
L004bd423:
  _asm cmp dword ptr [ebp - 0x54], 1
  _asm jne L004bd5d2
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd494
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6b3d40]
  _asm test eax, eax
  _asm jle L004bd494
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1b0], eax
  _asm mov eax, dword ptr [ebp - 0x1b0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec byte ptr [eax*4 + 0x6b3d40]
L004bd494:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd4fb
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6ad160]
  _asm test eax, eax
  _asm jle L004bd4fb
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1b4], eax
  _asm mov eax, dword ptr [ebp - 0x1b4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec byte ptr [eax*4 + 0x6ad160]
L004bd4fb:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd562
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6ac4f0]
  _asm test eax, eax
  _asm jle L004bd562
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1b8], eax
  _asm mov eax, dword ptr [ebp - 0x1b8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm dec byte ptr [eax*4 + 0x6ac4f0]
L004bd562:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd5cd
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm movsx eax, byte ptr [ecx + ecx*2 + 0x69d250]
  _asm test eax, eax
  _asm jle L004bd5cd
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1bc], eax
  _asm mov eax, dword ptr [ebp - 0x1bc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm dec byte ptr [eax + eax*2 + 0x69d250]
L004bd5cd:
  _asm jmp L004bd81a
L004bd5d2:
  _asm cmp dword ptr [ebp - 0x54], -1
  _asm jne L004bd81a
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd61a
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6b3d40]
  _asm cmp eax, 9
  _asm jl L004bd640
L004bd61a:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6b3d3e]
  _asm cmp eax, 0x3b
  _asm jle L004bd66a
L004bd640:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1c0], eax
  _asm mov eax, dword ptr [ebp - 0x1c0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6b3d40]
L004bd66a:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd6a8
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6ad160]
  _asm cmp eax, 9
  _asm jl L004bd6ce
L004bd6a8:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6ad15e]
  _asm cmp eax, 0x3b
  _asm jle L004bd6f8
L004bd6ce:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1c4], eax
  _asm mov eax, dword ptr [ebp - 0x1c4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6ad160]
L004bd6f8:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd736
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6ac4f0]
  _asm cmp eax, 9
  _asm jl L004bd75c
L004bd736:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6ac4ee]
  _asm cmp eax, 0x3b
  _asm jle L004bd786
L004bd75c:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1c8], eax
  _asm mov eax, dword ptr [ebp - 0x1c8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6ac4f0]
L004bd786:
  _asm call rand
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 1
  _asm jne L004bd7c6
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm movsx eax, byte ptr [ecx + ecx*2 + 0x69d250]
  _asm cmp eax, 9
  _asm jl L004bd7ee
L004bd7c6:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm movsx eax, word ptr [ecx + ecx*2 + 0x69d24e]
  _asm cmp eax, 0x3b
  _asm jle L004bd81a
L004bd7ee:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1cc], eax
  _asm mov eax, dword ptr [ebp - 0x1cc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc byte ptr [eax + eax*2 + 0x69d250]
L004bd81a:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6b3d40]
  _asm cmp eax, 9
  _asm jge L004bd890
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6b3d3e]
  _asm cmp eax, 0x3b
  _asm jle L004bd890
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1d0], eax
  _asm mov eax, dword ptr [ebp - 0x1d0]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6b3d40]
L004bd890:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6ad160]
  _asm cmp eax, 9
  _asm jge L004bd906
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6ad15e]
  _asm cmp eax, 0x3b
  _asm jle L004bd906
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1d4], eax
  _asm mov eax, dword ptr [ebp - 0x1d4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6ad160]
L004bd906:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, byte ptr [ecx*4 + 0x6ac4f0]
  _asm cmp eax, 9
  _asm jge L004bd97c
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm movsx eax, word ptr [ecx*4 + 0x6ac4ee]
  _asm cmp eax, 0x3b
  _asm jle L004bd97c
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1d8], eax
  _asm mov eax, dword ptr [ebp - 0x1d8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6ac4f0]
L004bd97c:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm movsx eax, byte ptr [ecx + ecx*2 + 0x69d250]
  _asm cmp eax, 9
  _asm jge L004bd9f8
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm lea ecx, [eax + eax*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, eax
  _asm movsx eax, word ptr [ecx + ecx*2 + 0x69d24e]
  _asm cmp eax, 0x3b
  _asm jle L004bd9f8
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441770
  _asm add esp, 4
  _asm mov dword ptr [ebp - 0x1dc], eax
  _asm mov eax, dword ptr [ebp - 0x1dc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc byte ptr [eax + eax*2 + 0x69d250]
L004bd9f8:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm add eax, 0xa
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 2
  _asm jne L004bdaf0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm add eax, 0x32
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
  _asm jmp L004bdc7f
L004bdaf0:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f2a8]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm jge L004bdb84
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm sub eax, 5
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
  _asm jmp L004bdc13
L004bdb84:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f2a8]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm jle L004bdc13
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm add eax, 5
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
L004bdc13:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bdc7f
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm sub eax, 5
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
L004bdc7f:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bddee
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441650
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ecx*4 + 0x6b3d48]
  _asm push eax
  _asm push 0xb
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004416b0
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ecx*4 + 0x6ac4f8]
  _asm push eax
  _asm push 0xc
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm lea ecx, [eax + eax*8]
  _asm lea ecx, [eax + ecx*2]
  _asm mov eax, dword ptr [ecx*4 + 0x6ad168]
  _asm push eax
  _asm push 0xd
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb3c]
  _asm push eax
  _asm push 0xe
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb3c]
  _asm push eax
  _asm push 0xe
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 4], eax
  _asm cmp dword ptr [ebp - 4], 0
  _asm je L004bddee
  _asm mov eax, dword ptr [ebp - 4]
  _asm dec eax
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov eax, dword ptr [eax + 0x6adb3c]
  _asm push eax
  _asm push 0xe
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00475390
  _asm add esp, 0xc
L004bddee:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov ax, word ptr [eax*4 + 0x69f2b0]
  _asm and eax, 0xffff
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cx, word ptr [ecx*4 + 0x69f61c]
  _asm and ecx, 0xffff
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov word ptr [ecx*4 + 0x69f2b0], ax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a8], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a7], 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov byte ptr [eax*4 + 0x69f2a6], 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov word ptr [eax*4 + 0x69f61c], 0
  _asm mov dword ptr [ebp - 0x54], 0
  _asm mov dword ptr [ebp - 0xb8], 0
  _asm jmp L004bdf07
L004bdf01:
  _asm inc dword ptr [ebp - 0xb8]
L004bdf07:
  _asm cmp dword ptr [ebp - 0xb8], 0x13
  _asm jge L004bdf3f
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004bf7b0
  _asm add esp, 8
  _asm cmp eax, 1
  _asm jne L004bdf3a
  _asm mov dword ptr [ebp - 0x54], 1
L004bdf3a:
  _asm jmp L004bdf01
L004bdf3f:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004bdf5e
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004be002
L004bdf5e:
  _asm cmp dword ptr [ebp - 0x54], 0
  _asm je L004be002
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004be002
  _asm push 0xff
  _asm push 0x6e8a00
  _asm push 0x1e8d
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1e0], 0x6e8a00
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x1e8c
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x1e4], 0x6dace0
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0x1e0]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x1e4]
  _asm push eax
  _asm mov eax, dword ptr DAT_006e932c
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004cba90
  _asm add esp, 0x14
L004be002:
  _asm mov dword ptr [ebp - 0xb8], 0
  _asm jmp L004be017
L004be011:
  _asm inc dword ptr [ebp - 0xb8]
L004be017:
  _asm cmp dword ptr [ebp - 0xb8], 0x13
  _asm jge L004be0bc
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004c9950
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x58], eax
  _asm mov dword ptr [ebp - 0x5c], 0
  _asm jmp L004be04c
L004be049:
  _asm inc dword ptr [ebp - 0x5c]
L004be04c:
  _asm cmp dword ptr [ebp - 0x5c], 3
  _asm jge L004be0b7
  _asm push 2
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
  _asm mov dword ptr [ebp - 0x54], eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm mov al, byte ptr [eax + 0x715f80]
  _asm and eax, 0xff
  _asm dec eax
  _asm cmp eax, dword ptr [ebp - 0x54]
  _asm jne L004be0b2
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0x5c]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_00456dc0
  _asm add esp, 0x14
L004be0b2:
  _asm jmp L004be049
L004be0b7:
  _asm jmp L004be011
L004be0bc:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_006adb1e
  _asm cmp eax, 9
  _asm jne L004be0db
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm je L004be158
L004be0db:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004be158
  _asm push -1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm push 0x22
  _asm call FUN_004c3c40
  _asm add esp, 0x10
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004be158
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm jne L004be158
  _asm cmp dword ptr [ebp - 0xb4], 0
  _asm jle L004be158
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004d1de0
  _asm add esp, 8
L004be158:
  _asm jmp L004bd30b
L004be15d:
  _asm call FUN_004c9e00
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004be177
L004be171:
  _asm inc dword ptr [ebp - 0xb4]
L004be177:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004be1d1
  _asm mov al, byte ptr [ebp - 0xb4]
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov byte ptr [ebp + ecx*2 - 0xac], al
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov dword ptr [ebp + ecx*2 - 0xb0], eax
  _asm jmp L004be171
L004be1d1:
  _asm push 0x511610
  _asm push 6
  _asm push 0xd
  _asm lea eax, [ebp - 0xb0]
  _asm push eax
  _asm call qsort
  _asm add esp, 0x10
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004be1fe
L004be1f8:
  _asm inc dword ptr [ebp - 0xb4]
L004be1fe:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004be247
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov al, byte ptr [ebp + eax*4 - 0x4c]
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm lea ecx, [ecx + ecx*2]
  _asm mov cl, byte ptr [ebp + ecx*2 - 0xac]
  _asm and ecx, 0xff
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov byte ptr [ecx*4 + 0x69f2a3], al
  _asm jmp L004be1f8
L004be247:
  _asm mov dword ptr [ebp - 4], 0
  _asm jmp L004be256
L004be253:
  _asm inc dword ptr [ebp - 4]
L004be256:
  _asm cmp dword ptr [ebp - 4], 0x4e
  _asm jge L004be93d
  _asm call rand
  _asm shl eax, 2
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004be2b2
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2f]
  _asm cmp eax, 4
  _asm jge L004be2b2
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6adb2f]
L004be2b2:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb5a]
  _asm and eax, 0xffff
  _asm test eax, eax
  _asm je L004be312
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2c]
  _asm cmp eax, 4
  _asm jge L004be312
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6adb2c]
L004be312:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb22]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004be3e1
  _asm push 1
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 0
  _asm jl L004be3e1
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2c]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm movsx ecx, byte ptr [ecx + 0x6adb2c]
  _asm cmp eax, ecx
  _asm jge L004be3e1
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2c]
  _asm cmp eax, 4
  _asm jge L004be3e1
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6adb2c]
L004be3e1:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb52]
  _asm and eax, 0xff
  _asm cmp eax, 0xd
  _asm jl L004be501
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb34]
  _asm cmp eax, 4
  _asm jge L004be446
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6adb34]
  _asm jmp L004be501
L004be446:
  _asm mov dword ptr [ebp - 0x168], 0
  _asm mov dword ptr [ebp - 0x164], 0
  _asm mov dword ptr [ebp - 0x54], 0
L004be461:
  _asm call rand
  _asm lea eax, [eax + eax*2]
  _asm shl eax, 2
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm mov dword ptr [ebp - 0x168], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x168]
  _asm movsx eax, byte ptr [eax + ecx + 0x6adb2b]
  _asm cmp eax, 4
  _asm jge L004be4d1
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x168]
  _asm inc byte ptr [eax + ecx + 0x6adb2b]
  _asm mov dword ptr [ebp - 0x164], 1
  _asm jmp L004be4f4
L004be4d1:
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov dword ptr [ebp - 0x1e8], eax
  _asm inc dword ptr [ebp - 0x54]
  _asm cmp dword ptr [ebp - 0x1e8], 0x14
  _asm jl L004be4f4
  _asm mov dword ptr [ebp - 0x164], 1
L004be4f4:
  _asm cmp dword ptr [ebp - 0x164], 0
  _asm je L004be461
L004be501:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2c]
  _asm add eax, eax
  _asm add eax, 0x1e
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov cl, byte ptr [ecx + 0x6adb2a]
  _asm and ecx, 0xff
  _asm cmp eax, ecx
  _asm jge L004be80f
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2c]
  _asm test eax, eax
  _asm jle L004be583
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb2c]
  _asm jmp L004be72b
L004be583:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb21]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xc], eax
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm mov dword ptr [ebp - 0x54], eax
  _asm cmp dword ptr [ebp - 0x54], 0
  _asm je L004be72b
  _asm dec dword ptr [ebp - 0x54]
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb22]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0xb8], eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb21], 0xe
  _asm cmp dword ptr [ebp - 0xb8], 0
  _asm jne L004be653
  _asm push 1
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm call FUN_004417d0
  _asm add esp, 8
  _asm dec eax
  _asm mov dword ptr [ebp - 8], eax
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb22], 0
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb22], 1
  _asm jmp L004be679
L004be653:
  _asm cmp dword ptr [ebp - 0xb8], 1
  _asm jne L004be679
  _asm mov eax, dword ptr [ebp - 0x54]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb22], 1
L004be679:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004be702
  _asm call FUN_004197a0
  _asm add dword ptr DAT_006b7428, 0x4e
  _asm push 0x1388
  _asm push 0x1f4
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm push eax
  _asm mov eax, 0xd6d8
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov cl, byte ptr [ecx*4 + 0x69f2a3]
  _asm and ecx, 0xff
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm shl ecx, 4
  _asm sub eax, ecx
  _asm push eax
  _asm push 2
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm push 0x4e
  _asm call FUN_00427330
  _asm add esp, 0x1c
L004be702:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb8e], 1
  _asm push 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm push 0x1f
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004be72b:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2d]
  _asm test eax, eax
  _asm jle L004be764
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb2d]
L004be764:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2e]
  _asm test eax, eax
  _asm jle L004be79d
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb2e]
L004be79d:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb32]
  _asm test eax, eax
  _asm jle L004be7d6
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb32]
L004be7d6:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm movsx eax, byte ptr [eax + 0x6adb2f]
  _asm test eax, eax
  _asm jle L004be80f
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm dec byte ptr [eax + 0x6adb2f]
L004be80f:
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb58]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov byte ptr [ecx + 0x6adb80], al
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb57], 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb58], 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov ax, word ptr [eax + 0x6adb5a]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov word ptr [ecx + 0x6adb82], ax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov word ptr [eax + 0x6adb5a], 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm inc byte ptr [eax + 0x6adb2a]
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb53], 0
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov al, byte ptr [eax + 0x6adb52]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm sub ecx, edx
  _asm mov byte ptr [ecx + 0x6adb51], al
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm sub eax, ecx
  _asm mov byte ptr [eax + 0x6adb52], 0
  _asm jmp L004be253
L004be93d:
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004be952
L004be94c:
  _asm inc dword ptr [ebp - 0xb4]
L004be952:
  _asm cmp dword ptr [ebp - 0xb4], 0x20
  _asm jge L004be9be
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc word ptr [eax*4 + 0x6b3d3e]
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc word ptr [eax*4 + 0x6ad15e]
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc word ptr [eax*4 + 0x6ac4ee]
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc word ptr [eax + eax*2 + 0x69d24e]
  _asm jmp L004be94c
L004be9be:
  _asm movsx eax, word ptr DAT_00716120
  _asm and eax, 3
  _asm lea eax, [eax + eax*2]
  _asm shl eax, 2
  _asm mov dword ptr [ebp - 0x5c], eax
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004be9e6
L004be9e0:
  _asm inc dword ptr [ebp - 0xb4]
L004be9e6:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0069cf0c
  _asm cmp eax, dword ptr [ebp - 0xb4]
  _asm jle L004bea2a
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov al, byte ptr [eax + 0x716260]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x5c]
  _asm movsx ecx, byte ptr [ecx + 0x716290]
  _asm add eax, ecx
  _asm mov ecx, dword ptr [ebp - 0xb4]
  _asm mov byte ptr [ecx + 0x716260], al
  _asm inc dword ptr [ebp - 0x5c]
  _asm jmp L004be9e0
L004bea2a:
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm cmp eax, 8
  _asm jge L004bea4a
  _asm call FUN_004f1b80
L004bea4a:
  _asm push 0x40
  _asm push 0
  _asm lea eax, [ebp - 0x1a8]
  _asm push eax
  _asm call memset
  _asm add esp, 0xc
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004bea72
L004bea6c:
  _asm inc dword ptr [ebp - 0xb4]
L004bea72:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004beb0c
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm cmp dword ptr [ebp + eax*4 - 0x1a8], 0
  _asm jne L004beb07
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm shl eax, 5
  _asm inc byte ptr [eax + 0x69defc]
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp + eax*4 - 0x1a8], 1
L004beb07:
  _asm jmp L004bea6c
L004beb0c:
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004beb21
L004beb1b:
  _asm inc dword ptr [ebp - 0xb4]
L004beb21:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004bec6c
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb37]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jg L004bec67
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb38]
  _asm and eax, 0xff
  _asm cmp eax, 0x10
  _asm jge L004bebba
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb38]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004c0fd0
  _asm add esp, 8
  _asm jmp L004bec67
L004bebba:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L004bec67
  _asm call rand
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov ecx, 0x7fff
  _asm cdq
  _asm idiv ecx
  _asm test eax, eax
  _asm jne L004bec35
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a3]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004c0fd0
  _asm add esp, 8
  _asm jmp L004bec67
L004bec35:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb35]
  _asm and eax, 0xff
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm call FUN_004c0fd0
  _asm add esp, 8
L004bec67:
  _asm jmp L004beb1b
L004bec6c:
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004bec81
L004bec7b:
  _asm inc dword ptr [ebp - 0xb4]
L004bec81:
  _asm cmp dword ptr [ebp - 0xb4], 0x20
  _asm jge L004bed67
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6b3d31]
  _asm cmp eax, 0xd
  _asm jne L004becc2
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6b3d6a]
L004becc2:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ac4e1]
  _asm cmp eax, 0xd
  _asm jne L004becf6
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6ac51a]
L004becf6:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ad151]
  _asm cmp eax, 0xd
  _asm jne L004bed2a
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm inc byte ptr [eax*4 + 0x6ad18a]
L004bed2a:
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm movsx eax, byte ptr [eax + eax*2 + 0x69d241]
  _asm cmp eax, 0xd
  _asm jne L004bed62
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm inc byte ptr [eax + eax*2 + 0x69d27c]
L004bed62:
  _asm jmp L004bec7b
L004bed67:
  _asm movsx eax, word ptr DAT_0069eb24
  _asm test eax, eax
  _asm jne L004beddb
  _asm mov dword ptr [ebp - 0xb4], 0
  _asm jmp L004bed8b
L004bed85:
  _asm inc dword ptr [ebp - 0xb4]
L004bed8b:
  _asm cmp dword ptr [ebp - 0xb4], 0xd
  _asm jge L004beddb
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne L004bedd6
  _asm push 0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm push 0x22
  _asm call FUN_004e59b0
  _asm add esp, 0xc
L004bedd6:
  _asm jmp L004bed85
L004beddb:
  _asm inc byte ptr DAT_006adb1e
  _asm inc word ptr DAT_00716120
L004bede8:
  ;
}
