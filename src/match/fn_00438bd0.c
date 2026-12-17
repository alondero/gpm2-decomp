// MATCH: exact
// Oracle function at virtual address 0x00438bd0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_006f7348;
extern int DAT_007208a0;
int strcpy();

int FUN_00438bd0()
{
  unsigned char local_pad[200];

  _asm mov dword ptr [ebp - 0x98], 0
  _asm mov byte ptr [ebp - 0x19], 0xff
  _asm mov byte ptr [ebp - 0x18], 0xff
  _asm mov dword ptr [ebp - 0x98], 0
  _asm push 0x716350
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x14
  _asm mov word ptr [ebp - 0x78], 0x399
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x12
  _asm mov word ptr [ebp - 6], 0x1c7
  _asm mov word ptr [ebp - 0xa], 0x1279
  _asm push 0x71635c
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716370
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716384
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x47
  _asm mov byte ptr [ebp - 0x1b], 0x1b
  _asm mov byte ptr [ebp - 0x1a], 0x33
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x14
  _asm mov word ptr [ebp - 0x14], 0x51
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x26
  _asm mov byte ptr [ebp - 0x10], 0x22
  _asm mov word ptr [ebp - 0xe], 0x9a
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xf9
  _asm mov byte ptr [ebp - 3], 0x1b
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x716390
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x14
  _asm mov word ptr [ebp - 0x32], 0x51
  _asm mov byte ptr [ebp - 1], 1
  _asm mov word ptr [ebp - 0x3a], 0xffff
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x71639c
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 7
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x1e
  _asm mov word ptr [ebp - 0x78], 0x20a
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x1e
  _asm mov word ptr [ebp - 6], 0x20a
  _asm mov word ptr [ebp - 0xa], 0x197e
  _asm push 0x7163ac
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7163c0
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7163cc
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x48
  _asm mov byte ptr [ebp - 0x1b], 0x18
  _asm mov byte ptr [ebp - 0x1a], 0x30
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x1e
  _asm mov word ptr [ebp - 0x14], 0x228
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x35
  _asm mov byte ptr [ebp - 0x10], 0xe
  _asm mov word ptr [ebp - 0xe], 0x214
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 7
  _asm mov byte ptr [ebp - 3], 0x39
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x7163d8
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x35
  _asm mov word ptr [ebp - 0x32], 0xf1
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7163e8
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 8
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x1d
  _asm mov word ptr [ebp - 0x78], 0x238
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x18
  _asm mov word ptr [ebp - 6], 0x14f
  _asm mov word ptr [ebp - 0xa], 0x1588
  _asm push 0x7163f0
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716400
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x71640c
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x3f
  _asm mov byte ptr [ebp - 0x1b], 0x13
  _asm mov byte ptr [ebp - 0x1a], 0x2f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x15
  _asm mov word ptr [ebp - 0x14], 0x224
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x28
  _asm mov byte ptr [ebp - 0x10], 0x2a
  _asm mov word ptr [ebp - 0xe], 0x228
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 7
  _asm mov byte ptr [ebp - 3], 0x35
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x716418
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x1b
  _asm mov word ptr [ebp - 0x32], 0x112
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x71642c
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 1
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x18
  _asm mov word ptr [ebp - 0x78], 0x213
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x15
  _asm mov word ptr [ebp - 6], 0x3dd
  _asm mov word ptr [ebp - 0xa], 0x1446
  _asm push 0x716438
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716444
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716458
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x41
  _asm mov byte ptr [ebp - 0x1b], 0x17
  _asm mov byte ptr [ebp - 0x1a], 0x2f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x11
  _asm mov word ptr [ebp - 0x14], 0x329
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x23
  _asm mov byte ptr [ebp - 0x10], 0
  _asm mov word ptr [ebp - 0xe], 0
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 8
  _asm mov byte ptr [ebp - 3], 0x33
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x716464
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x15
  _asm mov word ptr [ebp - 0x32], 0x1c4
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0xffff
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716478
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0xc
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x18
  _asm mov word ptr [ebp - 0x78], 0x26d
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x15
  _asm mov word ptr [ebp - 6], 0x3e
  _asm mov word ptr [ebp - 0xa], 0xe2a
  _asm push 0x716484
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716490
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7164a4
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x4e
  _asm mov byte ptr [ebp - 0x1b], 0x1b
  _asm mov byte ptr [ebp - 0x1a], 0x36
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x12
  _asm mov word ptr [ebp - 0x14], 0x230
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x31
  _asm mov byte ptr [ebp - 0x10], 0x37
  _asm mov word ptr [ebp - 0xe], 0x174
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 6
  _asm mov byte ptr [ebp - 3], 0x44
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x7164b0
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x15
  _asm mov word ptr [ebp - 0x32], 0x3b8
  _asm mov byte ptr [ebp - 1], 1
  _asm mov word ptr [ebp - 0x3a], 0xffff
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7164bc
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 5
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x1d
  _asm mov word ptr [ebp - 0x78], 0xae
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x1c
  _asm mov word ptr [ebp - 6], 0x39f
  _asm mov word ptr [ebp - 0xa], 0x1302
  _asm push 0x7164c8
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7164dc
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7164e8
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x45
  _asm mov byte ptr [ebp - 0x1b], 0x15
  _asm mov byte ptr [ebp - 0x1a], 0x2f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x1a
  _asm mov word ptr [ebp - 0x14], 0xb2
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x2c
  _asm mov byte ptr [ebp - 0x10], 0x1f
  _asm mov word ptr [ebp - 0xe], 0x377
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xf9
  _asm mov byte ptr [ebp - 3], 0x2b
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x7164f0
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x1b
  _asm mov word ptr [ebp - 0x32], 0x295
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716504
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 9
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x14
  _asm mov word ptr [ebp - 0x78], 0xda
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x13
  _asm mov word ptr [ebp - 6], 0x2a6
  _asm mov word ptr [ebp - 0xa], 0x1238
  _asm push 0x716510
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716524
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716538
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x48
  _asm mov byte ptr [ebp - 0x1b], 0x17
  _asm mov byte ptr [ebp - 0x1a], 0x2f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x10
  _asm mov word ptr [ebp - 0x14], 0x11a
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x26
  _asm mov byte ptr [ebp - 0x10], 0x23
  _asm mov word ptr [ebp - 0xe], 0x2c0
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xf9
  _asm mov byte ptr [ebp - 3], 0x3b
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x716544
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x11
  _asm mov word ptr [ebp - 0x32], 0xe1
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716550
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0xd
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x1d
  _asm mov word ptr [ebp - 0x78], 0x2f0
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x1b
  _asm mov word ptr [ebp - 6], 0x64
  _asm mov word ptr [ebp - 0xa], 0x1611
  _asm push 0x71655c
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716568
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716578
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x3d
  _asm mov byte ptr [ebp - 0x1b], 0x13
  _asm mov byte ptr [ebp - 0x1a], 0x28
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x19
  _asm mov word ptr [ebp - 0x14], 0x11a
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x22
  _asm mov byte ptr [ebp - 0x10], 3
  _asm mov word ptr [ebp - 0xe], 0x280
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 7
  _asm push 0x716584
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x1c
  _asm mov word ptr [ebp - 0x32], 0x7c
  _asm mov byte ptr [ebp - 3], 0x2b
  _asm mov byte ptr [ebp - 2], 1
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716590
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 2
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x30
  _asm mov word ptr [ebp - 0x78], 0x338
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x2e
  _asm mov word ptr [ebp - 6], 0xd3
  _asm mov word ptr [ebp - 0xa], 0x1d03
  _asm push 0x71659c
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7165b0
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7165c4
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x2d
  _asm mov byte ptr [ebp - 0x1b], 0xf
  _asm mov byte ptr [ebp - 0x1a], 0x1f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x2b
  _asm mov word ptr [ebp - 0x14], 0x246
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x16
  _asm mov byte ptr [ebp - 0x10], 0x25
  _asm mov word ptr [ebp - 0xe], 0x110
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 7
  _asm mov byte ptr [ebp - 3], 3
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x7165d0
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x2c
  _asm mov word ptr [ebp - 0x32], 0x181
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7165dc
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 3
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x35
  _asm mov word ptr [ebp - 0x78], 0x19c
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x35
  _asm mov word ptr [ebp - 6], 0x19c
  _asm mov word ptr [ebp - 0xa], 0x1de8
  _asm push 0x7165e0
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7165f0
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716604
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x2c
  _asm mov byte ptr [ebp - 0x1b], 0xf
  _asm mov byte ptr [ebp - 0x1a], 0x1f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x39
  _asm mov word ptr [ebp - 0x14], 0x75
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x23
  _asm mov byte ptr [ebp - 0x10], 0x2f
  _asm mov word ptr [ebp - 0xe], 0xaa
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xfa
  _asm mov byte ptr [ebp - 3], 0x25
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x716610
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x36
  _asm mov word ptr [ebp - 0x32], 0x188
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716620
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 6
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x1a
  _asm mov word ptr [ebp - 0x78], 0x1a3
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x19
  _asm mov word ptr [ebp - 6], 0x3a2
  _asm mov word ptr [ebp - 0xa], 0x18c7
  _asm push 0x716628
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716638
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716648
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x35
  _asm mov byte ptr [ebp - 0x1b], 0x11
  _asm mov byte ptr [ebp - 0x1a], 0x23
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x17
  _asm mov word ptr [ebp - 0x14], 0x34c
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x12
  _asm mov byte ptr [ebp - 0x10], 2
  _asm mov word ptr [ebp - 0xe], 0x2f2
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 7
  _asm mov byte ptr [ebp - 3], 0xd
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x716654
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x18
  _asm mov word ptr [ebp - 0x32], 0x1ce
  _asm mov byte ptr [ebp - 1], 4
  _asm mov word ptr [ebp - 0x3a], 1
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716664
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0xb
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x17
  _asm mov word ptr [ebp - 0x78], 0xdc
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x16
  _asm mov word ptr [ebp - 6], 0x1be
  _asm mov word ptr [ebp - 0xa], 0x129f
  _asm push 0x71666c
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x71667c
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x71668c
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x47
  _asm mov byte ptr [ebp - 0x1b], 0x18
  _asm mov byte ptr [ebp - 0x1a], 0x31
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x14
  _asm mov word ptr [ebp - 0x14], 0x260
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x29
  _asm mov byte ptr [ebp - 0x10], 0xa
  _asm mov word ptr [ebp - 0xe], 0xa5
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 7
  _asm mov byte ptr [ebp - 3], 0x23
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x716698
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x14
  _asm mov word ptr [ebp - 0x32], 0x219
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7166a8
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 2
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x15
  _asm mov word ptr [ebp - 0x78], 0xb4
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x15
  _asm mov word ptr [ebp - 6], 0xb4
  _asm mov word ptr [ebp - 0xa], 0x1366
  _asm push 0x7166b4
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7166c8
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7166dc
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x43
  _asm mov byte ptr [ebp - 0x1b], 0x17
  _asm mov byte ptr [ebp - 0x1a], 0x2f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x14
  _asm mov word ptr [ebp - 0x14], 0x367
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x27
  _asm mov byte ptr [ebp - 0x10], 0x3b
  _asm mov word ptr [ebp - 0xe], 0x2c
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 5
  _asm mov byte ptr [ebp - 3], 0x40
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x7166e8
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x12
  _asm mov word ptr [ebp - 0x32], 0x2e2
  _asm mov byte ptr [ebp - 1], 4
  _asm mov word ptr [ebp - 0x3a], 1
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7166f8
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 4
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0xe
  _asm mov word ptr [ebp - 0x78], 0x17
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0xe
  _asm mov word ptr [ebp - 6], 0x17
  _asm mov word ptr [ebp - 0xa], 0xfe8
  _asm push 0x716700
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716714
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716728
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x53
  _asm mov byte ptr [ebp - 0x1b], 0x1d
  _asm mov byte ptr [ebp - 0x1a], 0x3b
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0xa
  _asm mov word ptr [ebp - 0x14], 0xda
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x2e
  _asm mov byte ptr [ebp - 0x10], 1
  _asm mov word ptr [ebp - 0xe], 0x2b5
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 5
  _asm mov byte ptr [ebp - 3], 0x3d
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x716734
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0xe
  _asm mov word ptr [ebp - 0x32], 0xb
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716744
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 4
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x2a
  _asm mov word ptr [ebp - 0x78], 0x3d0
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x2a
  _asm mov word ptr [ebp - 6], 0x3d0
  _asm mov word ptr [ebp - 0xa], 0x190b
  _asm push 0x71674c
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716760
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716774
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x35
  _asm mov byte ptr [ebp - 0x1b], 0x11
  _asm mov byte ptr [ebp - 0x1a], 0x22
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x25
  _asm mov word ptr [ebp - 0x14], 0xd1
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x37
  _asm mov byte ptr [ebp - 0x10], 0x35
  _asm mov word ptr [ebp - 0xe], 0x214
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 5
  _asm mov byte ptr [ebp - 3], 0x21
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x716780
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x26
  _asm mov word ptr [ebp - 0x32], 0x13
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 1
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716794
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0xa
  _asm mov word ptr [ebp - 0x7c], 0x270f
  _asm mov word ptr [ebp - 0x7a], 0x270f
  _asm mov word ptr [ebp - 0x78], 0x270f
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x21
  _asm mov word ptr [ebp - 6], 0x1a5
  _asm mov word ptr [ebp - 0xa], 0x1681
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x9c], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0x9c]
  _asm push eax
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa0]
  _asm push eax
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa4]
  _asm push eax
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x3a
  _asm mov byte ptr [ebp - 0x1b], 0x14
  _asm mov byte ptr [ebp - 0x1a], 0x29
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x20
  _asm mov word ptr [ebp - 0x14], 0x9f
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x20
  _asm mov byte ptr [ebp - 0x10], 0x32
  _asm mov word ptr [ebp - 0xe], 0x1eb
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 8
  _asm mov byte ptr [ebp - 3], 0x37
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xa8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xa8]
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 0x270f
  _asm mov word ptr [ebp - 0x34], 0x270f
  _asm mov word ptr [ebp - 0x32], 0x270f
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7167a0
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0xe
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x14
  _asm mov word ptr [ebp - 0x78], 0xf7
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x14
  _asm mov word ptr [ebp - 6], 0xf7
  _asm mov word ptr [ebp - 0xa], 0xea6
  _asm push 0x7167ac
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7167b8
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7167c4
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x4d
  _asm mov byte ptr [ebp - 0x1b], 0x1a
  _asm mov byte ptr [ebp - 0x1a], 0x32
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x12
  _asm mov word ptr [ebp - 0x14], 0x102
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x30
  _asm mov byte ptr [ebp - 0x10], 0
  _asm mov word ptr [ebp - 0xe], 0xb9
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 5
  _asm mov byte ptr [ebp - 3], 0x40
  _asm mov byte ptr [ebp - 2], 1
  _asm push 0x7167d0
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0x10
  _asm mov word ptr [ebp - 0x32], 0x3d6
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x7167dc
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0xa
  _asm mov word ptr [ebp - 0x7c], 1
  _asm mov word ptr [ebp - 0x7a], 0x11
  _asm mov word ptr [ebp - 0x78], 0x8c
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x11
  _asm mov word ptr [ebp - 6], 0x8c
  _asm mov word ptr [ebp - 0xa], 0x1464
  _asm push 0x7167e8
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x7167fc
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0x716808
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x51
  _asm mov byte ptr [ebp - 0x1b], 0x1b
  _asm mov byte ptr [ebp - 0x1a], 0x39
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x10
  _asm mov word ptr [ebp - 0x14], 0xb3
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x2f
  _asm mov byte ptr [ebp - 0x10], 0x33
  _asm mov word ptr [ebp - 0xe], 0x1e0
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xfb
  _asm mov byte ptr [ebp - 3], 0x3d
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0x716814
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 1
  _asm mov word ptr [ebp - 0x34], 0xf
  _asm mov word ptr [ebp - 0x32], 0x1f9
  _asm mov byte ptr [ebp - 1], 2
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716820
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 1
  _asm mov word ptr [ebp - 0x7c], 0x270f
  _asm mov word ptr [ebp - 0x7a], 0x270f
  _asm mov word ptr [ebp - 0x78], 0x270f
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x19
  _asm mov word ptr [ebp - 6], 0x28
  _asm mov word ptr [ebp - 0xa], 0x1760
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xac], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xac]
  _asm push eax
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb0]
  _asm push eax
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb4]
  _asm push eax
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x45
  _asm mov byte ptr [ebp - 0x1b], 0x17
  _asm mov byte ptr [ebp - 0x1a], 0x2e
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0x16
  _asm mov word ptr [ebp - 0x14], 0x2fa
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x28
  _asm mov byte ptr [ebp - 0x10], 0x1a
  _asm mov word ptr [ebp - 0xe], 0x2b1
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xfb
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xb8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xb8]
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 0
  _asm mov word ptr [ebp - 0x34], 0
  _asm mov word ptr [ebp - 0x32], 0
  _asm mov byte ptr [ebp - 3], 0x2a
  _asm mov byte ptr [ebp - 2], 0
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
  _asm push 0x716828
  _asm lea eax, [ebp - 0x94]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x80], 0x14
  _asm mov word ptr [ebp - 0x7c], 0x270f
  _asm mov word ptr [ebp - 0x7a], 0x270f
  _asm mov word ptr [ebp - 0x78], 0x270f
  _asm mov byte ptr [ebp - 8], 1
  _asm mov byte ptr [ebp - 7], 0x11
  _asm mov word ptr [ebp - 6], 0x242
  _asm mov word ptr [ebp - 0xa], 0x154c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xbc], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xbc]
  _asm push eax
  _asm lea eax, [ebp - 0x76]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc0], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xc0]
  _asm push eax
  _asm lea eax, [ebp - 0x62]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc4], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xc4]
  _asm push eax
  _asm lea eax, [ebp - 0x4e]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov byte ptr [ebp - 0x1c], 0x48
  _asm mov byte ptr [ebp - 0x1b], 0x17
  _asm mov byte ptr [ebp - 0x1a], 0x2f
  _asm mov byte ptr [ebp - 0x17], 1
  _asm mov byte ptr [ebp - 0x16], 0xf
  _asm mov word ptr [ebp - 0x14], 0x1e6
  _asm mov byte ptr [ebp - 0x12], 1
  _asm mov byte ptr [ebp - 0x11], 0x24
  _asm mov byte ptr [ebp - 0x10], 0x2d
  _asm mov word ptr [ebp - 0xe], 0x140
  _asm mov word ptr [ebp - 0xc], 0x1f4
  _asm mov byte ptr [ebp - 4], 0xfb
  _asm mov byte ptr [ebp - 3], 0x33
  _asm mov byte ptr [ebp - 2], 0
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x384
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc8], 0x6dace0
  _asm mov eax, dword ptr [ebp - 0xc8]
  _asm push eax
  _asm lea eax, [ebp - 0x30]
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov word ptr [ebp - 0x36], 0
  _asm mov word ptr [ebp - 0x34], 0
  _asm mov word ptr [ebp - 0x32], 0
  _asm mov byte ptr [ebp - 1], 3
  _asm mov word ptr [ebp - 0x3a], 0
  _asm lea esi, [ebp - 0x94]
  _asm mov eax, dword ptr [ebp - 0x98]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea edi, [eax*4 + 0x6b65f0]
  _asm mov ecx, 0x25
  _asm rep movsd
  _asm inc dword ptr [ebp - 0x98]
L0043a244:
  ;
}
