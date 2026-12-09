.set noat
.set noreorder
.set gp=64
.set fp=64
.macro glabel label
    .global \label
    \label:
.endm

.macro dlabel label
    .global \label
    \label:
.endm

.macro jlabel label
    .global \label
    \label:
.endm

# Anti-tamper: the game sums its own code words and misbehaves if the sum differs.
# Any code shift changes the sum, so NON_MATCHING builds always take the "passed"
# branch. One instruction either way, so the matching build is unchanged.
.macro beq_tamper rs, rt, label
.ifdef NONMATCHING
    beq $zero, $zero, \label
.else
    beq \rs, \rt, \label
.endif
.endm
