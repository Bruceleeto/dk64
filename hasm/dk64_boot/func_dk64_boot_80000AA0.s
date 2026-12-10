glabel func_dk64_boot_80000AA0
    /* 16A0 80000AA0 27BDFF80 */  addiu      $sp, $sp, -0x80
    /* 16A4 80000AA4 3C0E8001 */  lui        $t6, %hi(D_dk64_boot_8000ED0C)
    /* 16A8 80000AA8 AFBF002C */  sw         $ra, 0x2C($sp)
    /* 16AC 80000AAC AFB50028 */  sw         $s5, 0x28($sp)
    /* 16B0 80000AB0 AFB40024 */  sw         $s4, 0x24($sp)
    /* 16B4 80000AB4 AFB30020 */  sw         $s3, 0x20($sp)
    /* 16B8 80000AB8 AFB2001C */  sw         $s2, 0x1C($sp)
    /* 16BC 80000ABC AFB10018 */  sw         $s1, 0x18($sp)
    /* 16C0 80000AC0 AFB00014 */  sw         $s0, 0x14($sp)
    /* 16C4 80000AC4 AFA40080 */  sw         $a0, 0x80($sp)
    /* 16C8 80000AC8 25CEED0C */  addiu      $t6, $t6, %lo(D_dk64_boot_8000ED0C)
    /* 16CC 80000ACC 8DC10000 */  lw         $at, 0x0($t6)
    /* 16D0 80000AD0 27B5005C */  addiu      $s5, $sp, 0x5C
    /* 16D4 80000AD4 3C088001 */  lui        $t0, %hi(D_dk64_boot_8000ED14)
    /* 16D8 80000AD8 AEA10000 */  sw         $at, 0x0($s5)
    /* 16DC 80000ADC 8DD90004 */  lw         $t9, 0x4($t6)
    /* 16E0 80000AE0 3C098001 */  lui        $t1, %hi(D_dk64_boot_8000DE88)
    /* 16E4 80000AE4 2529DE88 */  addiu      $t1, $t1, %lo(D_dk64_boot_8000DE88)
    /* 16E8 80000AE8 AEB90004 */  sw         $t9, 0x4($s5)
    /* 16EC 80000AEC 8D08ED14 */  lw         $t0, %lo(D_dk64_boot_8000ED14)($t0)
    /* 16F0 80000AF0 3C0A8028 */  lui        $t2, (0x80280000 >> 16)
    /* 16F4 80000AF4 3C0C8001 */  lui        $t4, %hi(D_dk64_boot_8000ED18)
    /* 16F8 80000AF8 AFA90050 */  sw         $t1, 0x50($sp)
    /* 16FC 80000AFC AFAA004C */  sw         $t2, 0x4C($sp)
    /* 1700 80000B00 258CED18 */  addiu      $t4, $t4, %lo(D_dk64_boot_8000ED18)
    /* 1704 80000B04 AFA80058 */  sw         $t0, 0x58($sp)
    /* 1708 80000B08 8D810000 */  lw         $at, 0x0($t4)
    /* 170C 80000B0C 27AB0040 */  addiu      $t3, $sp, 0x40
    /* 1710 80000B10 8D8F0004 */  lw         $t7, 0x4($t4)
    /* 1714 80000B14 AD610000 */  sw         $at, 0x0($t3)
    /* 1718 80000B18 8D810008 */  lw         $at, 0x8($t4)
    /* 171C 80000B1C 24120001 */  addiu      $s2, $zero, 0x1
    /* 1720 80000B20 27A40050 */  addiu      $a0, $sp, 0x50
    /* 1724 80000B24 27A5004C */  addiu      $a1, $sp, 0x4C
    /* 1728 80000B28 3C068018 */  lui        $a2, (0x80180000 >> 16)
    /* 172C 80000B2C AD6F0004 */  sw         $t7, 0x4($t3)
    /* 1730 80000B30 0C000938 */  jal        func_dk64_boot_800024E0
    /* 1734 80000B34 AD610008 */   sw        $at, 0x8($t3)
    /* 1738 80000B38 3C048012 */  lui        $a0, (0x80125800 >> 16)
    /* 173C 80000B3C 34845800 */  ori        $a0, $a0, (0x80125800 & 0xFFFF)
    /* 1740 80000B40 3C038020 */  lui        $v1, %hi(D_80200000)
    /* 1744 80000B44 3C028010 */  lui        $v0, %hi(D_80100000)
  .Ldk64_boot_80000B48:
    /* 1748 80000B48 A4600000 */  sh         $zero, %lo(D_80200000)($v1)
    /* 174C 80000B4C A4400000 */  sh         $zero, %lo(D_80100000)($v0)
    /* 1750 80000B50 A4600002 */  sh         $zero, %lo(D_80200002)($v1)
    /* 1754 80000B54 A4400002 */  sh         $zero, %lo(D_80100002)($v0)
    /* 1758 80000B58 A4600004 */  sh         $zero, %lo(D_80200004)($v1)
    /* 175C 80000B5C A4400004 */  sh         $zero, %lo(D_80100004)($v0)
    /* 1760 80000B60 A4600006 */  sh         $zero, %lo(D_80200006)($v1)
    /* 1764 80000B64 24420008 */  addiu      $v0, $v0, %lo(D_80100008)
    /* 1768 80000B68 A440FFFE */  sh         $zero, -0x2($v0)
    /* 176C 80000B6C 1444FFF6 */  bne        $v0, $a0, .Ldk64_boot_80000B48
    /* 1770 80000B70 24630008 */   addiu     $v1, $v1, %lo(D_80200008)
    /* 1774 80000B74 3C068010 */  lui        $a2, (0x80109600 >> 16)
    /* 1778 80000B78 34C69600 */  ori        $a2, $a2, (0x80109600 & 0xFFFF)
    /* 177C 80000B7C 00002825 */  or         $a1, $zero, $zero
  .Ldk64_boot_80000B80:
    /* 1780 80000B80 240E003F */  addiu      $t6, $zero, 0x3F
    /* 1784 80000B84 01C5C823 */  subu       $t9, $t6, $a1
    /* 1788 80000B88 001941C0 */  sll        $t0, $t9, 7
    /* 178C 80000B8C 3C018028 */  lui        $at, %hi(D_80280000)
    /* 1790 80000B90 01012021 */  addu       $a0, $t0, $at
    /* 1794 80000B94 00001025 */  or         $v0, $zero, $zero
    /* 1798 80000B98 00C01825 */  or         $v1, $a2, $zero
  .Ldk64_boot_80000B9C:
    /* 179C 80000B9C 00824821 */  addu       $t1, $a0, $v0
    /* 17A0 80000BA0 852A0000 */  lh         $t2, %lo(D_80280000)($t1)
    /* 17A4 80000BA4 24420002 */  addiu      $v0, $v0, 0x2
    /* 17A8 80000BA8 28410080 */  slti       $at, $v0, 0x80
    /* 17AC 80000BAC 24630002 */  addiu      $v1, $v1, 0x2
    /* 17B0 80000BB0 1420FFFA */  bnez       $at, .Ldk64_boot_80000B9C
    /* 17B4 80000BB4 A46A00FE */   sh        $t2, 0xFE($v1)
    /* 17B8 80000BB8 24A50001 */  addiu      $a1, $a1, 0x1
    /* 17BC 80000BBC 28A10040 */  slti       $at, $a1, 0x40
    /* 17C0 80000BC0 1420FFEF */  bnez       $at, .Ldk64_boot_80000B80
    /* 17C4 80000BC4 24C60280 */   addiu     $a2, $a2, 0x280
    /* 17C8 80000BC8 3C050002 */  lui        $a1, (0x25800 >> 16)
    /* 17CC 80000BCC 34A55800 */  ori        $a1, $a1, (0x25800 & 0xFFFF)
    /* 17D0 80000BD0 0C00159C */  jal        osWritebackDCache
    /* 17D4 80000BD4 3C048010 */   lui       $a0, (0x80100000 >> 16)
    /* 17D8 80000BD8 3C138001 */  lui        $s3, %hi(D_dk64_boot_80013A78)
    /* 17DC 80000BDC 26733A78 */  addiu      $s3, $s3, %lo(D_dk64_boot_80013A78)
    /* 17E0 80000BE0 3C058001 */  lui        $a1, %hi(D_dk64_boot_80013A90)
    /* 17E4 80000BE4 24A53A90 */  addiu      $a1, $a1, %lo(D_dk64_boot_80013A90)
    /* 17E8 80000BE8 02602025 */  or         $a0, $s3, $zero
    /* 17EC 80000BEC 0C001254 */  jal        osCreateMesgQueue
    /* 17F0 80000BF0 24060005 */   addiu     $a2, $zero, 0x5
    /* 17F4 80000BF4 02602025 */  or         $a0, $s3, $zero
    /* 17F8 80000BF8 00002825 */  or         $a1, $zero, $zero
    /* 17FC 80000BFC 0C0015BC */  jal        osViSetEvent
    /* 1800 80000C00 24060001 */   addiu     $a2, $zero, 0x1
    /* 1804 80000C04 3C188000 */  lui        $t8, %hi(osTvType)
    /* 1808 80000C08 8F180300 */  lw         $t8, %lo(osTvType)($t8)
    /* 180C 80000C0C 17000003 */  bnez       $t8, .Ldk64_boot_80000C1C
    /* 1810 80000C10 00000000 */   nop
  .Ldk64_boot_80000C14:
    /* 1814 80000C14 1000FFFF */  b          .Ldk64_boot_80000C14
    /* 1818 80000C18 00000000 */   nop
  .Ldk64_boot_80000C1C:
    /* 181C 80000C1C 0C000335 */  jal        func_dk64_boot_80000CD4
    /* 1820 80000C20 00000000 */   nop
    /* 1824 80000C24 0C000363 */  jal        func_dk64_boot_80000D8C
    /* 1828 80000C28 3C048020 */   lui       $a0, (0x80200000 >> 16)
    /* 182C 80000C2C 00126840 */  sll        $t5, $s2, 1
    /* 1830 80000C30 27AB0058 */  addiu      $t3, $sp, 0x58
    /* 1834 80000C34 00008025 */  or         $s0, $zero, $zero
    /* 1838 80000C38 01AB8821 */  addu       $s1, $t5, $t3
    /* 183C 80000C3C 24140001 */  addiu      $s4, $zero, 0x1
  .Ldk64_boot_80000C40:
    /* 1840 80000C40 02602025 */  or         $a0, $s3, $zero
  .Ldk64_boot_80000C44:
    /* 1844 80000C44 00002825 */  or         $a1, $zero, $zero
    /* 1848 80000C48 0C0011B0 */  jal        osRecvMesg
    /* 184C 80000C4C 02803025 */   or        $a2, $s4, $zero
    /* 1850 80000C50 862C0000 */  lh         $t4, 0x0($s1)
    /* 1854 80000C54 26100001 */  addiu      $s0, $s0, 0x1
    /* 1858 80000C58 020C082A */  slt        $at, $s0, $t4
    /* 185C 80000C5C 5420FFF9 */  bnel       $at, $zero, .Ldk64_boot_80000C44
    /* 1860 80000C60 02602025 */   or        $a0, $s3, $zero
    /* 1864 80000C64 00127880 */  sll        $t7, $s2, 2
    /* 1868 80000C68 02AF7021 */  addu       $t6, $s5, $t7
    /* 186C 80000C6C 0C0015D8 */  jal        osViSwapBuffer
    /* 1870 80000C70 8DC40000 */   lw        $a0, 0x0($t6)
    /* 1874 80000C74 0C001200 */  jal        osViBlack
    /* 1878 80000C78 00002025 */   or        $a0, $zero, $zero
    /* 187C 80000C7C 02929023 */  subu       $s2, $s4, $s2
    /* 1880 80000C80 0012CE00 */  sll        $t9, $s2, 24
    /* 1884 80000C84 00199603 */  sra        $s2, $t9, 24
    /* 1888 80000C88 00124840 */  sll        $t1, $s2, 1
    /* 188C 80000C8C 27AA0058 */  addiu      $t2, $sp, 0x58
    /* 1890 80000C90 012A8821 */  addu       $s1, $t1, $t2
    /* 1894 80000C94 1000FFEA */  b          .Ldk64_boot_80000C40
    /* 1898 80000C98 00008025 */   or        $s0, $zero, $zero
    /* 189C 80000C9C 00000000 */  nop
    /* 18A0 80000CA0 00000000 */  nop
    /* 18A4 80000CA4 00000000 */  nop
    /* 18A8 80000CA8 00000000 */  nop
    /* 18AC 80000CAC 00000000 */  nop
    /* 18B0 80000CB0 8FBF002C */  lw         $ra, 0x2C($sp)
    /* 18B4 80000CB4 8FB00014 */  lw         $s0, 0x14($sp)
    /* 18B8 80000CB8 8FB10018 */  lw         $s1, 0x18($sp)
    /* 18BC 80000CBC 8FB2001C */  lw         $s2, 0x1C($sp)
    /* 18C0 80000CC0 8FB30020 */  lw         $s3, 0x20($sp)
    /* 18C4 80000CC4 8FB40024 */  lw         $s4, 0x24($sp)
    /* 18C8 80000CC8 8FB50028 */  lw         $s5, 0x28($sp)
    /* 18CC 80000CCC 03E00008 */  jr         $ra
    /* 18D0 80000CD0 27BD0080 */   addiu     $sp, $sp, 0x80
.size func_dk64_boot_80000AA0, . - func_dk64_boot_80000AA0
