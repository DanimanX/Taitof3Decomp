/* ROM 0x0560BE: task body rotating/zooming BG transform into A5-0x7EE4/0x7EEC and queueing DMA over 16 frames */
#include "kk_auto.h"

/* 0x002C92: find free 0x12-byte DMA slot at A5-0x28C, saving caller A0/A1 under return addr */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                            /* 0x002C92 move.l (a7)+, d1 */
    uint16_t d1w;
    int found = 0;

    r->a[7] += 4u;
    r->d[1] = ret;
    push_long(m, r, r->a[1]);                                   /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, ret);                                       /* 0x002C98 move.l d1, -(a7) */
    r->a[0] = r->a[5] - 0x028Cu;                                /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0x0Fu;                                            /* 0x002C9E moveq #$f, d1 */
    for (;;) {
        if (rd32(m, r->a[0]) == 0u) {                           /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            found = 1;
            break;
        }
        r->a[0] += 0x12u;                                       /* 0x002CA4 lea.l $12(a0), a0 */
        d1w = (uint16_t)r->d[1];                                /* 0x002CA8 dbra d1, $2ca0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w - 1u));
        if (d1w == 0u) {
            break;
        }
    }
    r->a[7] += 4u;                                              /* 0x002CAC rts */
    return found;
}

/* 0x002CCE / 0x002D10 / 0x002D1E: allocate DMA slot and call Kk_002CD8 */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r, uint32_t a1_val)
{
    push_long(m, r, r->d[1]);                                   /* 0x002CCE move.l d1, -(a7) */
    push_long(m, r, 0x00002CD2u);                               /* 0x002CD0 bsr.b $2c92 */
    if (!sKk_002C92(m, r)) {                                    /* 0x002CD2 bne.b $2cfa (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x002CFA movem.l (a7)+, a0-a1 */
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x002CFE movem.l (a7)+, d1 */
        r->a[7] += 4u;                                          /* 0x002D02 rts */
        return 0;
    }
    r->a[1] = a1_val;                                           /* 0x002CD4 lea.l table(pc), a1 */
    return Kk_002CD8(m, r);
}

/* 0x0481EE: compute scaled offsets D2/D3 from angle/scale D4 and A5-0x7EFA flag */
static void sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d4 = r->d[4];
    uint16_t d0w = (uint16_t)(d4 >> 16);                        /* 0x0481EE move.l d4, d0 ; 0x0481F0 swap d0 */
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint8_t d1b;
    uint16_t d1w;
    int32_t prod;
    uint32_t uprod;

    r->d[0] = (d4 >> 16) | (d4 << 16);
    if (rd16(m, a5 - 0x7EFAu) != 0u) {                          /* 0x0481F2 tst.w -$7efa(a5) ; 0x0481F6 beq.b $4821a */
        d3w = (uint16_t)(0u - d3w);                             /* 0x0481F8 neg.w d3 */
        d3w = (uint16_t)(d3w + 0x00E0u);                        /* 0x0481FA addi.w #$e0, d3 */
        d3w = (uint16_t)(d3w + d3w);                            /* 0x0481FE add.w d3, d3 */
        d1b = (uint8_t)((uint8_t)d4 - 0x80u);                   /* 0x048200 move.b d4, d1 ; 0x048202 subi.b #$80, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        d1w = (uint16_t)((uint16_t)r->d[1] << 8);               /* 0x048206 asl.w #$8, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        prod = (int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w;   /* 0x048208 muls.w d1, d3 */
        r->d[3] = (uint32_t)prod;
        d2w = (uint16_t)(d2w - rd16(m, 0x000481DEu + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x04820A sub.w $481de(pc, d0.w*2), d2 */
        d2w = (uint16_t)(0u - d2w);                             /* 0x04820E neg.w d2 */
        d0w = (uint16_t)(d4 & 0xFF00u);                         /* 0x048210 move.w d4, d0 ; 0x048212 clr.b d0 */
        r->d[0] = set_word(r->d[0], d0w);
        uprod = (uint32_t)d0w * (uint32_t)d2w;                  /* 0x048214 mulu.w d0, d2 */
        r->d[2] = 0u - uprod;                                   /* 0x048216 neg.l d2 */
    } else {                                                    /* 0x04821A (no capture reaches it yet, not counted) */
        d3w = (uint16_t)(0u - d3w);                             /* 0x04821A neg.w d3 */
        d3w = (uint16_t)(d3w - 1u);                             /* 0x04821C subq.w #$1, d3 */
        d3w = (uint16_t)(d3w + d3w);                            /* 0x04821E add.w d3, d3 */
        d1b = (uint8_t)((uint8_t)d4 - 0x80u);                   /* 0x048220 move.b d4, d1 ; 0x048222 subi.b #$80, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        d1w = (uint16_t)((uint16_t)r->d[1] << 8);               /* 0x048226 asl.w #$8, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        prod = (int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w;   /* 0x048228 muls.w d1, d3 */
        r->d[3] = (uint32_t)prod;
        d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x04822A add.w $481e6(pc, d0.w*2), d2 */
        d0w = (uint16_t)(d4 & 0xFF00u);                         /* 0x04822E move.w d4, d0 ; 0x048230 clr.b d0 */
        r->d[0] = set_word(r->d[0], d0w);
        uprod = (uint32_t)d0w * (uint32_t)d2w;                  /* 0x048232 mulu.w d0, d2 */
        r->d[2] = uprod;
    }
    r->a[7] += 4u;                                              /* 0x048218 / 0x048234 rts */
}

/* 0x048246: select layer address from 0x048236[D4>>16] + (A5-0x7EF8) and queue DMA */
static int sKk_048246(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint16_t d0w = (uint16_t)(d4 >> 16);                        /* 0x048246 move.l d4, d0 ; 0x048248 swap d0 */
    uint32_t a1 = rd32(m, 0x00048236u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x04824A movea.l $48236(pc, d0.w*4), a1 */
    uint32_t tbl;

    r->d[0] = (d4 >> 16) | (d4 << 16);
    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04824E adda.w -$7ef8(a5), a1 */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], (uint16_t)d4);                  /* 0x048252 move.w d4, d1 */
    r->d[0] = 0x000100DFu;                                      /* 0x048260/04826A/048274 move.l #$100df, d0 */
    if (d0w == 1u) {                                            /* 0x048254..048258 (no capture reaches it yet, not counted) */
        tbl = 0x00002DBAu;                                      /* 0x048270 jmp $2d10.w (no capture reaches it yet, not counted) */
    } else if (d0w == 3u) {                                     /* 0x04825A..04825E (no capture reaches it yet, not counted) */
        tbl = 0x00002DCEu;                                      /* 0x04827A jmp $2d1e.w (no capture reaches it yet, not counted) */
    } else {                                                    /* 0x04821A (no capture reaches it yet, not counted) */
        tbl = 0x00002DE2u;                                      /* 0x048266 jmp $2cce.w */
    }
    return sKk_002CCE(m, r, tbl);
}

int Kk_0560BE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0560F6u) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x0560F6 rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000560BEu: goto L_0560BE;
    case 0x000560C8u: goto L_0560C8;
    default: return -1;
    }

L_0560BE:
    r->d[5] = 0u;                                               /* 0x0560BE moveq #$0, d5 */

L_0560C0:
    push_word(m, r, 0x0001u);                                   /* 0x0560C0 move.w #$1, -(a7) */
    push_long(m, r, 0x000560C8u);                               /* 0x0560C4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0560C8:
    r->a[7] += 2u;                                              /* 0x0560C8 addq.l #$2, a7 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 8u);/* 0x0560CA addq.b #$8, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 0xF000u)); /* 0x0560CC addi.w #$f000, d5 */
    r->d[4] = (uint16_t)r->d[5];                                /* 0x0560D0 moveq #$0, d4 ; 0x0560D2 add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0099u);                       /* 0x0560D4 move.w #$99, d2 */
    r->d[3] = set_word(r->d[3], 0x0080u);                       /* 0x0560D8 move.w #$80, d3 */
    push_long(m, r, 0x000560E2u);                               /* 0x0560DC jsr $481ee.l */
    sKk_0481EE(m, r);
    push_long(m, r, 0x000560E8u);                               /* 0x0560E2 jsr $48246.l */
    sKk_048246(m, r);
    wr32(m, a5 - 0x7EE4u, r->d[2]);                             /* 0x0560E8 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                             /* 0x0560EC move.l d3, -$7eec(a5) */
    if ((uint8_t)r->d[5] < 0x80u) {                             /* 0x0560F0 cmpi.b #$80, d5 ; 0x0560F4 bcs.b $560c0 */
        goto L_0560C0;
    }
    r->pc = 0x000560F6u;                                        /* Stop before the return instruction. */
    return 0;
}
