/* ROM 0x043940: transform screen center (0xA0, 0x70) into scroll targets at A5-0x7EE4/-0x7EEC and queue palette DMA via 0x0481EE/0x048246. */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 below return address and find a free slot in A5-0x28C (returns 1 if found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0;
    uint16_t cnt;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A lea.l -$28c(a5),a0 */
    cnt = 0x000Fu;                                                 /* 0x002C9E moveq #$f,d1 */

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], cnt);
            r->a[7] += 4u;                                         /* 0x002CAC rts */
            return 1;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], cnt);
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return 0;
}

/* ROM 0x002CAE: advance A0 by 4 and assign the next non-zero sequence id at A5-0x16C. */
static void sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w;

    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #$1,d1 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        r->d[1] = 1u;                                              /* 0x002CB8 moveq #$1,d1 */
        d1w = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, r->a[0], d1w);                                         /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
}

/* ROM 0x002CCE / 0x002D10 / 0x002D1E: queue DMA slot into A5-0x28C with handler a1_handler. */
static int sKk_002CCE_common(const f3mem_t *m, f3regs_t *r, uint32_t ret_c92, uint32_t a1_handler)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->d[1]);                                      /* move.l d1,-(a7) */
    push_long(m, r, ret_c92);                                      /* bsr.b/jsr $2c92 */
    if (!sKk_002C92(m, r)) {                                       /* bne.b $2cfa */
        r->a[0] = rd32(m, r->a[7] + 0u);                           /* 0x002CFA movem.l (a7)+,a0-a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->d[1] = rd32(m, r->a[7] + 8u);                           /* 0x002CFE movem.l (a7)+,d1 */
        r->a[7] = sp + 4u;                                         /* 0x002D02 rts */
        return 0;
    }

    r->a[1] = a1_handler;                                          /* lea.l $2de2/$2dba/$2dce(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));               /* 0x002CDC move.l $8(a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));               /* 0x002CE2 move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002CEAu);                                  /* 0x002CE8 bsr.b $2cae */
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA move.l a1,-$4(a0) */
    r->a[7] += 4u;                                                 /* 0x002CF0 addq.l #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002CF2 movea.l (a7)+,a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);                               /* 0x002CF4 movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                                             /* 0x002CF8 rts */
    return 0;
}

/* ROM 0x0481EE: compute scaled scroll coordinates in D2 and D3 from D4 and A5-0x7EFA. */
static int sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[4] >> 16) | (r->d[4] << 16);               /* 0x0481EE..0x0481F0 move.l d4,d0 ; swap d0 */
    uint16_t d0w = (uint16_t)d0;
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d1w;
    int32_t prod;

    if (rd16(m, a5 - 0x7EFAu) != 0u) {                             /* 0x0481F2..0x0481F6 tst.w -$7efa(a5) ; beq.b $4821a */
        d3w = (uint16_t)(-(int16_t)d3w + 0x00E0);                  /* 0x0481F8..0x0481FA neg.w d3 ; addi.w #$e0,d3 */
        d3w = (uint16_t)(d3w + d3w);                               /* 0x0481FE add.w d3,d3 */
        d1w = (uint16_t)(((uint8_t)((uint8_t)r->d[4] - 0x80u)) << 8); /* 0x048200..0x048206 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w); /* 0x048208 muls.w d1,d3 */
        d2w = (uint16_t)(d2w - rd16(m, 0x000481DEu + (int32_t)(int16_t)d0w * 2)); /* 0x04820A sub.w $481de(pc,d0.w*2),d2 */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x04820E neg.w d2 */
        d0w = (uint16_t)(r->d[4] & 0xFF00u);                       /* 0x048210..0x048212 move.w d4,d0 ; clr.b d0 */
        r->d[0] = (d0 & 0xFFFF0000u) | d0w;
        prod = (int32_t)((uint32_t)d0w * (uint32_t)d2w);           /* 0x048214 mulu.w d0,d2 */
        r->d[2] = (uint32_t)(-prod);                               /* 0x048216 neg.l d2 */
        r->a[7] += 4u;                                             /* 0x048218 rts */
        return 0;
    }

    d3w = (uint16_t)(-(int16_t)d3w - 1);                           /* 0x04821A..0x04821C neg.w d3 ; subq.w #$1,d3 */
    d3w = (uint16_t)(d3w + d3w);                                   /* 0x04821E add.w d3,d3 */
    d1w = (uint16_t)(((uint8_t)((uint8_t)r->d[4] - 0x80u)) << 8);  /* 0x048220..0x048226 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w); /* 0x048228 muls.w d1,d3 */
    d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (int32_t)(int16_t)d0w * 2)); /* 0x04822A add.w $481e6(pc,d0.w*2),d2 */
    d0w = (uint16_t)(r->d[4] & 0xFF00u);                           /* 0x04822E..0x048230 move.w d4,d0 ; clr.b d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[2] = (uint32_t)d0w * (uint32_t)d2w;                       /* 0x048232 mulu.w d0,d2 */
    r->a[7] += 4u;                                                 /* 0x048234 rts */
    return 0;
}

/* ROM 0x048246: select layer buffer from D4 high word + A5-0x7EF8 and queue 0xDF-word tilemap DMA. */
static int sKk_048246(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(r->d[4] >> 16);                      /* 0x048246..0x048248 move.l d4,d0 ; swap d0 */
    uint32_t a1 = rd32(m, 0x00048236u + (int32_t)(int16_t)d0w * 4); /* 0x04824A movea.l $48236(pc,d0.w*4),a1 */

    a1 = (uint32_t)((int32_t)a1 + (int32_t)(int16_t)rd16(m, a5 - 0x7EF8u)); /* 0x04824E adda.w -$7ef8(a5),a1 */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                /* 0x048252 move.w d4,d1 */
    r->d[0] = 0x000100DFu;                                         /* 0x048260/6A/74 move.l #$100df,d0 */
    if (d0w == 1u) {                                               /* 0x048254..0x048258 cmpi.w #$1,d0 ; beq.b $4826a */
        return sKk_002CCE_common(m, r, 0x00002D16u, 0x00002DBAu);  /* 0x048270 jmp $2d10.w */
    }
    if (d0w == 3u) {                                               /* 0x04825A..0x04825E cmpi.w #$3,d0 ; beq.b $48274 */
        return sKk_002CCE_common(m, r, 0x00002D24u, 0x00002DCEu);  /* 0x04827A jmp $2d1e.w */
    }
    return sKk_002CCE_common(m, r, 0x00002CD2u, 0x00002DE2u);      /* 0x048266 jmp $2cce.w */
}

int Kk_043940(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[2] = set_word(r->d[2], 0x00A0u);                          /* 0x043940 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], 0x0070u);                          /* 0x043944 move.w #$70,d3 */
    push_long(m, r, 0x0004394Eu);                                  /* 0x043948 jsr $481ee.l */
    sKk_0481EE(m, r);
    push_long(m, r, 0x00043954u);                                  /* 0x04394E jsr $48246.l */
    sKk_048246(m, r);
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x043954 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x043958 move.l d3,-$7eec(a5) */
    r->a[7] += 4u;                                                 /* 0x04395C rts */
    return 0;
}
