glabel func_dk64_boot_80002790
    /* 3390 80002790 27BDFFA8 */  addiu      $sp, $sp, -0x58
    /* 3394 80002794 FFBF0000 */  sd         $ra, 0x0($sp)
    /* 3398 80002798 FFB00008 */  sd         $s0, 0x8($sp)
    /* 339C 8000279C FFB10010 */  sd         $s1, 0x10($sp)
    /* 33A0 800027A0 FFB20018 */  sd         $s2, 0x18($sp)
    /* 33A4 800027A4 FFB30020 */  sd         $s3, 0x20($sp)
    /* 33A8 800027A8 FFB40028 */  sd         $s4, 0x28($sp)
    /* 33AC 800027AC FFB50030 */  sd         $s5, 0x30($sp)
    /* 33B0 800027B0 FFB60038 */  sd         $s6, 0x38($sp)
    /* 33B4 800027B4 FFB70040 */  sd         $s7, 0x40($sp)
    /* 33B8 800027B8 FFBC0048 */  sd         $gp, 0x48($sp)
    /* 33BC 800027BC FFBE0050 */  sd         $fp, 0x50($sp)
    /* 33C0 800027C0 27BDFFE8 */  addiu      $sp, $sp, -0x18
    /* 33C4 800027C4 FFBF0000 */  sd         $ra, 0x0($sp)
    /* 33C8 800027C8 FFA40008 */  sd         $a0, 0x8($sp)
    /* 33CC 800027CC FFA50010 */  sd         $a1, 0x10($sp)
    /* 33D0 800027D0 8C840000 */  lw         $a0, 0x0($a0)
    /* 33D4 800027D4 0C000A38 */  jal        func_dk64_boot_800028E0
    /* 33D8 800027D8 8CA50000 */   lw        $a1, 0x0($a1)
    /* 33DC 800027DC DFAE0008 */  ld         $t6, 0x8($sp)
    /* 33E0 800027E0 DFAF0010 */  ld         $t7, 0x10($sp)
    /* 33E4 800027E4 DFBF0000 */  ld         $ra, 0x0($sp)
    /* 33E8 800027E8 ADC40000 */  sw         $a0, 0x0($t6)
    /* 33EC 800027EC 27BD0018 */  addiu      $sp, $sp, 0x18
    /* 33F0 800027F0 ADE50000 */  sw         $a1, 0x0($t7)
    /* 33F4 800027F4 DFBF0000 */  ld         $ra, 0x0($sp)
    /* 33F8 800027F8 DFBE0050 */  ld         $fp, 0x50($sp)
    /* 33FC 800027FC DFBC0048 */  ld         $gp, 0x48($sp)
    /* 3400 80002800 DFB70040 */  ld         $s7, 0x40($sp)
    /* 3404 80002804 DFB60038 */  ld         $s6, 0x38($sp)
    /* 3408 80002808 DFB50030 */  ld         $s5, 0x30($sp)
    /* 340C 8000280C DFB40028 */  ld         $s4, 0x28($sp)
    /* 3410 80002810 DFB30020 */  ld         $s3, 0x20($sp)
    /* 3414 80002814 DFB20018 */  ld         $s2, 0x18($sp)
    /* 3418 80002818 DFB10010 */  ld         $s1, 0x10($sp)
    /* 341C 8000281C DFB00008 */  ld         $s0, 0x8($sp)
    /* 3420 80002820 03E00008 */  jr         $ra
    /* 3424 80002824 27BD0058 */   addiu     $sp, $sp, 0x58
.size func_dk64_boot_80002790, . - func_dk64_boot_80002790
