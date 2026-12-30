/* ROM 0x0B2234: clear A1 header bytes and spawn 3 particle slots from ROM table 0x0B22A0 indexed by RNG 0x000F1E. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped word in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    d0 = ((d0 & 0xFFFFu) << 16) | (d0 >> 16);       /* 0x000F30 swap d0 */
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0B2152: increment active particle count 0x41F7B2 and advance slot pointer 0x41F768 by 0x10. */
static int sub_0B2152(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 addi.w #$1, $41f7b2.l */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);          /* 0x0B215A addi.l #$10, $41f768.l */
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}

int Pb_0B2234(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1w = rd16(m, a1 + 0x0Cu);             /* 0x0B2234 move.w $c(a1), d1 */
    uint16_t d2w = rd16(m, a1 + 0x0Eu);             /* 0x0B2238 move.w $e(a1), d2 */
    uint16_t idx;
    uint16_t d3w;

    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    wr8(m, a1 + 0u, 0u);                            /* 0x0B223C clr.b (a1) */
    wr8(m, a1 + 1u, 0u);                            /* 0x0B223E clr.b $1(a1) */
    wr8(m, a1 + 2u, 0u);                            /* 0x0B2242 clr.b $2(a1) */

    push_long(m, r, 0x000B224Cu);                   /* 0x0B2246 jsr $f1e.l */
    sub_000F1E(m, r);

    idx = (uint16_t)(r->d[0] & 7u);                 /* 0x0B224C andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], idx);
    a1 = rd32(m, 0x000B22A0u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x0B2250..0x0B2256 lea $b22a0.l, a1 ; movea.l (a1, d0.w*4), a1 */

    d3w = 2u;                                       /* 0x0B225A move.w #$2, d3 */
    for (;;) {
        uint32_t a2 = rd32(m, 0x0041F768u);         /* 0x0B225E movea.l $41f768.l, a2 */
        uint16_t cnt;
        wr8(m, a2 + 0u, 0x80u);                     /* 0x0B2264 move.b #$80, (a2) */
        wr8(m, a2 + 1u, 0u);                        /* 0x0B2268 clr.b $1(a2) */
        wr8(m, a2 + 2u, 0x60u);                     /* 0x0B226C move.b #$60, $2(a2) */
        wr8(m, a2 + 3u, 0u);                        /* 0x0B2272 clr.b $3(a2) */
        wr32(m, a2 + 4u, 0u);                       /* 0x0B2276 clr.l $4(a2) */
        wr32(m, a2 + 8u, 0u);                       /* 0x0B227A clr.l $8(a2) */
        wr16(m, a2 + 12u, d1w);                     /* 0x0B227E move.w d1, $c(a2) */
        wr16(m, a2 + 14u, d2w);                     /* 0x0B2282 move.w d2, $e(a2) */
        wr8(m, a2 + 4u, 0u);                        /* 0x0B2286 clr.b $4(a2) */
        wr8(m, a2 + 5u, 0u);                        /* 0x0B228A clr.b $5(a2) */
        wr8(m, a2 + 8u, rd8(m, a1++));              /* 0x0B228E move.b (a1)+, $8(a2) */
        wr8(m, a2 + 10u, rd8(m, a1++));             /* 0x0B2292 move.b (a1)+, $a(a2) */

        r->a[1] = a1;
        r->a[2] = a2;
        push_long(m, r, 0x000B229Au);               /* 0x0B2296 bsr.w $b2152 */
        sub_0B2152(m, r);

        cnt = (uint16_t)(d3w - 1u);                 /* 0x0B229A dbra d3, $b225e */
        d3w = cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                  /* 0x0B229E rts */
    return 0;
}
