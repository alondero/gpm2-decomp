// MATCH: exact
// Oracle function at virtual address 0x005370e0. Assembly-lifted by tools/match_asmlift.py.

extern int DAT_005424ec;
extern int DAT_00542554;
extern int DAT_005425c0;
extern int DAT_005488f8;
extern int DAT_005498b4;
extern int DAT_005498bc;
extern int DAT_005498c4;
extern int DAT_0054a890;
extern int DAT_0054b960;
extern int DAT_0054b980;
extern int DAT_0054ba50;
extern int DAT_0054cc14;
extern int DAT_0054cc30;
extern int DAT_0054cca4;
extern int DAT_0054ce7c;
extern int DAT_0054cf80;
extern int DAT_0054df30;
extern int DAT_006f7348;
extern int DAT_0071c8d8;
extern int DAT_0071c8e4;
extern int DAT_007205c8;
extern int DAT_00720788;
extern int DAT_007207b4;
extern int DAT_0072081c;
extern int DAT_00720868;
extern int DAT_0072086c;
extern int DAT_00720870;
extern int DAT_00720874;
extern int DAT_00720878;
extern int DAT_007208a0;
extern int DAT_007208d8;
extern int DAT_007208dc;
extern int DAT_007208f8;
int DdeClientTransaction();
int DdeDisconnect();
int FUN_00503930();
int FUN_00536ce0();
int FUN_00537790();
int FUN_00537890();
int FUN_005378f0();
int sprintf();
int strcpy();

int __stdcall FUN_005370e0(int param_1,int param_2,int param_3,int param_4)
{
  unsigned char local_pad[28];

  _asm mov eax, dword ptr [ebp + 0xc]
  _asm mov dword ptr [ebp - 0x18], eax
  _asm jmp L005375e8
L005370f4:
  _asm mov eax, dword ptr DAT_005424ec
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00503930
  _asm add esp, 8
  _asm mov eax, dword ptr [ebp + 8]
  _asm mov dword ptr DAT_005498bc, eax
  _asm mov dword ptr DAT_005498c4, 7
  _asm push 0x715030
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_0072086c
  _asm mov eax, 0x54e6c0
  _asm add eax, 0xfc
  _asm push eax
  _asm push 0x3f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072086c
  _asm push 0x3f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_007208f8
  _asm xor eax, eax
  _asm jmp L0053760e
L00537165:
  _asm mov eax, dword ptr [ebp + 0x10]
  _asm mov dword ptr [ebp - 0x1c], eax
  _asm jmp L005375c5
L00537170:
  _asm push 0
  _asm push 0
  _asm push 0xe
  _asm push 0x3f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720870
  _asm inc eax
  _asm mov dword ptr DAT_005425c0, eax
  _asm push 0x54b960
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_005425c0
  _asm push eax
  _asm push 0xd
  _asm push 0x3f0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720870
  _asm mov eax, dword ptr DAT_005425c0
  _asm mov byte ptr [eax + 0x54b95f], 0
  _asm movsx eax, byte ptr DAT_0054b960
  _asm test eax, eax
  _asm jne L00537204
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e96
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 4], 0x6dace0
  _asm push 0x2000
  _asm push 0x715030
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208d8
  _asm jmp L005375de
L00537204:
  _asm push 0x54b960
  _asm call FUN_00536ce0
  _asm add esp, 4
  _asm mov dword ptr DAT_0071c8e4, eax
  _asm push 0x7f02
  _asm push 0
  _asm call dword ptr DAT_007208dc
  _asm push eax
  _asm call dword ptr DAT_007207b4
  _asm mov dword ptr DAT_0054cf80, eax
  _asm push 0x7f02
  _asm push 0
  _asm call dword ptr DAT_007208dc
  _asm and eax, 0xffff
  _asm push eax
  _asm push -0xc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720868
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e97
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 8], 0x6dace0
  _asm push 0x54b960
  _asm mov eax, dword ptr [ebp - 8]
  _asm push eax
  _asm push 0x54b850
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x54b850
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_0072086c
  _asm push 0
  _asm push 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072081c
  _asm push 0
  _asm push 2
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072081c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_00537890
  _asm add esp, 4
  _asm mov dword ptr DAT_005498b4, 1
  _asm push 0
  _asm push -1
  _asm push 0x4090
  _asm push 1
  _asm mov eax, dword ptr DAT_0054ce7c
  _asm push eax
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm push 0x54cb90
  _asm call dword ptr DAT_007205c8
  _asm inc eax
  _asm push eax
  _asm push 0x54cb90
  _asm call DdeClientTransaction
  _asm push 0x4e20
  _asm call FUN_00537790
  _asm add esp, 4
  _asm mov dword ptr DAT_00542554, eax
  _asm mov eax, dword ptr DAT_0054cf80
  _asm push eax
  _asm call dword ptr DAT_007207b4
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0054cf80
  _asm push eax
  _asm push -0xc
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720868
  _asm cmp dword ptr DAT_00542554, 0
  _asm je L00537419
  _asm cmp dword ptr DAT_0071c8e4, 0
  _asm je L0053735b
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm call DdeDisconnect
L0053735b:
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e98
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0xc], 0x6dace0
  _asm push 0x54b960
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm push 0x54b850
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x54b850
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_0072086c
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005378f0
  _asm add esp, 4
  _asm push 1
  _asm push 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072081c
  _asm push 1
  _asm push 2
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072081c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e99
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x10], 0x6dace0
  _asm push 0
  _asm push 0x715030
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm push eax
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_007208d8
  _asm jmp L005375de
  _asm jmp L0053759f
L00537419:
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call FUN_005378f0
  _asm add esp, 4
  _asm push 1
  _asm push 1
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072081c
  _asm push 1
  _asm push 2
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720788
  _asm push eax
  _asm call dword ptr DAT_0072081c
  _asm push 0xff
  _asm push 0x6dace0
  _asm push 0x3e9a
  _asm mov eax, dword ptr DAT_006f7348
  _asm push eax
  _asm call dword ptr DAT_007208a0
  _asm mov dword ptr [ebp - 0x14], 0x6dace0
  _asm push 0x54b960
  _asm mov eax, dword ptr [ebp - 0x14]
  _asm push eax
  _asm push 0x54b850
  _asm call sprintf
  _asm add esp, 0xc
  _asm push 0x54b850
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_0072086c
  _asm push 0x54b960
  _asm mov eax, 0x54e6c0
  _asm add eax, 0xfc
  _asm push eax
  _asm call strcpy
  _asm add esp, 8
  _asm mov dword ptr DAT_0071c8d8, 3
  _asm mov byte ptr DAT_0054cc30, 1
  _asm push 0
  _asm push -1
  _asm push 0x4090
  _asm push 1
  _asm mov eax, dword ptr DAT_0054cc14
  _asm push eax
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm push 0x54cb90
  _asm call dword ptr DAT_007205c8
  _asm inc eax
  _asm push eax
  _asm push 0x54cb90
  _asm call DdeClientTransaction
  _asm push 0
  _asm push -1
  _asm push 0x1038
  _asm push 1
  _asm mov eax, dword ptr DAT_0054cca4
  _asm push eax
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm push 0
  _asm push 0
  _asm call DdeClientTransaction
  _asm push 0
  _asm push -1
  _asm push 0x1038
  _asm push 1
  _asm mov eax, dword ptr DAT_0054ba50
  _asm push eax
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm push 0
  _asm push 0
  _asm call DdeClientTransaction
  _asm push 0
  _asm push -1
  _asm push 0x1038
  _asm push 1
  _asm mov eax, dword ptr DAT_0054df30
  _asm push eax
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm push 0
  _asm push 0
  _asm call DdeClientTransaction
  _asm push 0
  _asm push -1
  _asm push 0x20b0
  _asm push 1
  _asm mov eax, dword ptr DAT_0054a890
  _asm push eax
  _asm mov eax, dword ptr DAT_0071c8e4
  _asm push eax
  _asm push 0
  _asm push 0
  _asm call DdeClientTransaction
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720874
  _asm mov dword ptr DAT_0054b980, 0x536360
  _asm push 0
  _asm mov eax, dword ptr DAT_0054b980
  _asm push eax
  _asm mov eax, dword ptr DAT_005424ec
  _asm push eax
  _asm push 0x68
  _asm mov eax, dword ptr DAT_005488f8
  _asm push eax
  _asm call dword ptr DAT_00720878
L0053759f:
  _asm xor eax, eax
  _asm jmp L0053760e
L005375a6:
  _asm push 0
  _asm mov eax, dword ptr [ebp + 8]
  _asm push eax
  _asm call dword ptr DAT_00720874
  _asm mov byte ptr DAT_0054cc30, 0
  _asm xor eax, eax
  _asm jmp L0053760e
  _asm jmp L005375de
L005375c5:
  _asm cmp dword ptr [ebp - 0x1c], 1
  _asm je L00537170
  _asm cmp dword ptr [ebp - 0x1c], 2
  _asm je L005375a6
  _asm jmp L005375de
L005375de:
  _asm jmp L00537607
  _asm jmp L00537607
L005375e8:
  _asm cmp dword ptr [ebp - 0x18], 0x110
  _asm je L005370f4
  _asm cmp dword ptr [ebp - 0x18], 0x111
  _asm je L00537165
  _asm jmp L00537607
L00537607:
  _asm xor eax, eax
  _asm jmp L0053760e
L0053760e:
  ;
}
