/* ROM 0x02193A: projectile task (bouncing wave): set up velocity and animation, animate via 0x0220B6 until it hits, then play the hit effect. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

/* ROM 0x04D7D6: play sound 0x1ED and continue at 0x04D7E2. */
static int sKk_04D7D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, 0x01EDu);                                      /* 0x04D7D6 move.w #$1ed,-(a7) */
    push_long(m, r, 0x0004D7E0u);                                  /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, a5 + 0x1398u) & 0x80u) != 0u ||                    /* 0x096D0A..0x096D0E */
        (rd8(m, a5 + 0x3156u) & 0x40u) != 0u) {                    /* 0x096D10..0x096D16 */
        if (Kk_096D1A(m, r) < 0) {
            return -1;
        }
    } else {
        r->a[7] += 4u;                                             /* 0x096D18 rts (no capture reaches it yet, not counted) */
    }
    r->a[7] += 2u;                                                 /* 0x04D7E0 addq.l #$2,a7 */
    return Kk_04D7E2(m, r);
}

int Kk_02193A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3, d1;
    uint16_t w;

    switch (r->pc) {
    case 0x02193Au: goto L_02193A;
    case 0x021A2Eu: goto L_021A2E;
    case 0x022142u: goto L_022142;                                 /* resume inside 0x0220B6, returns here */
    default: return -1;
    }

L_02193A:
    a2 = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x02193A movea.l (a7)+,a2 */
    a3 = rd32(m, a2 + 0x2Cu);                                      /* 0x02193C movea.l $2c(a2),a3 */
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = 0x000224A8u;                                         /* 0x021940 lea.l $224a8(pc),a4 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u));                 /* 0x021944 move.w $4(a2),d0 */
    push_long(m, r, 0x0002194Eu);                                  /* 0x021948 jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 1u) {                                 /* 0x02194E..0x021954 (beq follows Z of d0.w) */
        r->a[4] = 0x000224FCu;                                     /* 0x021956 lea.l $224fc(pc),a4 */
        wr16(m, a2 + 0x12u, 0x003Au);                              /* 0x02195A move.w #$3a,$12(a2) */
    }
    w = rd16(m, a2 + 0x56u);                                       /* 0x021960 move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], w);
    wr32(m, a2 + 0x34u, rd32(m, 0x000215B0u + (uint32_t)((int32_t)(int16_t)w * 4))); /* 0x021964 */
    wr32(m, a2 + 0x3Cu, 0xFFFC0000u);                              /* 0x02196C */
    wr16(m, a2 + 0x16u, 0x0120u);                                  /* 0x021974 */
    wr16(m, a2 + 0x0Eu, 0u);                                       /* 0x02197A */
    d1 = 0x00200000u;                                              /* 0x02197E */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 8u));     /* 0x021984 addq.w #$8,$8(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x021988 */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x02198C */
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x021990 */
    wr16(m, a2 + 0x1Cu, 0x0010u);                                  /* 0x021994 */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x02199A */
    wr16(m, a2 + 0x6Au, 0u);                                       /* 0x02199E */
    r->d[7] = 0xFFFFFFFFu;                                         /* 0x0219A2 moveq #$ff,d7 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x0219A4..0x0219AA */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));             /* 0x0219AC neg.l $34(a2) */
        d1 = 0u - d1;                                              /* 0x0219B0 neg.l d1 */
    }
    r->d[1] = d1;
    wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + d1);                 /* 0x0219B2 add.l d1,$4(a2) */

L_0219B6:
    a2 = r->a[2];
    if (rd16(m, a2 + 0x3Cu) == 0u) {                               /* 0x0219B6..0x0219BA */
        w = (uint16_t)((uint16_t)(r->d[7] + 1u) & 0x000Fu);        /* 0x0219BC..0x0219BE */
        r->d[7] = set_word(r->d[7], w);
        if (w == 0u) {                                             /* 0x0219C2 */
            r->d[0] = 0u;                                          /* 0x0219C4 moveq #$0,d0 */
            r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));         /* 0x0219C6 */
            push_long(m, r, 0x000219D0u);                          /* 0x0219CA jsr $4d7d6.l */
            if (sKk_04D7D6(m, r) < 0) {
                return -1;
            }
            goto L_0219E4;                                         /* 0x0219D0 */
        }
    }
    a2 = r->a[2];
    if ((int16_t)rd16(m, a2 + 0x08u) <= 0) {                       /* 0x0219D2..0x0219D6 */
        if ((int16_t)rd16(m, a2 + 0x56u) < 3) {                    /* 0x0219D8..0x0219DE */
            r->d[0] = 0u;                                          /* 0x0219F0 moveq #$0,d0 */
            r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));         /* 0x0219F2 */
            push_long(m, r, 0x000219FCu);                          /* 0x0219F6 jsr $4d7d6.l */
            if (sKk_04D7D6(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x00021A00u);                          /* 0x0219FC jsr $2218a(pc) */
            if (Kk_02218A(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x00021A04u);                          /* 0x021A00 jsr $cfe.w */
            return sKk_000CFE(m, r);
        }
        wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x0219E0 clr.l $3c(a2) */
    }

L_0219E4:
    a2 = r->a[2];
    if (rd16(m, a2 + 0x54u) != 0u) {                               /* 0x0219E4..0x0219E8 */
        goto L_021A04;
    }
    push_long(m, r, 0x000219EEu);                                  /* 0x0219EA jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    goto L_220B6_run;

L_022142:
    r->pc = 0x00022142u;

L_220B6_run:
    if (Kk_0220B6(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {
        return 0;
    }
    if (r->pc == 0x000CFEu) {                                      /* 0x022152 jsr $cfe.w */
        return sKk_000CFE(m, r);
    }
    if (rd32(m, r->a[7]) != 0x000219EEu) {                         /* 0x02214C rts */
        return -1;
    }
    r->a[7] += 4u;
    goto L_0219B6;                                                 /* 0x0219EE bra.b $219b6 */

L_021A04:
    a2 = r->a[2];
    a3 = r->a[3];
    wr16(m, a2 + 0x12u, 0x0010u);                                  /* 0x021A04 */
    if (rd16(m, a3 + 0x14u) != 6u) {                               /* 0x021A0A..0x021A10 */
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u)); /* 0x021A12 */
    }
    push_long(m, r, a2);                                           /* 0x021A16 */
    push_word(m, r, 0x42u);                                        /* 0x021A18 */
    push_long(m, r, 0x00021A20u);                                  /* 0x021A1C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x021A20 addq.l #$6,a7 */
    push_long(m, r, 0x00021A26u);                                  /* 0x021A22 jsr $22196(pc) */
    r->a[7] += 4u;                                                 /* 0x022196 rts */
    push_word(m, r, 1u);                                           /* 0x021A26 */
    push_long(m, r, 0x00021A2Eu);                                  /* 0x021A2A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_021A2E:
    r->a[7] += 2u;                                                 /* 0x021A2E addq.l #$2,a7 */
    push_long(m, r, 0x00021A34u);                                  /* 0x021A30 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00021A38u);                                  /* 0x021A34 jsr $cfe.w */
    return sKk_000CFE(m, r);
}
