// ===== FUN_004243c0 @ 004243c0 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

bool __fastcall FUN_004243c0(int param_1)

{
  int iVar1;
  HANDLE pvVar2;
  undefined4 *puVar3;
  bool bVar4;
  _SECURITY_ATTRIBUTES local_20;
  undefined4 local_14;
  
  local_14 = DAT_004d2340 ^ (int)register0x00000010 - 4U;
  local_20.nLength = 0;
  local_20.lpSecurityDescriptor = (LPVOID)0x0;
  local_20.bInheritHandle = 0;
  iVar1 = ConvertStringSecurityDescriptorToSecurityDescriptorW
                    (L"D:(A;OICI;GA;;;BG)(A;OICI;GA;;;AN)(A;OICI;GRGWGX;;;AU)(A;OICI;GA;;;BA)",1,
                     &local_20.lpSecurityDescriptor,0);
  if (iVar1 == 0) {
    bVar4 = false;
    goto LAB_004244dd;
  }
  pvVar2 = CreateFileMappingW((HANDLE)0xffffffff,&local_20,4,0,0x6000000,
                              L"Global\\EasyAntiCheat_EOSBin");
  *(HANDLE *)(param_1 + 4) = pvVar2;
  if (pvVar2 == (HANDLE)0x0) {
LAB_004244ce:
    bVar4 = false;
  }
  else {
    puVar3 = MapViewOfFile(pvVar2,DAT_004b1914,0,0,0);
    *(undefined4 **)(param_1 + 8) = puVar3;
    if (puVar3 == (undefined4 *)0x0) goto LAB_004244ce;
    *puVar3 = 1;
    *(undefined4 *)(*(int *)(param_1 + 8) + 4) = 0x6000000;
    *(undefined4 *)(*(int *)(param_1 + 8) + 0x10) = 0;
    *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0;
    iVar1 = *(int *)(param_1 + 8);
    *(undefined4 *)(iVar1 + 0xc) = 0x10005;
    *(undefined4 *)(iVar1 + 8) = 0x90000;
    *(undefined4 *)(*(int *)(param_1 + 8) + 0x18) = 0;
    pvVar2 = CreateEventW(&local_20,1,0,L"Global\\EasyAntiCheat_EOSEventModule");
    *(HANDLE *)(param_1 + 0x10) = pvVar2;
    if (pvVar2 == (HANDLE)0x0) goto LAB_004244ce;
    pvVar2 = CreateEventW(&local_20,1,0,L"Global\\EasyAntiCheat_EOSEventDriver");
    *(HANDLE *)(param_1 + 0x14) = pvVar2;
    if (pvVar2 == (HANDLE)0x0) goto LAB_004244ce;
    pvVar2 = CreateEventW(&local_20,1,0,L"Global\\EasyAntiCheat_EOSEventGame");
    *(HANDLE *)(param_1 + 0x18) = pvVar2;
    bVar4 = pvVar2 != (HANDLE)0x0;
  }
  LocalFree(local_20.lpSecurityDescriptor);
LAB_004244dd:
  if (DAT_004d2340 != (local_14 ^ (int)register0x00000010 - 4U)) {
  }
  return bVar4;
}



// ===== FUN_00424520 @ 00424520 =====

void __fastcall FUN_00424520(undefined4 *param_1)

{
  bool bVar1;
  DWORD DVar2;
  undefined4 uVar3;
  int iVar4;
  uint ****ppppuVar5;
  uint uVar6;
  uint ****local_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 local_3c;
  uint local_38;
  HANDLE local_34;
  undefined4 local_30;
  undefined4 local_2c;
  HANDLE local_28;
  undefined4 *local_24;
  undefined1 *local_20;
  void *local_1c;
  code *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_4c;
  local_14 = 0xffffffff;
  local_18 = FUN_0042a130;
  local_1c = ExceptionList;
  local_4c = (uint ****)0x0;
  uStack_48 = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  local_3c = 0;
  local_38 = 7;
  local_34 = (HANDLE)param_1[3];
  local_30 = *param_1;
  local_2c = param_1[4];
  local_28 = (HANDLE)0x0;
  ExceptionList = &local_1c;
  local_24 = param_1;
  while( true ) {
    bVar1 = false;
    while( true ) {
      if ((bVar1) || ((HANDLE)0x31 < local_28)) {
        if (!bVar1) goto LAB_0042466e;
        local_2c = local_24[6];
        uVar6 = 0xffffffff;
        goto LAB_004245f0;
      }
      DVar2 = WaitForMultipleObjects(3,&local_34,0,0xffffffff);
      if (DVar2 != 2) break;
      local_14 = 0;
      uVar3 = FUN_004246f0(local_24,&local_4c);
      bVar1 = true;
      if ((char)uVar3 == '\0') goto LAB_0042466e;
    }
    if (DVar2 < 2) break;
    Sleep(100);
    local_28 = (HANDLE)((int)local_28 + 1);
  }
LAB_0042466e:
  if (7 < local_38) {
    ppppuVar5 = local_4c;
    if ((0xfff < local_38 * 2 + 2) &&
       (ppppuVar5 = (uint ****)local_4c[-1], 0x1f < (uint)((int)local_4c + (-4 - (int)ppppuVar5))))
    {
                    /* WARNING: Subroutine does not return */
      __invoke_watson((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0);
    }
    FUN_0044c724(ppppuVar5);
  }
  ExceptionList = local_1c;
  return;
LAB_004245f0:
  DVar2 = WaitForMultipleObjects(3,&local_34,0,0xffffffff);
  if (DVar2 < 2) goto LAB_0042466e;
  if (DVar2 == 2) {
    if ((*(DWORD *)(local_24[2] + 0x10) != 0) &&
       (local_28 = OpenProcess(0x101000,0,*(DWORD *)(local_24[2] + 0x10)), local_28 != (HANDLE)0x0))
    {
      local_14 = 0;
      iVar4 = FUN_004250a0();
      if (iVar4 == 2) {
        FUN_00413e20(0x4253c0,0,(undefined4 *)0x0);
      }
      FUN_004253e0((HANDLE)local_24[3],local_28);
    }
    goto LAB_0042466e;
  }
  Sleep(100);
  uVar6 = uVar6 + 1;
  if (0x30 < uVar6) goto LAB_0042466e;
  goto LAB_004245f0;
}



// ===== FUN_004246f0 @ 004246f0 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_004246f0(void *this,uint *****param_1)

{
  char *pcVar1;
  uint ****ppppuVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  undefined4 uVar6;
  HANDLE hFile;
  DWORD DVar7;
  BOOL BVar8;
  undefined1 (*pauVar9) [32];
  HANDLE pvVar10;
  uint *****pppppuVar11;
  int iVar12;
  SC_HANDLE pSVar13;
  int iVar14;
  uint ****ppppuVar15;
  undefined4 ****ppppuVar16;
  LPVOID pvVar17;
  char cVar18;
  char cVar19;
  uint uVar20;
  uint *******pppppppuVar21;
  undefined3 uVar22;
  DWORD local_c8;
  LPVOID local_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 local_b4;
  uint local_b0;
  uint local_ac;
  uint *******local_a8;
  uint ****ppppuStack_a4;
  uint ****ppppuStack_a0;
  uint ****ppppuStack_9c;
  undefined8 local_98;
  undefined4 ****local_58 [4];
  uint local_48;
  uint local_44;
  undefined1 (*local_40) [32];
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 local_30;
  uint local_2c;
  void *local_28;
  HANDLE local_24;
  undefined1 *local_20;
  void *local_1c;
  code *local_18;
  undefined4 local_14;
  
  local_20 = (undefined1 *)&local_c8;
  local_18 = FUN_0042a140;
  local_1c = ExceptionList;
  local_40 = (undefined1 (*) [32])0x0;
  uStack_3c = 0;
  uStack_38 = 0;
  uStack_34 = 0;
  local_30 = 0;
  local_2c = 7;
  local_c4 = (LPVOID)0x0;
  uStack_c0 = 0;
  uStack_bc = 0;
  uStack_b8 = 0;
  local_b4 = 0;
  local_b0 = 7;
  local_24 = *(HANDLE *)(*(int *)((int)this + 8) + 0x18);
  ExceptionList = &local_1c;
  param_1[4] = (uint ****)0x0;
  pppppuVar11 = param_1;
  if ((uint ****)0x7 < param_1[5]) {
    pppppuVar11 = (uint *****)*param_1;
  }
  *(undefined2 *)pppppuVar11 = 0;
  local_98 = 0;
  local_a8 = (uint *******)0x0;
  ppppuStack_a4 = (uint ****)0x0;
  ppppuStack_a0 = (uint ****)0x0;
  ppppuStack_9c = (uint ****)0x0;
  local_14 = 0;
  local_28 = this;
  FUN_00405940(&local_a8,(uint *)L"EasyAntiCheat_EOSSys",0x14);
  local_14 = 5;
  FUN_00430f00((LPCWSTR)&local_a8,&local_c4);
  if (7 < local_98._4_4_) {
    pppppppuVar21 = local_a8;
    if ((0xfff < local_98._4_4_ * 2 + 2) &&
       (pppppppuVar21 = (uint *******)local_a8[-1],
       0x1f < (uint)((int)local_a8 + (-4 - (int)pppppppuVar21)))) goto LAB_00424fc7;
    FUN_0044c724(pppppppuVar21);
  }
  local_98 = 0;
  local_a8 = (uint *******)0x0;
  ppppuStack_a4 = (uint ****)0x0;
  ppppuStack_a0 = (uint ****)0x0;
  ppppuStack_9c = (uint ****)0x0;
  local_14 = 0;
  FUN_00405940(&local_a8,(uint *)L"EasyAntiCheat_EOSSys",0x14);
  local_14 = 4;
  pppppppuVar21 = (uint *******)0x1d4c;
  uVar6 = FUN_00430bc0((LPCWSTR)&local_a8,0x1d4c,0);
  if (7 < local_98._4_4_) {
    pppppppuVar21 = local_a8;
    if ((0xfff < local_98._4_4_ * 2 + 2) &&
       (pppppppuVar21 = (uint *******)local_a8[-1],
       0x1f < (uint)((int)local_a8 + (-4 - (int)pppppppuVar21)))) goto LAB_00424fc7;
    FUN_0044c724(pppppppuVar21);
  }
  uVar22 = (undefined3)((uint)pppppppuVar21 >> 8);
  if ((char)uVar6 == '\0') {
    if (param_1[5] < (uint ****)0x12) {
      local_14 = 0;
      FUN_0040b4b0(param_1,0x12,CONCAT31(uVar22,local_a8._0_1_),(uint *)L"EAC unload timeout");
    }
    else {
      ppppuVar2 = *param_1;
      param_1[4] = (uint ****)0x12;
      uVar4 = u_EAC_unload_timeout_004bd1bc._28_4_;
      uVar3 = u_EAC_unload_timeout_004bd1bc._24_4_;
      uVar6 = u_EAC_unload_timeout_004bd1bc._20_4_;
      ppppuVar2[4] = (uint ***)u_EAC_unload_timeout_004bd1bc._16_4_;
      ppppuVar2[5] = (uint ***)uVar6;
      ppppuVar2[6] = (uint ***)uVar3;
      ppppuVar2[7] = (uint ***)uVar4;
      uVar4 = u_EAC_unload_timeout_004bd1bc._12_4_;
      uVar3 = u_EAC_unload_timeout_004bd1bc._8_4_;
      uVar6 = u_EAC_unload_timeout_004bd1bc._4_4_;
      *ppppuVar2 = (uint ***)u_EAC_unload_timeout_004bd1bc._0_4_;
      ppppuVar2[1] = (uint ***)uVar6;
      ppppuVar2[2] = (uint ***)uVar3;
      ppppuVar2[3] = (uint ***)uVar4;
      ppppuVar2[8] = (uint ***)0x740075;
      *(wchar_t *)(ppppuVar2 + 9) = L'\0';
    }
LAB_00424e1f:
    local_14 = 0;
    FUN_004287e0(&local_a8);
    pppppuVar11 = param_1 + 4;
    if ((uint ****)0x7 < param_1[5]) {
      param_1 = (uint *****)*param_1;
    }
    local_14 = 3;
    FUN_00429b50(&local_a8,(uint *)local_58,(uint ***)param_1,
                 (uint ***)((int)param_1 + (int)*pppppuVar11 * 2));
    FUN_00428a20(&local_a8);
    if (0x1ff < local_48) {
      local_48 = 0x1ff;
      ppppuVar16 = local_58;
      if (0xf < local_44) {
        ppppuVar16 = local_58[0];
      }
      *(undefined1 *)((int)ppppuVar16 + 0x1ff) = 0;
    }
    ppppuVar16 = local_58;
    if (0xf < local_44) {
      ppppuVar16 = local_58[0];
    }
    FUN_0049be60((char *)(*(int *)((int)local_28 + 8) + 0x1c),0x200,(int)ppppuVar16);
    if (0xf < local_44) {
      ppppuVar16 = local_58[0];
      if ((0xfff < local_44 + 1) &&
         (ppppuVar16 = (undefined4 ****)local_58[0][-1],
         0x1f < (uint)((int)local_58[0] + (-4 - (int)ppppuVar16)))) goto LAB_00424fc7;
      FUN_0044c724(ppppuVar16);
    }
    uVar20 = 0;
  }
  else {
    if ((local_24 == (HANDLE)0x0) ||
       (iVar12 = *(int *)((int)local_28 + 8), 0x5ffffe4 < *(uint *)(iVar12 + 0x18))) {
      if (param_1[5] < (uint ****)0x14) {
        local_14 = 0;
        FUN_0040b4b0(param_1,0x14,CONCAT31(uVar22,local_a8._0_1_),(uint *)L"Invalid binary size.");
      }
      else {
        ppppuVar2 = *param_1;
        param_1[4] = (uint ****)0x14;
        *(undefined8 *)(ppppuVar2 + 8) = u_Invalid_binary_size__004beb0c._32_8_;
        uVar4 = u_Invalid_binary_size__004beb0c._28_4_;
        uVar3 = u_Invalid_binary_size__004beb0c._24_4_;
        uVar6 = u_Invalid_binary_size__004beb0c._20_4_;
        ppppuVar2[4] = (uint ***)u_Invalid_binary_size__004beb0c._16_4_;
        ppppuVar2[5] = (uint ***)uVar6;
        ppppuVar2[6] = (uint ***)uVar3;
        ppppuVar2[7] = (uint ***)uVar4;
        uVar4 = u_Invalid_binary_size__004beb0c._12_4_;
        uVar3 = u_Invalid_binary_size__004beb0c._8_4_;
        uVar6 = u_Invalid_binary_size__004beb0c._4_4_;
        *ppppuVar2 = (uint ***)u_Invalid_binary_size__004beb0c._0_4_;
        ppppuVar2[1] = (uint ***)uVar6;
        ppppuVar2[2] = (uint ***)uVar3;
        ppppuVar2[3] = (uint ***)uVar4;
        *(wchar_t *)(ppppuVar2 + 10) = L'\0';
      }
      goto LAB_00424e1f;
    }
    if (local_24 != (HANDLE)0x1) {
      *(char *)(iVar12 + 0x1b + (int)local_24) =
           (char)local_24 * -3 + *(char *)(iVar12 + 0x1b + (int)local_24) + '\x03';
      iVar14 = (int)local_24 - 2;
      if (iVar14 != 0) {
        if (((uint)local_24 & 1) != 0) {
          pcVar1 = (char *)(iVar12 + 0x1a + (int)local_24);
          *pcVar1 = *pcVar1 + ((char)iVar14 * -3 - *(char *)(iVar12 + 0x1b + (int)local_24));
          iVar14 = (int)local_24 - 3;
        }
        if (local_24 != (HANDLE)0x3) {
          uVar20 = iVar14 * -3;
          do {
            cVar18 = (char)uVar20;
            cVar19 = (*(char *)(iVar12 + 0x1c + iVar14) - *(char *)(iVar12 + 0x1d + iVar14)) +
                     cVar18;
            *(char *)(iVar12 + 0x1c + iVar14) = cVar19;
            *(char *)(iVar12 + 0x1b + iVar14) =
                 (cVar18 - cVar19) + *(char *)(iVar12 + 0x1b + iVar14) + '\x03';
            uVar20 = (uint)(byte)(cVar18 + 6);
            iVar14 = iVar14 + -2;
          } while (iVar14 != 0);
        }
      }
      *(char *)(iVar12 + 0x1c) = *(char *)(iVar12 + 0x1c) - *(char *)(iVar12 + 0x1d);
    }
    local_14 = 0;
    bVar5 = FUN_00431a30(1,'\x01',(LPCWSTR)&local_40);
    if (!bVar5) {
      DVar7 = GetLastError();
      FUN_0042a590((uint *)&local_a8,L"GetServicePath failed with %i.",DVar7);
      if ((uint ********)param_1 != &local_a8) {
        if ((uint ****)0x7 < param_1[5]) {
          ppppuVar2 = *param_1;
          ppppuVar15 = ppppuVar2;
          if ((0xfff < (int)param_1[5] * 2 + 2U) &&
             (ppppuVar15 = (uint ****)ppppuVar2[-1],
             0x1f < (uint)((int)ppppuVar2 + (-4 - (int)ppppuVar15)))) goto LAB_00424fc7;
          FUN_0044c724(ppppuVar15);
        }
        *(undefined8 *)(param_1 + 4) = local_98;
        *param_1 = (uint ****)local_a8;
        param_1[1] = ppppuStack_a4;
        param_1[2] = ppppuStack_a0;
        param_1[3] = ppppuStack_9c;
        goto LAB_00424e1f;
      }
LAB_00424ddb:
      if (7 < local_98._4_4_) {
        pppppppuVar21 = local_a8;
        if ((0xfff < local_98._4_4_ * 2 + 2) &&
           (pppppppuVar21 = (uint *******)local_a8[-1],
           0x1f < (uint)((int)local_a8 + (-4 - (int)pppppppuVar21)))) goto LAB_00424fc7;
        FUN_0044c724(pppppppuVar21);
      }
      goto LAB_00424e1f;
    }
    pauVar9 = (undefined1 (*) [32])&local_40;
    if (7 < local_2c) {
      pauVar9 = local_40;
    }
    SetFileAttributesW((LPCWSTR)pauVar9,0x80);
    pvVar10 = local_24;
    pauVar9 = (undefined1 (*) [32])&local_40;
    if (7 < local_2c) {
      pauVar9 = local_40;
    }
    hFile = CreateFileW((LPCWSTR)pauVar9,_DAT_004b1920,_UNK_004b1924,_UNK_004b1928,_UNK_004b192c,
                        0x80,(HANDLE)0x0);
    DVar7 = GetLastError();
    if (DVar7 == 0x20 && hFile == (HANDLE)0xffffffff) {
      Sleep(5000);
      if (local_2c < 8) {
        pauVar9 = (undefined1 (*) [32])&local_40;
      }
      else {
        pauVar9 = local_40;
      }
      hFile = CreateFileW((LPCWSTR)pauVar9,_DAT_004b1920,_UNK_004b1924,_UNK_004b1928,_UNK_004b192c,
                          0x80,(HANDLE)0x0);
      DVar7 = GetLastError();
      if (DVar7 != 0x20 || hFile != (HANDLE)0xffffffff) goto LAB_00424bd6;
      Sleep(5000);
      if (local_2c < 8) {
        pauVar9 = (undefined1 (*) [32])&local_40;
      }
      else {
        pauVar9 = local_40;
      }
      hFile = CreateFileW((LPCWSTR)pauVar9,_DAT_004b1920,_UNK_004b1924,_UNK_004b1928,_UNK_004b192c,
                          0x80,(HANDLE)0x0);
      DVar7 = GetLastError();
      if (DVar7 != 0x20 || hFile != (HANDLE)0xffffffff) goto LAB_00424bd6;
LAB_00424d27:
      local_98 = 0x700000000;
      ppppuStack_9c = (uint ****)0x0;
      ppppuStack_a0 = (uint ****)0x0;
      ppppuStack_a4 = (uint ****)0x0;
      local_a8 = (uint *******)0x0;
      if (local_2c < 8) {
        pauVar9 = (undefined1 (*) [32])&local_40;
      }
      else {
        pauVar9 = local_40;
      }
      local_14 = 1;
      FUN_0040f110(local_58,pauVar9);
      local_14 = 2;
      uVar20 = FUN_00431f50(local_58,(uint *)&local_a8,&local_ac);
      FUN_00404960((int *)local_58);
      DVar7 = 0x20;
      if ((char)uVar20 == '\0') {
LAB_00424daf:
        local_14 = 1;
        FUN_0042a590((uint *)local_58,L"CreateFile failed with %i.",DVar7);
      }
      else {
        pppppppuVar21 = (uint *******)&local_a8;
        if (7 < local_98._4_4_) {
          pppppppuVar21 = local_a8;
        }
        local_14 = 1;
        FUN_0042a590((uint *)local_58,L"\'%s\' (pid: %i) is preventing EAC from starting",
                     (int)pppppppuVar21);
      }
      FUN_0041dfc0(param_1,(int *)local_58);
      FUN_00404960((int *)local_58);
      goto LAB_00424ddb;
    }
LAB_00424bd6:
    if (hFile == (HANDLE)0xffffffff) {
      local_a8 = (uint *******)0x0;
      ppppuStack_a4 = (uint ****)0x0;
      ppppuStack_a0 = (uint ****)0x0;
      ppppuStack_9c = (uint ****)0x0;
      local_98 = 0x700000000;
      if (DVar7 == 0x20) goto LAB_00424d27;
      goto LAB_00424daf;
    }
    BVar8 = WriteFile(hFile,(LPCVOID)(*(int *)((int)local_28 + 8) + 0x1c),(DWORD)pvVar10,&local_c8,
                      (LPOVERLAPPED)0x0);
    DVar7 = GetLastError();
    CloseHandle(hFile);
    if (BVar8 == 0) {
      FUN_0042a590((uint *)&local_a8,L"WriteFile failed with %i.",DVar7);
LAB_00424cee:
      FUN_0041dfc0(param_1,(int *)&local_a8);
      FUN_00404960((int *)&local_a8);
      goto LAB_00424e1f;
    }
    if (local_2c < 8) {
      pauVar9 = (undefined1 (*) [32])&local_40;
    }
    else {
      pauVar9 = local_40;
    }
    pvVar10 = CreateFileW((LPCWSTR)pauVar9,_DAT_004b1930,_UNK_004b1934,_UNK_004b1938,_UNK_004b193c,
                          0x80,(HANDLE)0x0);
    if (pvVar10 == (HANDLE)0xffffffff) {
      DVar7 = GetLastError();
      FUN_0042a590((uint *)&local_a8,L"CreateFile for read failed with %i.",DVar7);
      goto LAB_00424cee;
    }
    param_1[4] = (uint ****)0x0;
    pppppuVar11 = param_1;
    if ((uint ****)0x7 < param_1[5]) {
      pppppuVar11 = (uint *****)*param_1;
    }
    *(undefined2 *)pppppuVar11 = 0;
    local_24 = pvVar10;
    iVar12 = FUN_00423aa0((void *)((int)local_28 + 0x20),(uint *)&local_40,5000,(uint *)param_1);
    if (iVar12 != 0) {
      CloseHandle(local_24);
      goto LAB_00424e1f;
    }
    pSVar13 = FUN_004284d0((LPCWSTR)&local_40,param_1);
    *(SC_HANDLE *)((int)local_28 + 0x1c) = pSVar13;
    CloseHandle(local_24);
    uVar20 = CONCAT31((int3)((uint)BVar8 >> 8),1);
    if (pSVar13 == (SC_HANDLE)0x0) goto LAB_00424e1f;
  }
  *(uint *)(*(int *)((int)local_28 + 8) + 0x14) = uVar20 & 0xff;
  SetEvent(*(HANDLE *)((int)local_28 + 0x14));
  if (7 < local_b0) {
    pvVar17 = local_c4;
    if ((0xfff < local_b0 * 2 + 2) &&
       (pvVar17 = *(LPVOID *)((int)local_c4 + -4),
       0x1f < (uint)((int)local_c4 + (-4 - (int)pvVar17)))) goto LAB_00424fc7;
    FUN_0044c724(pvVar17);
  }
  if (7 < local_2c) {
    pauVar9 = local_40;
    if ((0xfff < local_2c * 2 + 2) &&
       (pauVar9 = *(undefined1 (**) [32])((int)local_40[-1] + 0x1c),
       0x1f < (uint)((int)local_40 + (-4 - (int)pauVar9)))) {
LAB_00424fc7:
                    /* WARNING: Subroutine does not return */
      __invoke_watson((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0);
    }
    FUN_0044c724(pauVar9);
  }
  ExceptionList = local_1c;
  return uVar20;
}



// ===== FUN_00424350 @ 00424350 =====

bool __thiscall FUN_00424350(void *this,DWORD param_1)

{
  bool bVar1;
  HANDLE pvVar2;
  
  FUN_00413e20(0x423fd0,0,(undefined4 *)0x0);
  if (param_1 != 0) {
    pvVar2 = OpenProcess(0x100000,0,param_1);
    *(HANDLE *)this = pvVar2;
    if (pvVar2 != (HANDLE)0x0) {
      pvVar2 = CreateEventW((LPSECURITY_ATTRIBUTES)DAT_004b0d40,DAT_004b0d40._4_4_,0,(LPCWSTR)0x0);
      *(HANDLE *)((int)this + 0xc) = pvVar2;
      if (pvVar2 != (HANDLE)0x0) {
        bVar1 = FUN_004243c0((int)this);
        return bVar1;
      }
    }
  }
  return false;
}



// ===== FUN_0042b650 @ 0042b650 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0042b650(int param_1,int param_2)

{
  ushort *puVar1;
  undefined1 (*pauVar2) [32];
  bool bVar3;
  uint uVar4;
  int iVar5;
  DWORD DVar6;
  LPVOID pvVar7;
  LPCWSTR ******pppppppWVar8;
  undefined1 local_25c [520];
  LPVOID local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined8 local_44;
  LPVOID local_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined8 local_2c;
  int local_24;
  undefined1 *local_20;
  void *local_1c;
  code *local_18;
  undefined4 local_14;
  
  local_20 = local_25c;
  local_14 = 0xffffffff;
  local_18 = FUN_0042c6c0;
  local_1c = ExceptionList;
  ExceptionList = &local_1c;
  DAT_004d4660 = RegisterServiceCtrlHandlerExW(L"EasyAntiCheat_EOS",FUN_0042c430,(LPVOID)0x0);
  if (DAT_004d4660 == (SERVICE_STATUS_HANDLE)0x0) {
    ExceptionList = local_1c;
    return;
  }
  _DAT_004d4680 = (LPCWSTR ******)0x0;
  _DAT_004d4688 = 5000;
  _DAT_004d4670 = (undefined4)DAT_004b1a40;
  _DAT_004d4674 = DAT_004b1a40._4_4_;
  _DAT_004d4678 = 0;
  _DAT_004d467c = (LPCWSTR ******)0x0;
  _DAT_004d4684 = DAT_004d2290;
  DAT_004d2290 = DAT_004d2290 + 1;
  SetServiceStatus(DAT_004d4660,(LPSERVICE_STATUS)&DAT_004d4670);
  pppppppWVar8 = (LPCWSTR ******)0x57;
  if (param_1 == 3) {
    puVar1 = *(ushort **)(param_2 + 4);
    iVar5 = FUN_0049d390(puVar1,(ushort *)L"u");
    if ((iVar5 == 0) || (iVar5 = FUN_0049d390(puVar1,(ushort *)&DAT_004bdcc8), iVar5 == 0)) {
      iVar5 = FUN_0049d390(puVar1,(ushort *)&DAT_004bdcc8);
      _memset((undefined1 (*) [32])local_25c,0,0x208);
      DVar6 = GetModuleFileNameW((HMODULE)0x0,(LPWSTR)local_25c,0x104);
      if ((DVar6 == 0) || (DVar6 = GetLastError(), DVar6 != 0)) {
        pppppppWVar8 = (LPCWSTR ******)GetLastError();
      }
      else {
        local_44 = 0;
        local_54 = (LPVOID)0x0;
        uStack_50 = 0;
        uStack_4c = 0;
        uStack_48 = 0;
        local_24 = iVar5;
        uVar4 = FUN_0049d3e0((undefined1 (*) [32])local_25c);
        FUN_00405940(&local_54,(uint *)local_25c,uVar4);
        pauVar2 = *(undefined1 (**) [32])(param_2 + 8);
        local_2c = 0;
        local_3c = (LPVOID)0x0;
        uStack_38 = 0;
        uStack_34 = 0;
        uStack_30 = 0;
        uVar4 = FUN_0049d3e0(pauVar2);
        local_14 = 0;
        FUN_00405940(&local_3c,(uint *)pauVar2,uVar4);
        local_14 = 1;
        pppppppWVar8 = FUN_0042a710((LPCWSTR)&local_3c,(undefined1 (*) [32])&local_54,local_24 == 0)
        ;
        if (7 < local_2c._4_4_) {
          if (local_2c._4_4_ * 2 + 2 < 0x1000) {
            pvVar7 = local_3c;
          }
          else {
            if (0x1f < (uint)((int)local_3c + (-4 - (int)*(LPVOID *)((int)local_3c + -4))))
            goto LAB_0042b988;
            pvVar7 = *(LPVOID *)((int)local_3c + -4);
          }
          FUN_0044c724(pvVar7);
        }
        if (7 < local_44._4_4_) {
          if (local_44._4_4_ * 2 + 2 < 0x1000) {
            pvVar7 = local_54;
          }
          else {
            if (0x1f < (uint)((int)local_54 + (-4 - (int)*(LPVOID *)((int)local_54 + -4)))) {
LAB_0042b988:
                    /* WARNING: Subroutine does not return */
              __invoke_watson((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0);
            }
            pvVar7 = *(LPVOID *)((int)local_54 + -4);
          }
          FUN_0044c724(pvVar7);
        }
      }
      _DAT_004d467c = pppppppWVar8;
      if (((uint)pppppppWVar8 & 0x20000000) != 0) {
        _DAT_004d467c = (LPCWSTR ******)0x42a;
        _DAT_004d4680 = pppppppWVar8;
      }
      goto LAB_0042b826;
    }
  }
  else if (param_1 == 2) {
    uVar4 = FUN_004985b2(*(wchar_t **)(param_2 + 4));
    pppppppWVar8 = (LPCWSTR ******)0x0;
    if (uVar4 != 0) {
      bVar3 = FUN_00424350(&DAT_004d45e0,uVar4);
      if (bVar3) {
        _DAT_004d4674 = 4;
        _DAT_004d467c = (LPCWSTR ******)0x0;
        _DAT_004d4688 = 0;
        _DAT_004d4678 = 1;
        _DAT_004d4684 = 0;
        SetServiceStatus(DAT_004d4660,(LPSERVICE_STATUS)&DAT_004d4670);
        FUN_00425570();
        FUN_00424520((undefined4 *)&DAT_004d45e0);
      }
      else {
        _DAT_004d4680 = (LPCWSTR ******)0xeeac9001;
        pppppppWVar8 = (LPCWSTR ******)0x42a;
      }
    }
  }
  _DAT_004d467c = pppppppWVar8;
LAB_0042b826:
  _DAT_004d4674 = 1;
  _DAT_004d4688 = 0;
  _DAT_004d4678 = 1;
  _DAT_004d4684 = 0;
  SetServiceStatus(DAT_004d4660,(LPSERVICE_STATUS)&DAT_004d4670);
  ExceptionList = local_1c;
  return;
}



