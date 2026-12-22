/* ROM 0x085F4C: ending object A2: init seven drifting sprites; its per-frame state 0x085F9A draws seven plus six of them,
 * and on even frames (A5+0x13A9 bit 0 clear) moves the two rows and steps the animation. */
#include "kk_auto.h"

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

int Kk_085F4C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x085F9Au: goto L_085F9A;
    default: goto L_085F4C;
    }

L_085F4C:
    wr16(m, r->a[2] - 0x0004u, 0x0040u);                            /* 0x085F4C move.w #$40, -$4(a2) */
    wr32(m, r->a[2] - 0x000Cu, 0x00085F9Au);                        /* 0x085F52 move.l #$85f9a, -$c(a2) */
    wr32(m, r->a[2], 0x00000000u);                                  /* 0x085F5A move.l #$0, (a2) */
    wr32(m, r->a[2] + 0x0004u, 0x00000000u);                        /* 0x085F60 move.l #$0, $4(a2) */
    wr32(m, r->a[2] + 0x0010u, 0x00C00000u);                        /* 0x085F68 move.l #$c00000, $10(a2) */
    wr32(m, r->a[2] + 0x0008u, 0x00004000u);                        /* 0x085F70 move.l #$4000, $8(a2) */
    wr32(m, r->a[2] + 0x000Cu, 0x00003F00u);                        /* 0x085F78 move.l #$3f00, $c(a2) */
    wr16(m, r->a[2] + 0x0014u, 0u);                                 /* 0x085F80 clr.w $14(a2) */
    r->d[0] = 0x00000006u;                                          /* 0x085F84 moveq #$6, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x085F86 moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], 0x0100u);                           /* 0x085F88 move.w #$100, d2 */
L_085F8C:
    wr16(m, r->a[2] + 0x0016u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u, (uint16_t)r->d[2]); /* 0x085F8C move.w d2, $16(a2, d0.w) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x085F90 addq.w #$1, d2 */
    wr32(m, r->a[2] + 0x0024u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u, r->d[1]); /* 0x085F92 move.l d1, $24(a2, d0.w) */
    if (dbra(&r->d[0])) goto L_085F8C;                              /* 0x085F96 dbra d0, $85f8c */
L_085F9A:
    r->d[7] = 0x00000006u;                                          /* 0x085F9A moveq #$6, d7 */
    r->d[4] = 0xD0E0FFFEu;                                          /* 0x085F9C move.l #$d0e0fffe, d4 */
    r->d[5] = 0x000003F0u;                                          /* 0x085FA2 move.l #$3f0, d5 */
L_085FA8:
    r->d[2] = rd32(m, r->a[2]);                                     /* 0x085FA8 move.l (a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x0010u));        /* 0x085FAA move.w $10(a2), d3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x0016u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x085FAE move.w $16(a2, d7.w), d0 */
    if (call(m, r, 0x00085FB8u, Kk_02A182) < 0) return -1;          /* 0x085FB2 jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                    /* 0x085FB8 asr.l #$3, d0 */
    wr32(m, r->a[2] + 0x0024u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u, rd32(m, r->a[2] + 0x0024u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u) + r->d[0]); /* 0x085FBA add.l d0, $24(a2, d7.w) */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[2] + 0x0024u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u))); /* 0x085FBE add.w $24(a2, d7.w), d3 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0008609Eu + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u)); /* 0x085FC2 move.w $da(a16, d7.w * 8), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[2] + 0x0014u))); /* 0x085FC8 add.w $14(a2), d1 */
    r->d[0] = set_word(r->d[0], 0x0F27u);                           /* 0x085FCC move.w #$f27, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x00086100u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u))); /* 0x085FD0 add.w $12e(a16, d1.w * 2), d0 */
    r->d[2] = r->d[2] - rd32(m, 0x00086098u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u); /* 0x085FD6 sub.l $c0(a16, d7.w * 8), d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                    /* 0x085FDC swap d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, 0x0008609Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u))); /* 0x085FDE sub.w $bc(a16, d7.w * 8), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7ED4u))); /* 0x085FE4 sub.w -$7ed4(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7EDCu))); /* 0x085FE8 sub.w -$7edc(a5), d3 */
    if (call(m, r, 0x00085FF2u, Kk_003E3C) < 0) return -1;          /* 0x085FEC jsr $3e3c.l */
    if (dbra(&r->d[7])) goto L_085FA8;                              /* 0x085FF2 dbra d7, $85fa8 */
    r->d[7] = 0x00000005u;                                          /* 0x085FF6 moveq #$5, d7 */
    r->d[4] = 0xD0E0FFFEu;                                          /* 0x085FF8 move.l #$d0e0fffe, d4 */
    r->d[5] = 0x000003F0u;                                          /* 0x085FFE move.l #$3f0, d5 */
L_086004:
    r->d[2] = rd32(m, r->a[2] + 0x0004u);                           /* 0x086004 move.l $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x0010u));        /* 0x086008 move.w $10(a2), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[2] + 0x0024u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u))); /* 0x08600C add.w $24(a2, d7.w), d3 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x000860D6u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u)); /* 0x086010 move.w $c4(a16, d7.w * 8), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[2] + 0x0014u))); /* 0x086016 add.w $14(a2), d1 */
    r->d[0] = set_word(r->d[0], 0x0F27u);                           /* 0x08601A move.w #$f27, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x00086100u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u))); /* 0x08601E add.w $e0(a16, d1.w * 2), d0 */
    r->d[2] = r->d[2] - rd32(m, 0x000860D0u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u); /* 0x086024 sub.l $aa(a16, d7.w * 8), d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                    /* 0x08602A swap d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, 0x000860D4u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u))); /* 0x08602C sub.w $a6(a16, d7.w * 8), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7ED4u))); /* 0x086032 sub.w -$7ed4(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7EDCu))); /* 0x086036 sub.w -$7edc(a5), d3 */
    if (call(m, r, 0x00086040u, Kk_003E3C) < 0) return -1;          /* 0x08603A jsr $3e3c.l */
    if (dbra(&r->d[7])) goto L_086004;                              /* 0x086040 dbra d7, $86004 */
    if ((rd8(m, a5 + 0x13A9u) & 0x01u) == 0u) goto L_08604E;        /* 0x086044..0x08604A btst.b #$0, $13a9(a5) ; beq.b $8604e */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x08604C rts */
L_08604E:
    r->d[0] = rd32(m, r->a[2] + 0x0008u);                           /* 0x08604E movem.l $8(a2), d0-d1 */
    r->d[1] = rd32(m, r->a[2] + 0x000Cu);
    wr32(m, r->a[2], rd32(m, r->a[2]) + r->d[0]);                   /* 0x086054 add.l d0, (a2) */
    wr32(m, r->a[2] + 0x0004u, rd32(m, r->a[2] + 0x0004u) + r->d[1]); /* 0x086056 add.l d1, $4(a2) */
    wr16(m, r->a[2] + 0x0014u, (uint16_t)(rd16(m, r->a[2] + 0x0014u) + 0x0001u)); /* 0x08605A addq.w #$1, $14(a2) */
    if (rd16(m, r->a[2] + 0x0014u) < 0x0020u) goto L_086072;        /* 0x08605E..0x086064 cmpi.w #$20, $14(a2) ; bcs.b $86072 */
    wr16(m, r->a[2] + 0x0014u, 0u);                                 /* 0x086066 clr.w $14(a2) */
    wr32(m, r->a[2] + 0x000Cu, r->d[0]);                            /* 0x08606A move.l d0, $c(a2) */
    wr32(m, r->a[2] + 0x0008u, r->d[1]);                            /* 0x08606E move.l d1, $8(a2) */
L_086072:
    if ((rd8(m, r->a[2] + 0x0015u) & 0x01u) != 0u) goto L_08607C;   /* 0x086072..0x086078 btst.b #$0, $15(a2) ; bne.b $8607c */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x08607A rts */
L_08607C:
    if ((rd8(m, r->a[2] + 0x0015u) & 0x02u) != 0u) goto L_086086;   /* 0x08607C..0x086082 btst.b #$1, $15(a2) ; bne.b $86086 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x086084 rts */
L_086086:
    r->d[0] = 0x00000005u;                                          /* 0x086086 moveq #$5, d0 */
L_086088:
    wr16(m, r->a[2] + 0x0018u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u, rd16(m, r->a[2] + 0x0016u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x086088 move.w $16(a2, d0.w), $18(a2, d0.w) */
    if (dbra(&r->d[0])) goto L_086088;                              /* 0x08608E dbra d0, $86088 */
    wr16(m, r->a[2] + 0x0016u, (uint16_t)(rd16(m, r->a[2] + 0x0016u) + 0x0001u)); /* 0x086092 addq.w #$1, $16(a2) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x086096 rts */
}
