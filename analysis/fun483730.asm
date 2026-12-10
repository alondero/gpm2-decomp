00483730 push     ebp
00483731 mov      ebp, esp
00483733 sub      esp, 0xd8
00483739 push     ebx
0048373a push     esi
0048373b push     edi
0048373c mov      dword ptr [ebp - 0x10], 0
00483743 cmp      dword ptr [0x717610], 0
0048374a jl       0x483761
00483750 mov      eax, dword ptr [0x717610]
00483755 shl      eax, 6
00483758 mov      eax, dword ptr [eax + 0x692f9c]
0048375e mov      dword ptr [ebp - 4], eax
00483761 mov      eax, dword ptr [ebp - 4]
00483764 mov      dword ptr [ebp - 0xcc], eax
0048376a jmp      0x4844b5
0048376f inc      byte ptr [0x64604e]
00483775 xor      eax, eax
00483777 mov      al, byte ptr [0x64604e]
0048377c cmp      eax, 3
0048377f jne      0x48378c
00483785 mov      byte ptr [0x64604e], 0
0048378c push     1
0048378e call     0x481810
00483793 add      esp, 4
00483796 jmp      0x4845d1
0048379b mov      dword ptr [0x69c994], 9
004837a5 call     0x532820
004837aa jmp      0x4845d1
004837af xor      eax, eax
004837b1 mov      ax, word ptr [0x66e508]
004837b7 test     al, 8
004837b9 je       0x48399b
004837bf mov      eax, dword ptr [0x638ba8]
004837c4 movsx    eax, word ptr [eax + 0x1a]
004837c8 test     eax, eax
004837ca jle      0x48399b
004837d0 xor      eax, eax
004837d2 mov      ax, word ptr [0x66e508]
004837d8 test     al, 0x80
004837da je       0x48399b
004837e0 mov      dword ptr [ebp - 0x14], 0x82
004837e7 mov      dword ptr [ebp - 0xc], 0
004837ee jmp      0x4837f6
004837f3 inc      dword ptr [ebp - 0xc]
004837f6 movsx    eax, word ptr [0x66d26a]
004837fd cmp      eax, dword ptr [ebp - 0xc]
00483800 jle      0x483906
00483806 mov      eax, dword ptr [ebp - 0x14]
00483809 mov      ax, word ptr [eax*2 + 0x638bb0]
00483811 mov      ecx, dword ptr [ebp - 0xc]
00483814 mov      edx, ecx
00483816 shl      ecx, 9
00483819 add      ecx, edx
0048381b add      ecx, edx
0048381d lea      ecx, [ecx + ecx*2]
00483820 mov      edx, dword ptr [0x638ba8]
00483826 mov      word ptr [ecx + edx + 4], ax
0048382b inc      dword ptr [ebp - 0x14]
0048382e mov      eax, dword ptr [ebp - 0x14]
00483831 mov      ax, word ptr [eax*2 + 0x638bb0]
00483839 mov      ecx, dword ptr [ebp - 0xc]
0048383c mov      edx, ecx
0048383e shl      ecx, 9
00483841 add      ecx, edx
00483843 add      ecx, edx
00483845 lea      ecx, [ecx + ecx*2]
00483848 mov      edx, dword ptr [0x638ba8]
0048384e mov      word ptr [ecx + edx], ax
00483852 inc      dword ptr [ebp - 0x14]
00483855 mov      eax, dword ptr [ebp - 0x14]
00483858 mov      ax, word ptr [eax*2 + 0x638bb0]
00483860 mov      ecx, dword ptr [ebp - 0xc]
00483863 mov      edx, ecx
00483865 shl      ecx, 9
00483868 add      ecx, edx
0048386a add      ecx, edx
0048386c lea      ecx, [ecx + ecx*2]
0048386f mov      edx, dword ptr [0x638ba8]
00483875 mov      word ptr [ecx + edx + 2], ax
0048387a inc      dword ptr [ebp - 0x14]
0048387d mov      eax, dword ptr [ebp - 0x14]
00483880 mov      ax, word ptr [eax*2 + 0x638bb0]
00483888 mov      ecx, dword ptr [ebp - 0xc]
0048388b mov      edx, ecx
0048388d shl      ecx, 9
00483890 add      ecx, edx
00483892 add      ecx, edx
00483894 lea      ecx, [ecx + ecx*2]
00483897 mov      edx, dword ptr [0x638ba8]
0048389d mov      word ptr [ecx + edx + 0xa], ax
004838a2 inc      dword ptr [ebp - 0x14]
004838a5 mov      eax, dword ptr [ebp - 0x14]
004838a8 mov      ax, word ptr [eax*2 + 0x638bb0]
004838b0 mov      ecx, dword ptr [ebp - 0xc]
004838b3 mov      edx, ecx
004838b5 shl      ecx, 9
004838b8 add      ecx, edx
004838ba add      ecx, edx
004838bc lea      ecx, [ecx + ecx*2]
004838bf mov      edx, dword ptr [0x638ba8]
004838c5 mov      word ptr [ecx + edx + 0x66], ax
004838ca inc      dword ptr [ebp - 0x14]
004838cd mov      eax, dword ptr [ebp - 0xc]
004838d0 mov      ecx, eax
004838d2 shl      eax, 9
004838d5 add      eax, ecx
004838d7 add      eax, ecx
004838d9 lea      eax, [eax + eax*2]
004838dc mov      ecx, dword ptr [0x638ba8]
004838e2 mov      ax, word ptr [eax + ecx + 0x66]
004838e7 mov      ecx, dword ptr [ebp - 0xc]
004838ea mov      edx, ecx
004838ec shl      ecx, 9
004838ef add      ecx, edx
004838f1 add      ecx, edx
004838f3 lea      ecx, [ecx + ecx*2]
004838f6 mov      edx, dword ptr [0x638ba8]
004838fc mov      word ptr [ecx + edx + 0x62], ax
00483901 jmp      0x4837f3
00483906 mov      eax, dword ptr [0x638ba8]
0048390b mov      word ptr [eax + 0xc26], 0
00483914 mov      eax, dword ptr [0x638ba8]
00483919 mov      ax, word ptr [eax + 0xc26]
00483920 mov      ecx, dword ptr [0x638ba8]
00483926 mov      word ptr [ecx + 0x620], ax
0048392d mov      eax, dword ptr [0x638ba8]
00483932 mov      ax, word ptr [eax + 0x620]
00483939 mov      ecx, dword ptr [0x638ba8]
0048393f mov      word ptr [ecx + 0x1a], ax
00483943 mov      eax, dword ptr [0x638ba8]
00483948 mov      word ptr [eax + 0xc26], 0
00483951 mov      eax, dword ptr [0x638ba8]
00483956 mov      ax, word ptr [eax + 0xc26]
0048395d mov      ecx, dword ptr [0x638ba8]
00483963 mov      word ptr [ecx + 0x620], ax
0048396a mov      eax, dword ptr [0x638ba8]
0048396f mov      ax, word ptr [eax + 0x620]
00483976 mov      ecx, dword ptr [0x638ba8]
0048397c mov      word ptr [ecx + 0x1a], ax
00483980 mov      ax, word ptr [0x66e508]
00483986 and      eax, 0xff7f
0048398b mov      word ptr [0x66e508], ax
00483991 call     0x48a030
00483996 call     0x4a1850
0048399b xor      eax, eax
0048399d mov      ax, word ptr [0x66e508]
004839a3 test     ah, 2
004839a6 jne      0x4839bf
004839ac xor      eax, eax
004839ae mov      ax, word ptr [0x66e508]
004839b4 or       eax, 0x200
004839b9 mov      word ptr [0x66e508], ax
004839bf call     0x4875c0
004839c4 jmp      0x4845d1
004839c9 jmp      0x4845d1
004839ce cmp      dword ptr [0x57b2ee], 0
004839d5 je       0x4839e0
004839db jmp      0x4845d1
004839e0 call     0x4a1eb0
004839e5 cmp      dword ptr [ebp - 4], 6
004839e9 jne      0x483a1d
004839ef call     0x4a1d00
004839f4 cmp      dword ptr [0x57b2ee], 0
004839fb je       0x483a1d
00483a01 push     0
00483a03 mov      eax, dword ptr [0x57b2e6]
00483a08 push     eax
00483a09 push     0xf
00483a0b movsx    eax, word ptr [0x645d00]
00483a12 push     eax
00483a13 push     0
00483a15 call     0x532960
00483a1a add      esp, 0x14
00483a1d movsx    eax, word ptr [0x645d00]
00483a24 push     eax
00483a25 call     0x484bc0
00483a2a add      esp, 4
00483a2d mov      eax, dword ptr [0x6e932c]
00483a32 push     eax
00483a33 push     0
00483a35 call     0x4f7d80
00483a3a add      esp, 8
00483a3d push     1
00483a3f push     0xffff
00483a44 call     0x482840
00483a49 add      esp, 8
00483a4c call     0x4a1850
00483a51 push     0x718868
00483a56 call     0x512650
00483a5b add      esp, 4
00483a5e xor      eax, eax
00483a60 mov      ax, word ptr [0x66e508]
00483a66 test     ah, 1
00483a69 jne      0x483a8b
00483a6f xor      eax, eax
00483a71 mov      al, byte ptr [0x66dc37]
00483a76 cmp      eax, 5
00483a79 jne      0x483a8b
00483a7f push     1
00483a81 push     0
00483a83 call     0x494590
00483a88 add      esp, 8
00483a8b jmp      0x4845d1
00483a90 cmp      dword ptr [0x57b2ee], 0
00483a97 je       0x483a9d
00483a9d mov      eax, dword ptr [0x6be730]
00483aa2 mov      ecx, dword ptr [0x717610]
00483aa8 shl      ecx, 6
00483aab sub      eax, dword ptr [ecx + 0x692f74]
00483ab1 add      eax, 2
00483ab4 mov      byte ptr [0x661100], al
00483ab9 xor      eax, eax
00483abb mov      al, byte ptr [0x661100]
00483ac0 cmp      eax, 8
00483ac3 jg       0x483ace
00483ac9 mov      eax, 8
00483ace mov      byte ptr [0x661100], al
00483ad3 push     1
00483ad5 push     0x20
00483ad7 call     0x482840
00483adc add      esp, 8
00483adf cmp      dword ptr [0x57b2ee], 0
00483ae6 je       0x483b5b
00483aec movsx    eax, byte ptr [0x6e8ef0]
00483af3 cmp      eax, 0xa
00483af6 jne      0x483b0f
00483afc mov      eax, dword ptr [0x71508c]
00483b01 and      eax, 4
00483b04 mov      dword ptr [ebp - 0x98], eax
00483b0a jmp      0x483b1d
00483b0f mov      eax, dword ptr [0x690a00]
00483b14 and      eax, 4
00483b17 mov      dword ptr [ebp - 0x98], eax
00483b1d cmp      dword ptr [ebp - 0x98], 0
00483b24 jne      0x483b5b
00483b2a mov      dword ptr [ebp - 0x20], 0
00483b31 mov      dword ptr [ebp - 0x1c], 0x6d
00483b38 xor      eax, eax
00483b3a mov      al, byte ptr [0x661100]
00483b3f mov      dword ptr [ebp - 0x18], eax
00483b42 push     0xc
00483b44 lea      eax, [ebp - 0x20]
00483b47 push     eax
00483b48 push     0
00483b4a push     0xfe
00483b4f push     0
00483b51 push     0x33
00483b53 call     0x506c40
00483b58 add      esp, 0x18
00483b5b jmp      0x4845d1
00483b60 mov      eax, dword ptr [ebp - 4]
00483b63 mov      dword ptr [ebp - 0xd0], eax
00483b69 jmp      0x483c29
00483b6e push     5
00483b70 call     0x4f5890
00483b75 add      esp, 4
00483b78 test     eax, eax
00483b7a je       0x483b8f
00483b80 push     5
00483b82 call     0x4f4b70
00483b87 add      esp, 4
00483b8a jmp      0x483b94
00483b8f call     0x4f7480
00483b94 jmp      0x483c66
00483b99 push     3
00483b9b call     0x4f5890
00483ba0 add      esp, 4
00483ba3 test     eax, eax
00483ba5 je       0x483bba
00483bab push     3
00483bad call     0x4f4b70
00483bb2 add      esp, 4
00483bb5 jmp      0x483bbf
00483bba call     0x4f6880
00483bbf jmp      0x483c66
00483bc4 push     6
00483bc6 call     0x4f5890
00483bcb add      esp, 4
00483bce test     eax, eax
00483bd0 je       0x483be5
00483bd6 push     6
00483bd8 call     0x4f4b70
00483bdd add      esp, 4
00483be0 jmp      0x483bea
00483be5 call     0x4f7650
00483bea jmp      0x483c66
00483bef xor      eax, eax
00483bf1 mov      ax, word ptr [0x66e508]
00483bf7 xor      eax, 0x10
00483bfa mov      word ptr [0x66e508], ax
00483c00 push     1
00483c02 push     0
00483c04 call     0x494590
00483c09 add      esp, 8
00483c0c push     1
00483c0e call     0x4f58c0
00483c13 add      esp, 4
00483c16 push     eax
00483c17 call     0x4f5770
00483c1c add      esp, 4
00483c1f jmp      0x483c66
00483c24 jmp      0x483c66
00483c29 sub      dword ptr [ebp - 0xd0], 0xa
00483c30 cmp      dword ptr [ebp - 0xd0], 6
00483c37 ja       0x483c66
00483c3d mov      eax, dword ptr [ebp - 0xd0]
00483c43 jmp      dword ptr [eax*4 + 0x483c4a]
00483c4a outsb    dx, byte ptr [esi]
00483c4b cmp      ecx, dword ptr [eax]
00483c4e cdq      
00483c4f cmp      ecx, dword ptr [eax]
00483c52 les      edi, ptr [ebx]
00483c54 dec      eax
00483c55 add      byte ptr [esi + 0x3c], ah
00483c58 dec      eax
00483c59 add      byte ptr [esi + 0x3c], ah
00483c5c dec      eax
00483c5d add      byte ptr [esi + 0x3c], ah
00483c60 dec      eax
00483c61 add      bh, ch
00483c63 cmp      ecx, dword ptr [eax]
00483c66 push     0
00483c68 call     0x4f86d0
00483c6d add      esp, 4
00483c70 push     1
00483c72 push     0
00483c74 call     0x4823f0
00483c79 add      esp, 8
00483c7c push     1
00483c7e push     2
00483c80 call     0x482840
00483c85 add      esp, 8
00483c88 call     0x4f8830
00483c8d jmp      0x4845d1
00483c92 call     0x524740
00483c97 jmp      0x4845d1
00483c9c call     0x4a83c0
00483ca1 jmp      0x4845d1
00483ca6 xor      eax, eax
00483ca8 mov      ax, word ptr [0x66e508]
00483cae test     ah, 1
00483cb1 je       0x483ce4
00483cb7 call     0x487760
00483cbc mov      dword ptr [0x66d3b8], 1
00483cc6 mov      dword ptr [0x638cf4], 0
00483cd0 call     0x4b3930
00483cd5 mov      dword ptr [0x61b23c], 1
00483cdf jmp      0x483d1c
00483ce4 call     0x4875c0
00483ce9 movsx    eax, byte ptr [0x5caf64]
00483cf0 cmp      eax, 1
00483cf3 jne      0x483d1c
00483cf9 mov      dword ptr [0x61b23c], 0
00483d03 mov      dword ptr [0x61b258], 0
00483d0d mov      dword ptr [0x5caf60], 0
00483d17 call     0x4b3970
00483d1c push     1
00483d1e push     0
00483d20 call     0x4823f0
00483d25 add      esp, 8
00483d28 jmp      0x4845d1
00483d2d xor      eax, eax
00483d2f mov      al, byte ptr [0x661100]
00483d34 sub      eax, 3
00483d37 cmp      eax, 5
00483d3a jg       0x483d45
00483d40 mov      eax, 5
00483d45 mov      byte ptr [0x661100], al
00483d4a push     1
00483d4c push     0x20
00483d4e call     0x482840
00483d53 add      esp, 8
00483d56 jmp      0x4845d1
00483d5b call     0x487760
00483d60 push     0xff
00483d65 push     0x6e8a00
00483d6a push     0x1bf0
00483d6f mov      eax, dword ptr [0x6f7348]
00483d74 push     eax
00483d75 call     dword ptr [0x7208a0]
00483d7b mov      dword ptr [ebp - 0x9c], 0x6e8a00
00483d85 push     0xff
00483d8a push     0x6dace0
00483d8f push     0x1bef
00483d94 mov      eax, dword ptr [0x6f7348]
00483d99 push     eax
00483d9a call     dword ptr [0x7208a0]
00483da0 mov      dword ptr [ebp - 0xa0], 0x6dace0
00483daa push     1
00483dac mov      eax, dword ptr [ebp - 0x9c]
00483db2 push     eax
00483db3 mov      eax, dword ptr [ebp - 0xa0]
00483db9 push     eax
00483dba mov      eax, dword ptr [0x6e932c]
00483dbf push     eax
00483dc0 call     0x44d760
00483dc5 add      esp, 0x10
00483dc8 cmp      eax, 1
00483dcb jne      0x483e43
00483dd1 call     0x4f4b30
00483dd6 xor      eax, eax
00483dd8 mov      al, byte ptr [0x66dc37]
00483ddd cmp      eax, 2
00483de0 jne      0x483df5
00483de6 call     0x50c600
00483deb jmp      0x484bb5
00483df0 jmp      0x483e05
00483df5 xor      eax, eax
00483df7 mov      al, byte ptr [0x66dc37]
00483dfc cmp      eax, 5
00483dff jne      0x483e05
00483e05 xor      eax, eax
00483e07 mov      al, byte ptr [0x66dc37]
00483e0c cmp      eax, 5
00483e0f jge      0x483e25
00483e15 xor      eax, eax
00483e17 mov      ax, word ptr [0x66e508]
00483e1d test     al, 8
00483e1f je       0x483e2f
00483e25 call     0x50bf00
00483e2a jmp      0x483e3e
