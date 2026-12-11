/* ROM 0x03BBE2: clear flag A4+0x62, initialize debris emitter object at A4 (snapshot pos/vel, fragment slots, initial trig offsets), and fall through to 0x03BCA2. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)idx * 2u)); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)idx * 2u)); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

int Gl_03BBE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint32_t d0, d1, d2;
    int i;

    wr8(m, a4 + 0x62u, 0x00u);                                         /* 0x03BBE2 sf.b $62(a4) */
    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);                 /* 0x03BBE6 bra $3bbec ; 0x03BBEC move.b $41(a4), d0 */
    d0 = set_word(d0, (uint16_t)((d0 & 0x00C0u) + 0x000Au));           /* 0x03BBF0..0x03BBF4 andi/addi */
    wr16(m, a4 + 0x24u, (uint16_t)d0);                                 /* 0x03BBF8 move.w d0, $24(a4) */

    d0 = rd32(m, a4 + 0x08u);                                          /* 0x03BBFC movem.l $8(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x0Cu);
    d2 = rd32(m, a4 + 0x10u);
    wr32(m, a4 + 0x48u, d0);                                           /* 0x03BC02 movem.l d0-d2, $48(a4) */
    wr32(m, a4 + 0x4Cu, d1);
    wr32(m, a4 + 0x50u, d2);

    d0 = rd32(m, a4 + 0x18u);                                          /* 0x03BC08 movem.l $18(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x1Cu);
    d2 = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x28u, d0);                                           /* 0x03BC0E movem.l d0-d2, $28(a4) */
    wr32(m, a4 + 0x2Cu, d1);
    wr32(m, a4 + 0x30u, d2);

    wr16(m, a4 + 0x60u, 0u);                                           /* 0x03BC14..0x03BC16 moveq #0,d0 ; move.w d0,$60(a4) */
    wr16(m, a4 + 0x26u, 0u);                                           /* 0x03BC1A clr.w $26(a4) */

    a3 = a4 + 0x00A0u;                                                 /* 0x03BC1E lea.l $a0(a4), a3 */
    for (i = 0; i < 8; i++) {                                          /* 0x03BC22..0x03BC2C */
        wr32(m, a3, 0xFFFFFFFFu);
        a3 += 0x1Cu;
    }
    r->a[3] = a3;
    r->d[7] = 0x0000FFFFu;

    r->d[0] = 0xFFFFFF00u | rd8(m, a4 + 0x43u);                        /* 0x03BC30 move.b $43(a4), d0 */
    push_long(m, r, 0x03BC3Au);                                        /* 0x03BC34 jsr $9e4e.l */
    sub_9E4E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 3);                            /* 0x03BC3A asr.l #3, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                                 /* 0x03BC3C..0x03BC3E */
    d0 += d1;                                                          /* 0x03BC40 add.l d1, d0 */
    wr32(m, a4 + 0x3Cu, d0);                                           /* 0x03BC42 move.l d0, $3c(a4) */

    r->d[0] = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x43u);                 /* 0x03BC46 move.b $43(a4), d0 */
    push_long(m, r, 0x03BC50u);                                        /* 0x03BC4A jsr $9e5e.l */
    sub_9E5E(m, r);
    d2 = (uint32_t)((int32_t)r->d[0] >> 6);                            /* 0x03BC50..0x03BC52 asr.l #6, d0 ; move.l d0, d2 */

    r->d[0] = (d2 & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);                 /* 0x03BC54 move.b $42(a4), d0 */
    push_long(m, r, 0x03BC5Eu);                                        /* 0x03BC58 jsr $9e5e.l */
    sub_9E5E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 3);                            /* 0x03BC5E asr.l #3, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                                 /* 0x03BC60..0x03BC62 */
    d0 += d1;                                                          /* 0x03BC64 add.l d1, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d0);      /* 0x03BC66 muls.w d2, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);                                 /* 0x03BC68 asr.l #8, d0 */
    wr32(m, a4 + 0x34u, d0);                                           /* 0x03BC6A move.l d0, $34(a4) */

    r->d[0] = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);                 /* 0x03BC6E move.b $42(a4), d0 */
    push_long(m, r, 0x03BC78u);                                        /* 0x03BC72 jsr $9e4e.l */
    sub_9E4E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 3);                            /* 0x03BC78 asr.l #3, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                                 /* 0x03BC7A..0x03BC7C */
    d0 += d1;                                                          /* 0x03BC7E add.l d1, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d0);      /* 0x03BC80 muls.w d2, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);                                 /* 0x03BC82 asr.l #8, d0 */
    wr32(m, a4 + 0x38u, d0);                                           /* 0x03BC84 move.l d0, $38(a4) */

    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x34u) >> 4);                /* 0x03BC88..0x03BC92 movem.l $34(a4), d0-d2 ; asr.l #4 */
    d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x38u) >> 4);
    d2 = (uint32_t)((int32_t)rd32(m, a4 + 0x3Cu) >> 4);
    wr32(m, a4 + 0x70u, d0);                                           /* 0x03BC94 movem.l d0-d2, $70(a4) */
    wr32(m, a4 + 0x74u, d1);
    wr32(m, a4 + 0x78u, d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    wr32(m, a4 + 0x04u, 0x0003BCA2u);                                  /* 0x03BC9A move.l #$3bca2, $4(a4) */
    return Gl_03BCA2(m, r);                                            /* fall through to 0x03BCA2 */
}
