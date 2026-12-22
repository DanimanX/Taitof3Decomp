/* ROM 0x021024: Fade a sprite and play its frame sequence. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_021024(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002105Eu: goto L_02105E;
    case 0x00021066u: goto L_021066;
    case 0x0002106Eu: goto L_02106E;
    case 0x00021078u: goto L_021078;
    case 0x000210A6u: goto L_0210A6;
    case 0x000210B2u: goto L_0210B2;
    default: goto L_021024;
    }

L_021024:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021024 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[6] = set_word(r->d[6], 0xFFu);                                /* 0x021026 move.w #$ff, d6 */
L_02102A:
    r->d[0] = set_word(r->d[0], 0x1311u);                              /* 0x02102A move.w #$1311, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 4u));                /* 0x02102E move.w $4(a2), d2 */
    r->d[3] = 0u;                                                      /* 0x021032 moveq #$0, d3 */
    if (rd8(m, r->a[5] + 0x5797u) != 0u) {                             /* 0x021034 tst.b $5797(a5); 0x021038 beq.b $21044 */
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[6]);                /* 0x02103A move.w d6, d4 */
        if ((uint16_t)r->d[4] == 0u) goto L_021050;                    /* 0x02103C beq.b $21050 */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 0x11u));      /* 0x02103E subi.w #$11, d6 */
        goto L_021050;                                                 /* 0x021042 bra.b $21050 */
    }
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[6]);                    /* 0x021044 move.w d6, d4 */
    if ((uint16_t)r->d[4] == 0xFFu) goto L_02106A;                     /* 0x021046 cmpi.w #$ff, d4; 0x02104A beq.b $2106a */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0x11u));          /* 0x02104C addi.w #$11, d6 */
L_021050:
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                       /* 0x021050 swap d4 */
    r->d[4] = set_word(r->d[4], 6u);                                   /* 0x021052 move.w #$6, d4 */
    r->d[5] = set_word(r->d[5], 0x202u);                               /* 0x021056 move.w #$202, d5 */
    push_long(m, r, 0x0002105Eu);                                        /* 0x02105A jsr $3e34.w */
    return leave(r, 0x00003E34u);
L_02105E:
    push_word(m, r, 1u);                                               /* 0x02105E move.w #$1, -(a7) */
    push_long(m, r, 0x00021066u);                                        /* 0x021062 jsr $a86.w */
    return leave(r, 0x00000A86u);
L_021066:
    r->a[7] += 2u;                                                     /* 0x021066 addq.l #$2, a7 */
    goto L_02102A;                                                     /* 0x021068 bra.b $2102a */
L_02106A:
    push_long(m, r, 0x0002106Eu);                                        /* 0x02106A jsr $cfe.w */
    return leave(r, 0x00000CFEu);
L_02106E:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x02106E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    push_word(m, r, 0xAu);                                             /* 0x021070 move.w #$a, -(a7) */
    push_long(m, r, 0x00021078u);                                        /* 0x021074 jsr $a86.w */
    return leave(r, 0x00000A86u);
L_021078:
    r->a[7] += 2u;                                                     /* 0x021078 addq.l #$2, a7 */
    /* DATA 0x0210CA-0x0210D9: signed frame words through FFFF, loaded via A4 at $2107a and read at $21082. */
    r->a[4] = 0x000210CAu;                                               /* 0x02107A lea.l $210ca(pc), a4 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 4u));                /* 0x02107E move.w $4(a2), d2 */
L_021082:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x021082 move.w (a4), d0 */
    if ((int16_t)r->d[0] < 0) goto L_0210C6;                           /* 0x021084 bmi.b $210c6 */
    if ((uint16_t)r->d[0] == 0u) goto L_0210AA;                        /* 0x021086 beq.b $210aa */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x8BFu));         /* 0x021088 addi.w #$8bf, d0 */
    r->d[3] = 0u;                                                      /* 0x02108C moveq #$0, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x10u));             /* 0x02108E move.w $10(a2), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 1u));             /* 0x021092 addq.w #$1, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x021094 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 4u));             /* 0x021098 addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x02109A or.w $c(a2), d5 */
    push_long(m, r, r->d[2]);                                          /* 0x02109E movem.l d2, -(a7) */
    push_long(m, r, 0x000210A6u);                                        /* 0x0210A2 jsr $3e34.w */
    return leave(r, 0x00003E34u);
L_0210A6:
    r->d[2] = rd32(m, r->a[7]);                                        /* 0x0210A6 movem.l (a7)+, d2 */
    r->a[7] += 4u;
L_0210AA:
    push_word(m, r, 1u);                                               /* 0x0210AA move.w #$1, -(a7) */
    push_long(m, r, 0x000210B2u);                                        /* 0x0210AE jsr $a86.w */
    return leave(r, 0x00000A86u);
L_0210B2:
    r->a[7] += 2u;                                                     /* 0x0210B2 addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) goto L_021082;                 /* 0x0210B4 tst.w $64(a2); 0x0210B8 bne.b $21082 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x1u) != 0u) goto L_021082;       /* 0x0210BA btst.b #$0, $13a9(a5); 0x0210C0 bne.b $21082 */
    r->a[4] += 2u;                                                     /* 0x0210C2 addq.w #$2, a4 */
    goto L_021082;                                                     /* 0x0210C4 bra.b $21082 */
L_0210C6:
    push_long(m, r, 0x000210CAu);                                        /* 0x0210C6 jsr $cfe.w */
    return leave(r, 0x00000CFEu);
}
