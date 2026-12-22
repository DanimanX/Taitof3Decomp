/* ROM 0x048246: queue a DMA fill of the 0xE0 zoom words of layer D4>>16 (line RAM pointer table 0x048236) with D4.w. */
#include "kk_auto.h"

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* ROM 0x002CCE: queue a DMA job (D0, D1, A1) with handler 0x002DE2 in a free 0x12-byte slot at A5-0x28C; dropped when all 16 are busy. */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[1]);                                       /* 0x002CCE move.l d1, -(a7) */
    push_long(m, r, 0x00002CD2u);                                   /* 0x002CD0 bsr.b $2c92 */
    pop_long(m, r, &r->d[1]);                                       /* 0x002C92 move.l (a7)+, d1 */
    push_long(m, r, r->a[1]);                                       /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                       /* 0x002C98 move.l d1, -(a7) */
    r->a[0] = a5 - 0x028Cu;                                         /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0x0000000Fu;                                          /* 0x002C9E moveq #$f, d1 */
    while (rd32(m, r->a[0]) != 0u) {                                /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
        r->a[0] += 0x12u;                                           /* 0x002CA4 lea.l $12(a0), a0 */
        if (!dbra(&r->d[1])) {                                      /* 0x002CA8 dbra d1, $2ca0 */
            r->a[7] += 4u;                                          /* 0x002CAC rts, then 0x002CD2 bne.b $2cfa */
            pop_long(m, r, &r->a[0]);                               /* 0x002CFA movem.l (a7)+, a0-a1 */
            pop_long(m, r, &r->a[1]);
            pop_long(m, r, &r->d[1]);                               /* 0x002CFE movem.l (a7)+, d1 */
            r->a[7] += 4u;                                          /* 0x002D02 rts */
            return 0;
        }
    }
    r->a[7] += 4u;                                                  /* 0x002CAC rts */
    r->a[1] = 0x00002DE2u;                                          /* 0x002CD4 lea.l $2de2(pc), a1 */
    return Kk_002CD8(m, r);
}

int Kk_048246(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = r->d[4];                                              /* 0x048246 move.l d4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x048248 swap d0 */
    r->a[1] = rd32(m, 0x00048236u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x04824A movea.l $48236(pc, d0.w*4), a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x04824E adda.w -$7ef8(a5), a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                 /* 0x048252 move.w d4, d1 */
    if ((uint16_t)r->d[0] == 0x0001u) {                             /* 0x048254..0x048258 cmpi.w #$1, d0 ; beq.b $4826a */
        r->d[0] = 0x000100DFu;                                      /* 0x04826A move.l #$100df, d0 */
        return Kk_002D10(m, r);                                     /* 0x048270 jmp $2d10.w */
    }
    if ((uint16_t)r->d[0] == 0x0003u) {                             /* 0x04825A..0x04825E cmpi.w #$3, d0 ; beq.b $48274 */
        r->d[0] = 0x000100DFu;                                      /* 0x048274 move.l #$100df, d0 */
        return Kk_002D1E(m, r);                                     /* 0x04827A jmp $2d1e.w */
    }
    r->d[0] = 0x000100DFu;                                          /* 0x048260 move.l #$100df, d0 */
    return sKk_002CCE(m, r);                                        /* 0x048266 jmp $2cce.w */
}
