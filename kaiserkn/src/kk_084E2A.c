/* ROM 0x084E2A: step the camera A2 to its target; at 0x1E0 frames it starts the handler 0x084C70 */
#include "kk_auto.h"

/* ROM 0x084ED4: next step of the counters A5+0x5E9E / 0x5E9F */
static int sKk_084ED4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x5E9Eu) != 0u) goto L_084EDE;                     /* 0x084ED4..0x084ED8 tst.b $5e9e(a5) ; bne.b $84ede */
    wr8(m, a5 + 0x5F08u, 0xFFu);                                       /* 0x084EDA st.b $5f08(a5) */
L_084EDE:
    wr8(m, a5 + 0x5E9Fu, (uint8_t)(rd8(m, a5 + 0x5E9Fu) + 0x01u));     /* 0x084EDE addq.b #$1, $5e9f(a5) */
    wr8(m, a5 + 0x5E9Eu, (uint8_t)(rd8(m, a5 + 0x5E9Eu) + 0x01u));     /* 0x084EE2 addq.b #$1, $5e9e(a5) */
    r->a[7] += 4u;                                                     /* 0x084EE6 rts  */
    return 0;
}

int Kk_084E2A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00084E2Au: goto L_084E2A;
    default: return -1;
    }

L_084E2A:
    r->d[0] = rd32(m, r->a[2]);                                        /* 0x084E2A move.l (a2), d0 */
    r->d[1] = r->d[0];                                                 /* 0x084E2C move.l d0, d1 */
    r->d[0] -= 0x00F00000u;                                            /* 0x084E2E subi.l #$f00000, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);                       /* 0x084E34 asr.l #$7, d0 */
    r->d[1] -= r->d[0];                                                /* 0x084E36 sub.l d0, d1 */
    wr32(m, r->a[2], r->d[1]);                                         /* 0x084E38 move.l d1, (a2) */
    wr32(m, a5 + 0x615Eu, r->d[1]);                                    /* 0x084E3A move.l d1, $615e(a5) */
    wr32(m, a5 + 0x616Au, r->d[1]);                                    /* 0x084E3E move.l d1, $616a(a5) */
    r->d[0] = rd32(m, r->a[2] + 0x4u);                                 /* 0x084E42 move.l $4(a2), d0 */
    r->d[1] = r->d[0];                                                 /* 0x084E46 move.l d0, d1 */
    r->d[0] -= 0x00880000u;                                            /* 0x084E48 subi.l #$880000, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x084E4E asr.l #$6, d0 */
    r->d[1] -= r->d[0];                                                /* 0x084E50 sub.l d0, d1 */
    wr32(m, r->a[2] + 0x4u, r->d[1]);                                  /* 0x084E52 move.l d1, $4(a2) */
    r->d[7] = 3u;                                                      /* 0x084E56 moveq #$3, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] & rd16(m, r->a[2] + 0xCu))); /* 0x084E58..0x084E5C and.w $c(a2), d7 ; beq.b $84e94 */
    if ((uint16_t)r->d[7] == 0u) goto L_084E94;
    r->d[0] = rd32(m, r->a[2] + 0x8u);                                 /* 0x084E5E move.l $8(a2), d0 */
    r->d[2] = r->d[0];                                                 /* 0x084E62 move.l d0, d2 */
    if (rd16(m, r->a[2] + 0xCu) < 0x01E0u) goto L_084E74;              /* 0x084E64..0x084E6A cmpi.w #$1e0, $c(a2) ; bcs.b $84e74 */
    r->d[0] -= 0x00060000u;                                            /* 0x084E6C subi.l #$60000, d0 */
    goto L_084E8A;                                                     /* 0x084E72 bra.b $84e8a */
L_084E74:
    if (rd16(m, r->a[2] + 0xCu) < 0x0190u) goto L_084E84;              /* 0x084E74..0x084E7A cmpi.w #$190, $c(a2) ; bcs.b $84e84 */
    r->d[0] -= 0x00040000u;                                            /* 0x084E7C subi.l #$40000, d0 */
    goto L_084E8A;                                                     /* 0x084E82 bra.b $84e8a */
L_084E84:
    r->d[0] -= 0x00010000u;                                            /* 0x084E84 subi.l #$10000, d0 */
L_084E8A:
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x084E8A asr.l #$4, d0 */
    r->d[2] -= r->d[0];                                                /* 0x084E8C sub.l d0, d2 */
    wr32(m, r->a[2] + 0x8u, r->d[2]);                                  /* 0x084E8E move.l d2, $8(a2) */
    r->d[1] += r->d[2];                                                /* 0x084E92 add.l d2, d1 */
L_084E94:
    wr32(m, a5 + 0x6162u, r->d[1]);                                    /* 0x084E94 move.l d1, $6162(a5) */
    r->d[1] -= 0x00280000u;                                            /* 0x084E98 subi.l #$280000, d1 */
    wr32(m, a5 + 0x616Eu, r->d[1]);                                    /* 0x084E9E move.l d1, $616e(a5) */
    if (rd16(m, r->a[2] + 0xCu) == 0x01E0u) goto L_084EAC;             /* 0x084EA2..0x084EA8 cmpi.w #$1e0, $c(a2) ; beq.b $84eac */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x084EAA rts  */
    return 0;
L_084EAC:
    push_word(m, r, 0x005Du);                                          /* 0x084EAC move.w #$5d, -(a7) */
    push_long(m, r, 0x00084EB4u);                                      /* 0x084EB0 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x084EB4 addq.l #$2, a7 */
    wr32(m, r->a[2] + 0x8u, 0x00080000u);                              /* 0x084EB6 move.l #$80000, $8(a2) */
    wr16(m, a5 + 0x5E9Fu, (uint16_t)(rd16(m, a5 + 0x5E9Fu) + 0x0002u)); /* 0x084EBE addq.w #$2, $5e9f(a5) */
    wr16(m, a5 + 0x5E9Eu, (uint16_t)(rd16(m, a5 + 0x5E9Eu) + 0x0002u)); /* 0x084EC2 addq.w #$2, $5e9e(a5) */
    push_long(m, r, 0x00084ECAu);                                      /* 0x084EC6 jsr $84ed4(pc) */
    if (sKk_084ED4(m, r) < 0) return -1;
    wr32(m, r->a[2] + 0x10u, 0x00084C70u);                             /* 0x084ECA move.l #$84c70, $10(a2) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x084ED2 rts  */
    return 0;
}
