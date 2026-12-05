/* ROM 0x0EA906: dump the 8 sound-driver slot lines: 0x0EA8F6 clears the 8
 * words at A5-0x7E7E to 0x60, then for D7 = 1..8 the "cursor" of the record
 * list (A5-0x7E82 through A6-0xA, stepping 0xE per line) is printed through
 * 0x0EA8AE. Both A6-0xA and D7 are saved and restored. */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC (index = low 7 bits of the dc.w $A0xx). */
static int sLineA(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    uint32_t frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                   /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                    /* 0x0EA2D4 jsr handler */
    if (handler(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                        /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EA8F6: fill the 8 words at A5-0x7E7E with 0x60. */
static void s_0EA8F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7E7Eu;
    uint16_t d7 = 7u;

    r->a[0] = a0;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    for (;;) {                                       /* 0x0EA8FC move.w #$60,(a0)+ ; dbra */
        wr16(m, a0, 0x0060u);
        a0 += 2u;
        r->a[0] = a0;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 4u;                                   /* 0x0EA904 rts */
}

/* ROM 0x0EA8AE: one sound-slot line. Line-A 0xA00D (0x0EE83C cursor) with the
 * position of the records at A6+8 and A6-0xA from 0x0EC830 (D0 += 0xD, D1 =
 * row), then Line-A 0xA00E (0x0EE478): "--" when the record's first byte is
 * >= 2, else "%2.2x" with the word A5-0x7E80+D7*2. */
static int s_0EA8AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;
    uint32_t a0;

    push_long(m, r, r->d[7]);                        /* 0x0EA8AE move.l d7,-(a7) */
    push_long(m, r, 0x0000EA8B4u);                   /* 0x0EA8B0 bsr.w $ec830 */
    Bb_0EC830(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x000Du); /* 0x0EA8B4 */
    push_word(m, r, (uint16_t)r->d[0]);              /* 0x0EA8B8 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);              /* 0x0EA8BA move.w d1,-(a7) */
    if (sLineA(m, r, 0x0000EA8C0u, Bb_0EE83C) < 0)   /* 0x0EA8BC dc.w $a00d */
        return -1;
    r->a[7] += 4u;                                   /* 0x0EA8C0 addq.l #$4,a7 */
    r->d[7] = rd32(m, r->a[7]);                      /* 0x0EA8C2 move.l (a7)+,d7 */
    r->a[7] += 4u;
    d7 = (uint16_t)r->d[7];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA8C4 */
    r->a[0] = rd32(m, a5 - 0x7348u);                 /* 0x0EA8C8 */
    a0 = r->a[0];
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x0EA8CC */
    r->a[0] = a0;
    if ((int8_t)rd8(m, a0) < 2) {                    /* 0x0EA8D0 cmpi.b #2,(a0) ; blt */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a5 - 0x7E80u + (uint32_t)d7 * 2u); /* 0x0EA8E2 */
        push_long(m, r, r->d[6]);                    /* 0x0EA8E8 move.l d6,-(a7) */
        push_long(m, r, 0x0000EA982u);               /* 0x0EA8EA pea.l $ea982(pc) "%2.2x" */
        if (sLineA(m, r, 0x0000EA8F2u, Bb_0EE478) < 0) /* 0x0EA8EE dc.w $a00e */
            return -1;
        r->a[7] += 8u;                               /* 0x0EA8F2 addq.l #$8,a7 */
    } else {
        push_long(m, r, 0x0000EA988u);               /* 0x0EA8D6 pea.l $ea988(pc) "--" */
        if (sLineA(m, r, 0x0000EA8E0u, Bb_0EE478) < 0) /* 0x0EA8DA dc.w $a00e */
            return -1;
        r->a[7] += 4u;                               /* 0x0EA8DE addq.l #$4,a7 */
    }
    r->a[7] += 4u;                                   /* rts */
    return 0;
}

int Bb_0EA906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t sv_d7 = r->d[7];
    uint32_t sv_list = rd32(m, a6 - 0x0Au);
    static const uint32_t ret[8] = { 0x0000EA918u, 0x0000EA924u, 0x0000EA930u,
                                     0x0000EA93Eu, 0x0000EA94Cu, 0x0000EA95Au,
                                     0x0000EA968u, 0x0000EA976u };
    unsigned i;

    push_long(m, r, 0x0000EA908u);                   /* 0x0EA906 bsr.b $ea8f6 */
    s_0EA8F6(m, r);
    push_long(m, r, sv_list);                        /* 0x0EA908 move.l -$a(a6),-(a7) */
    push_long(m, r, sv_d7);                          /* 0x0EA90C move.l d7,-(a7) */
    r->d[7] = 1u;                                    /* 0x0EA90E moveq #$1,d7 */
    wr32(m, a6 - 0x0Au, 0x000EA758u);                /* 0x0EA910 move.l #$ea758,-$a(a6) */
    for (i = 0; i < 8u; i++) {
        if (i != 0u) {
            r->d[7] = (uint32_t)(i + 1u);            /* 0x0EA91A .. 0x0EA96C moveq #$n,d7 */
            wr32(m, a6 - 0x0Au, rd32(m, a6 - 0x0Au) + 0x0Eu); /* addi.l #$e,-$a(a6) */
        }
        push_long(m, r, ret[i]);                     /* bsr.w $ea8ae */
        if (s_0EA8AE(m, r) < 0)
            return -1;
    }
    r->d[7] = rd32(m, r->a[7]);                      /* 0x0EA97A move.l (a7)+,d7 */
    r->a[7] += 4u;
    wr32(m, a6 - 0x0Au, rd32(m, r->a[7]));           /* 0x0EA97C move.l (a7)+,-$a(a6) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 0x0EA980 rts */
    return 0;
}
