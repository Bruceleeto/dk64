/* Handwritten function */
glabel func_dk64_boot_80002828
    /* 3428 80002828 27BDFFA8 */  addiu      $sp, $sp, -0x58
    /* 342C 8000282C 3C018001 */  lui        $at, %hi(D_dk64_boot_80013B00)
    /* 3430 80002830 FFBF0000 */  sd         $ra, 0x0($sp)
    /* 3434 80002834 FFB00008 */  sd         $s0, 0x8($sp)
    /* 3438 80002838 FFB10010 */  sd         $s1, 0x10($sp)
    /* 343C 8000283C FFB20018 */  sd         $s2, 0x18($sp)
    /* 3440 80002840 FFB30020 */  sd         $s3, 0x20($sp)
    /* 3444 80002844 FFB40028 */  sd         $s4, 0x28($sp)
    /* 3448 80002848 FFB50030 */  sd         $s5, 0x30($sp)
    /* 344C 8000284C FFB60038 */  sd         $s6, 0x38($sp)
    /* 3450 80002850 FFB70040 */  sd         $s7, 0x40($sp)
    /* 3454 80002854 FFBC0048 */  sd         $gp, 0x48($sp)
    /* 3458 80002858 FFBE0050 */  sd         $fp, 0x50($sp)
    /* 345C 8000285C AC243B00 */  sw         $a0, %lo(D_dk64_boot_80013B00)($at)
    /* 3460 80002860 23BDFF80 */  addi       $sp, $sp, -0x80 /* handwritten instruction */
    /* 3464 80002864 3C018001 */  lui        $at, %hi(D_dk64_boot_80013B04)
    /* 3468 80002868 AC253B04 */  sw         $a1, %lo(D_dk64_boot_80013B04)($at)
    /* 346C 8000286C 27BDFFF0 */  addiu      $sp, $sp, -0x10
    /* 3470 80002870 3C048001 */  lui        $a0, %hi(D_dk64_boot_80013B00)
    /* 3474 80002874 3C058001 */  lui        $a1, %hi(D_dk64_boot_80013B04)
    /* 3478 80002878 FFBF0000 */  sd         $ra, 0x0($sp)
    /* 347C 8000287C 24843B00 */  addiu      $a0, $a0, %lo(D_dk64_boot_80013B00)
    /* 3480 80002880 24A53B04 */  addiu      $a1, $a1, %lo(D_dk64_boot_80013B04)
    /* 3484 80002884 0C000938 */  jal        func_dk64_boot_800024E0
    /* 3488 80002888 FFA60008 */   sd        $a2, 0x8($sp)
    /* 348C 8000288C DFBF0000 */  ld         $ra, 0x0($sp)
    /* 3490 80002890 DFA60008 */  ld         $a2, 0x8($sp)
    /* 3494 80002894 3C048001 */  lui        $a0, %hi(D_dk64_boot_80013B00)
    /* 3498 80002898 3C058001 */  lui        $a1, %hi(D_dk64_boot_80013B04)
    /* 349C 8000289C 27BD0010 */  addiu      $sp, $sp, 0x10
    /* 34A0 800028A0 8C843B00 */  lw         $a0, %lo(D_dk64_boot_80013B00)($a0)
    /* 34A4 800028A4 8CA53B04 */  lw         $a1, %lo(D_dk64_boot_80013B04)($a1)
    /* 34A8 800028A8 23BD0080 */  addi       $sp, $sp, 0x80 /* handwritten instruction */
    /* 34AC 800028AC DFBF0000 */  ld         $ra, 0x0($sp)
    /* 34B0 800028B0 DFB00008 */  ld         $s0, 0x8($sp)
    /* 34B4 800028B4 DFB10010 */  ld         $s1, 0x10($sp)
    /* 34B8 800028B8 DFB20018 */  ld         $s2, 0x18($sp)
    /* 34BC 800028BC DFB30020 */  ld         $s3, 0x20($sp)
    /* 34C0 800028C0 DFB40028 */  ld         $s4, 0x28($sp)
    /* 34C4 800028C4 DFB50030 */  ld         $s5, 0x30($sp)
    /* 34C8 800028C8 DFB60038 */  ld         $s6, 0x38($sp)
    /* 34CC 800028CC DFB70040 */  ld         $s7, 0x40($sp)
    /* 34D0 800028D0 DFBC0048 */  ld         $gp, 0x48($sp)
    /* 34D4 800028D4 DFBE0050 */  ld         $fp, 0x50($sp)
    /* 34D8 800028D8 03E00008 */  jr         $ra
    /* 34DC 800028DC 27BD0058 */   addiu     $sp, $sp, 0x58
.size func_dk64_boot_80002828, . - func_dk64_boot_80002828
