// MATCH: exact
// Oracle function at virtual address 0x00486220. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern int DAT_00638cf0;
extern int DAT_00645fc6;
extern int DAT_0064745a;
extern int DAT_006510d2;
extern int DAT_00651b10;
extern int DAT_0066120a;
extern int DAT_0066d1ac;
extern int DAT_0066d252;
extern int DAT_0066d266;
extern int DAT_0066d268;
extern int DAT_0066d26a;
extern int DAT_0066dc37;
extern int DAT_0066e508;
extern int DAT_006dc7e0;
extern int DAT_0071877c;
extern int DAT_00718780;
int FUN_00441710();
int FUN_00486160();
int FUN_00487020();
int FUN_004870a0();
int FUN_00489770();
int FUN_0048a090();
int FUN_004c1580();
int FUN_00511a30();

int FUN_00486220()
{
  unsigned char local_pad[88];

  _asm mov dword ptr [ebp - 0x48], 0
  _asm call FUN_00486160
  _asm call FUN_00489770
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486249
L00486246:
  _asm inc dword ptr [ebp - 0x4c]
L00486249:
  _asm cmp dword ptr [ebp - 0x4c], 0xd
  _asm jge L0048627e
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69f2a6]
  _asm and eax, 0xff
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov dword ptr [ebp + ecx*4 - 0x44], eax
  _asm jmp L00486246
L0048627e:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L004862e4
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L0048629d
L0048629a:
  _asm inc dword ptr [ebp - 0x4c]
L0048629d:
  _asm cmp dword ptr [ebp - 0x4c], 3
  _asm jge L004862c3
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm lea eax, [eax + eax*4 + 5]
  _asm mov al, byte ptr [eax*2 + 0x66d3e0]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov byte ptr [ecx + 0x651b10], al
  _asm jmp L0048629a
L004862c3:
  _asm mov al, byte ptr DAT_00651b10
  _asm and eax, 0xffff00ff
  _asm mov word ptr DAT_006510d2, ax
  _asm mov ax, word ptr DAT_006510d2
  _asm mov word ptr DAT_0066120a, ax
  _asm jmp L0048633f
L004862e4:
  _asm mov dword ptr [ebp - 4], 0
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L004862fa
L004862f7:
  _asm inc dword ptr [ebp - 0x4c]
L004862fa:
  _asm cmp dword ptr [ebp - 0x4c], 0xd
  _asm jge L0048633f
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr [eax*4 + 0x69eb3b]
  _asm and eax, 0xff
  _asm test eax, eax
  _asm jne L0048633a
  _asm mov al, byte ptr [ebp - 0x4c]
  _asm mov ecx, dword ptr [ebp - 4]
  _asm mov byte ptr [ecx + 0x651b10], al
  _asm inc dword ptr [ebp - 4]
L0048633a:
  _asm jmp L004862f7
L0048633f:
  _asm mov al, byte ptr DAT_00651b10
  _asm and eax, 0xffff00ff
  _asm mov word ptr DAT_006510d2, ax
  _asm mov ax, word ptr DAT_006510d2
  _asm mov word ptr DAT_0066120a, ax
  _asm mov word ptr DAT_0064745a, 0
  _asm mov word ptr DAT_0066d266, 0
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L00486397
  _asm mov ax, word ptr DAT_006dc7e0
  _asm mov word ptr DAT_00638cf0, ax
  _asm mov word ptr DAT_0066d1ac, 3
  _asm jmp L004863d2
L00486397:
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je L004863b4
  _asm mov eax, dword ptr DAT_0057b2e6
  _asm mov word ptr DAT_00638cf0, ax
  _asm jmp L004863bd
L004863b4:
  _asm mov word ptr DAT_00638cf0, 0
L004863bd:
  _asm mov ax, word ptr DAT_00638cf0
  _asm mov word ptr DAT_006dc7e0, ax
  _asm mov eax, dword ptr [ebp - 4]
  _asm mov word ptr DAT_0066d1ac, ax
L004863d2:
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L004863e1
L004863de:
  _asm inc dword ptr [ebp - 0x4c]
L004863e1:
  _asm cmp dword ptr [ebp - 0x4c], 0x10
  _asm jge L004863fa
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov byte ptr [eax + 0x6515a0], 0
  _asm jmp L004863de
L004863fa:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 5
  _asm je L0048641a
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 4
  _asm jne L0048642a
L0048641a:
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L0048683a
L0048642a:
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486439
L00486436:
  _asm inc dword ptr [ebp - 0x4c]
L00486439:
  _asm cmp dword ptr [ebp - 0x4c], 0x27
  _asm jge L00486835
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L0048648d
  _asm mov eax, dword ptr [ebp - 0x48]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm inc dword ptr [ebp - 0x48]
L0048648d:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x50d], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x50e], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x76], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x80], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x504], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_0048a090
  _asm add esp, 4
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0x8d
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x74]
  _asm and eax, 0xffffffe0
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x74], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x20], 0xc
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1c], 0xc
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1e], 0xc
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 1
  _asm jne L00486650
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1e], 0x3c
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1c], 0x3c
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x20], 0x3c
L00486650:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x2a], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x21], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1a], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0xe], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x6c], 0x73
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x7a], 1
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x28], 4
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x64], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x5e], 5
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x5f], 0xff
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x60], 0xff
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x61], 0xff
  _asm mov eax, dword ptr [ebp - 0x4c]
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
  _asm test eax, eax
  _asm jne L00486830
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1e], 5
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x7e], 7
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_004870a0
  _asm add esp, 4
L00486830:
  _asm jmp L00486436
L00486835:
  _asm jmp L00486af4
L0048683a:
  _asm mov dword ptr [ebp - 0x58], 0x27
  _asm mov dword ptr [ebp - 0x54], 0
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486857
L00486854:
  _asm inc dword ptr [ebp - 0x4c]
L00486857:
  _asm cmp dword ptr [ebp - 0x4c], 0x27
  _asm jge L00486af4
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov al, byte ptr [eax + ecx + 0x514]
  _asm and eax, 0xff
  _asm cmp eax, 8
  _asm jge L00486ab6
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x502]
  _asm cmp eax, 0x1a
  _asm jge L00486ab6
  _asm inc dword ptr [ebp - 0x54]
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x502]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x2a], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm movsx eax, word ptr [eax + ecx + 0x74]
  _asm and eax, 0x220
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x74], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x21], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x1a], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0xe], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x6c], 0x73
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x7a], 1
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x28], 4
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0xf
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 8], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x64], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x78], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f4], 0x270f
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f6], 0x270f
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x4f8], 0x270f
  _asm jmp L00486aef
L00486ab6:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 6], 0x8e
  _asm mov eax, dword ptr [ebp - 0x58]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0xc], ax
L00486aef:
  _asm jmp L00486854
L00486af4:
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066d268
  _asm test eax, eax
  _asm jne L00486b8f
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486b12
L00486b0f:
  _asm inc dword ptr [ebp - 0x4c]
L00486b12:
  _asm cmp dword ptr [ebp - 0x4c], 0x27
  _asm jge L00486b8f
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x6e], 0x17
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x70], 0x17
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x72], 0x17
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x16], 0
  _asm jmp L00486b0f
L00486b8f:
  _asm call FUN_00511a30
  _asm mov word ptr DAT_0066d26a, 0x27
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm je L00486cb7
  _asm mov eax, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + 0xc32], 2
  _asm mov word ptr DAT_0066d26a, 0xc
  _asm mov dword ptr [ebp - 0x4c], 0xd
  _asm jmp L00486bd1
L00486bce:
  _asm inc dword ptr [ebp - 0x4c]
L00486bd1:
  _asm cmp dword ptr [ebp - 0x4c], 0x27
  _asm jge L00486c18
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x24], 0xffff
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x22], 0xffff
  _asm jmp L00486bce
L00486c18:
  _asm mov word ptr DAT_0066d252, 0x5a
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486c30
L00486c2d:
  _asm inc dword ptr [ebp - 0x4c]
L00486c30:
  _asm cmp dword ptr [ebp - 0x4c], 0x27
  _asm jge L00486cb7
  _asm mov al, byte ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov byte ptr [ecx + edx + 0x20], al
  _asm mov ax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x1c], ax
  _asm mov ax, word ptr DAT_0066d252
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 9
  _asm add ecx, edx
  _asm add ecx, edx
  _asm lea ecx, [ecx + ecx*2]
  _asm mov edx, dword ptr DAT_00638ba8
  _asm mov word ptr [ecx + edx + 0x1e], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x7e], 0x14
  _asm jmp L00486c2d
L00486cb7:
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486cc6
L00486cc3:
  _asm inc dword ptr [ebp - 0x4c]
L00486cc6:
  _asm cmp dword ptr [ebp - 0x4c], 0xd
  _asm jge L00486dec
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm movsx eax, word ptr [eax + 0x6515c0]
  _asm test eax, eax
  _asm jle L00486db5
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm jne L00486db5
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm mov dword ptr [ebp - 8], eax
  _asm cmp dword ptr [ebp - 8], 0
  _asm jl L00486d22
  _asm cmp dword ptr [ebp - 8], 0x20
  _asm jl L00486d29
L00486d22:
  _asm mov dword ptr [ebp - 8], 0
L00486d29:
  _asm mov eax, dword ptr [ebp - 8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*2]
  _asm movsx eax, byte ptr [eax*4 + 0x6ad160]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, eax
  _asm mov dword ptr [ebp - 0xc], eax
  _asm mov dword ptr [ebp - 0x50], 1
  _asm jmp L00486d56
L00486d53:
  _asm inc dword ptr [ebp - 0x50]
L00486d56:
  _asm cmp dword ptr [ebp - 0x50], 6
  _asm jge L00486d90
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [ecx + eax*2]
  _asm lea eax, [eax + eax*8]
  _asm sub eax, ecx
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm movsx eax, word ptr [eax + ecx*2 + 0x6515ee]
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm inc ecx
  _asm imul eax, ecx
  _asm shl eax, 2
  _asm lea eax, [eax + eax*4]
  _asm add dword ptr [ebp - 0xc], eax
  _asm jmp L00486d53
L00486d90:
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm sar eax, 2
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f136], eax
  _asm jmp L00486de7
L00486db5:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm push eax
  _asm call FUN_00441710
  _asm add esp, 4
  _asm push eax
  _asm call FUN_004c1580
  _asm add esp, 4
  _asm sar eax, 2
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm lea ecx, [ecx + ecx*8]
  _asm lea ecx, [edx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm lea ecx, [ecx + ecx*4]
  _asm add ecx, edx
  _asm mov dword ptr [ecx*4 + 0x69f136], eax
L00486de7:
  _asm jmp L00486cc3
L00486dec:
  _asm mov word ptr DAT_00645fc6, 0
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_0066dc37
  _asm cmp eax, 2
  _asm jne L00486fff
  _asm mov dword ptr [ebp - 0x4c], 0
  _asm jmp L00486e14
L00486e11:
  _asm inc dword ptr [ebp - 0x4c]
L00486e14:
  _asm cmp dword ptr [ebp - 0x4c], 0x27
  _asm jge L00486fff
  _asm mov dword ptr [ebp - 0x50], 0
  _asm jmp L00486e2d
L00486e2a:
  _asm inc dword ptr [ebp - 0x50]
L00486e2d:
  _asm cmp dword ptr [ebp - 0x50], 0x5a
  _asm jge L00486e50
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [eax + eax*4]
  _asm mov ecx, dword ptr [ebp - 0x50]
  _asm mov byte ptr [ecx + eax*2 + 0x646670], 0x63
  _asm jmp L00486e2a
L00486e50:
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov byte ptr [eax + 0x647460], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x22]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651250], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov ax, word ptr [eax + ecx + 0x24]
  _asm mov ecx, dword ptr [ebp - 0x4c]
  _asm mov edx, ecx
  _asm shl ecx, 3
  _asm sub ecx, edx
  _asm mov word ptr [ecx*2 + 0x651252], ax
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x651254], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x651256], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x651258], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x65125a], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x65125c], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x638810], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x638812], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x638814], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x638816], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x638818], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x63881a], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 3
  _asm sub eax, ecx
  _asm mov word ptr [eax*2 + 0x63881c], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov byte ptr [eax + ecx + 0x18], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x512], 0
  _asm mov eax, dword ptr [ebp - 0x4c]
  _asm mov ecx, eax
  _asm shl eax, 9
  _asm add eax, ecx
  _asm add eax, ecx
  _asm lea eax, [eax + eax*2]
  _asm mov ecx, dword ptr DAT_00638ba8
  _asm mov word ptr [eax + ecx + 0x5a6], 0
  _asm jmp L00486e11
L00486fff:
  _asm call FUN_00487020
  _asm mov dword ptr DAT_0071877c, 0x63
  _asm mov dword ptr DAT_00718780, 0
L00487018:
  ;
}
