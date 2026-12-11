/* ROM 0x0981A6: final retreat/breakup phase of multi-part enemy: decays X
 * velocity (1/32), eases Y velocity toward A5-0x294C, runs the A4+0x60 sub-part
 * scatter callback (0x0986FA / 0x098786) and 0x098C3E / 0x0992B6 while
 * A4+0x96 > 0, then 0x098C3E / 0x09947E / 0x09A326 until all parts clear. */
#include "gl_auto.h"

/* ROM 0x047DEA: initialize animation header at A3 from tables at 0x047ECC / 0x047EEC. */
static void sGl_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                       /* 0x047DEA */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)(int16_t)(uint16_t)r->d[1] * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu + (uint32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x047DF6 */
    wr32(m, a3 + 0x08u, rd32(m, a0));           /* 0x047DFC */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));           /* 0x047E00 */
    a0 += 2u;
    r->a[0] = a0;
    wr32(m, a3 + 0x04u, a0);                    /* 0x047E04 */
    r->a[7] += 4u;                              /* 0x047E08 rts */
}

/* ROM 0x098786: tick 4 sub-part countdowns A4+0x98[0..3] and detach parts into A4+0x200. */
static void sGl_098786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3 = a4 + 0xC0u;                   /* 0x098786 */
    uint16_t d7 = 0u;                           /* 0x09878A */
    int16_t cnt;

    for (;;) {
        cnt = (int16_t)rd16(m, a4 + 0x98u + (uint32_t)d7 * 2u); /* 0x09878C */
        if (cnt >= 0) {                         /* 0x098792 bmi.w $98860 */
            if (cnt == 0 && (int16_t)rd16(m, a3) >= 0) { /* 0x098796..0x09879C */
                /* 0x0987A0..0x09885A (no capture reaches it yet, not counted) */
                uint32_t a2 = a4 + 0x200u + (uint32_t)d7 * 0x40u;
                uint32_t rng = rd32(m, a5 - 0x7F0Au);
                uint32_t d0, d1;
                uint16_t w;
                wr16(m, a3, 0xFFFFu);
                wr8(m, a2, 1u);
                rng = (rng >> (d7 & 31u)) | (rng << ((32u - (d7 & 31u)) & 31u));
                wr8(m, a2 + 1u, (uint8_t)((rng & 7u) + 0x20u));
                wr16(m, a2 + 2u, rd16(m, a3 + 0x1Eu));
                wr16(m, a2 + 6u, rd16(m, a3 + 0x18u));
                w = (uint16_t)((rd16(m, a3 + 0x16u) + 0x2000u - rd16(m, a2 + 6u)) & 0x3FFFu);
                wr16(m, a2 + 4u, w);
                wr8(m, a2 + 0x0Eu, rd8(m, a3 + 0x45u));
                w = rd16(m, a3 + 0x1Au);
                wr16(m, a2 + 8u, w);
                wr16(m, a2 + 0x0Au, rd16(m, 0x0009A454u + (uint32_t)d7 * 2u));
                wr32(m, a2 + 0x10u, rd32(m, a4 + 0x18u));
                wr32(m, a2 + 0x14u, rd32(m, a4 + 0x1Cu));
                d0 = rd32(m, a3 + 0x30u) + rd32(m, a4 + 0x08u) + rd32(m, 0x00099520u + (uint32_t)d7 * 8u);
                d1 = rd32(m, a3 + 0x34u) + rd32(m, a4 + 0x0Cu) + rd32(m, 0x00099524u + (uint32_t)d7 * 8u);
                wr32(m, a2 + 0x18u, d0);
                wr32(m, a2 + 0x1Cu, d1);
                wr32(m, a2 + 0x20u, 0u);
                wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x14u));
                r->d[6] = set_word(r->d[6], 0x0040u);
                r->d[0] = d0;
                r->d[1] = d1;
                r->a[2] = a2;
                if (rd16(m, a4 + 0x94u) == 0u) {
                    r->d[0] = set_word(r->d[0], 0u);
                    r->d[1] = set_word(r->d[1], 6u);
                    push_long(m, r, a3);
                    r->a[3] = a2 + 0x30u;
                    push_long(m, r, 0x00098850u);
                    sGl_047DEA(m, r);
                    a3 = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                } else {
                    wr8(m, a2 + 1u, 5u);
                }
            }
            wr16(m, a4 + 0x98u + (uint32_t)d7 * 2u, (uint16_t)(cnt - 1)); /* 0x09885A */
        }
        a3 += 0x50u;                            /* 0x098860 */
        d7++;                                   /* 0x098864 */
        if (d7 == 4u) break;                    /* 0x098866..0x09886A */
    }
    r->a[3] = a3;
    r->d[7] = d7;
    r->a[7] += 4u;                              /* 0x09886E rts */
}

/* ROM 0x0986FA: randomize part breakup delays A4+0x98[0..3] and run 0x098786. */
static void sGl_0986FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0x00010203u;                  /* 0x0986FA */
    uint32_t d1 = rd32(m, a5 - 0x7F0Au);        /* 0x098700 */
    uint16_t d2 = (uint16_t)(d1 & 7u);          /* 0x098704..0x098706 */
    uint16_t d3;
    uint16_t d7;
    int i;
    static const uint16_t step_add[4] = { 0u, 0x19u, 0x14u, 0x19u };

    for (;;) {
        d0 = (d0 >> 8) | (d0 << 24);            /* 0x09870A ror.l #8, d0 */
        if (d2 == 0u) break;                    /* 0x09870C dbra d2 */
        d2--;
    }
    if ((d1 & 8u) == 0u) {                      /* 0x098710..0x098714 */
        d0 = (d0 << 16) | (d0 >> 16);           /* 0x098716 swap d0 */
    }
    d3 = 0x000Au;                               /* 0x098718 */
    for (i = 0; i < 4; i++) {
        d3 = (uint16_t)(d3 + step_add[i]);
        d1 = (d1 >> 3) | (d1 << 29);            /* ror.l #3, d1 */
        d7 = (uint16_t)(d0 & 0xFFu);
        d3 = (uint16_t)(d3 + (uint16_t)(d1 & 3u));
        wr16(m, a4 + 0x98u + (uint32_t)d7 * 2u, d3);
        if (i < 3) d0 >>= 8;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(d1 & 3u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    wr32(m, a4 + 0x60u, 0x00098786u);           /* 0x09877E */
    sGl_098786(m, r);                           /* fall through to 0x098786 */
}

/* ROM 0x09A326: return D0 = 1 if any sub-part in A4+0xC0 or detached part in A4+0x200 is active. */
static void sGl_09A326(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0xC0u;                   /* 0x09A326 */
    uint16_t d0 = 0u;                           /* 0x09A32A */
    uint16_t d1 = 3u;                           /* 0x09A32C */

    for (;;) {
        if (rd16(m, a3) == 2u) d0++;            /* 0x09A330..0x09A336 */
        a3 += 0x50u;                            /* 0x09A338 */
        if (d1 == 0u) break;                    /* 0x09A33C dbra d1 */
        d1--;
    }
    if (d0 == 0u) {                             /* 0x09A340..0x09A342 */
        a3 = a4 + 0x200u;                       /* 0x09A344 */
        d1 = 3u;                                /* 0x09A34A */
        for (;;) {
            if (rd8(m, a3) != 0u) d0++;         /* 0x09A34E..0x09A352 */
            a3 += 0x40u;                        /* 0x09A354 */
            if (d1 == 0u) break;                /* 0x09A358 dbra d1 */
            d1--;
        }
    }
    r->a[3] = a3;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[0] = (d0 != 0u) ? 1u : 0u;             /* 0x09A35C..0x09A364 */
    r->a[7] += 4u;                              /* 0x09A362 / 0x09A366 rts */
}

int Gl_0981A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x18u);                   /* 0x0981A6 */
    d1 = (uint32_t)((int32_t)d0 >> 5);          /* 0x0981AA..0x0981AC */
    d0 -= d1;                                   /* 0x0981AE */
    wr32(m, a4 + 0x18u, d0);                    /* 0x0981B0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0981B4 */

    d0 = rd32(m, a5 - 0x294Cu) - rd32(m, a4 + 0x1Cu); /* 0x0981B8..0x0981BC */
    d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x0981C0 */
    d0 = (uint32_t)((int32_t)d0 >> 1);          /* 0x0981C2 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0); /* 0x0981C4 */
    d0 = rd32(m, a4 + 0x1Cu);                   /* 0x0981C8 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x0981CC */

    r->d[0] = d0;
    r->d[1] = d1;

    if (rd16(m, a4 + 0x96u) != 0u) {            /* 0x0981D0..0x0981D4 */
        uint32_t cb = rd32(m, a4 + 0x60u);      /* 0x0981D6 */
        r->a[0] = cb;
        push_long(m, r, 0x000981DCu);           /* 0x0981DA jsr (a0) */
        if (cb == 0x000986FAu) {
            sGl_0986FA(m, r);
        } else if (cb == 0x00098786u) {
            /* 0x098786 direct callback */
            sGl_098786(m, r);
        } else {
            return -1;
        }
        push_long(m, r, 0x000981E0u);           /* 0x0981DC jsr $98c3e(pc) */
        if (Gl_098C3E(m, r) < 0) return -1;
        push_long(m, r, 0x000981E4u);           /* 0x0981E0 jsr $992b6(pc) */
        if (Gl_0992B6(m, r) < 0) return -1;
        wr16(m, a4 + 0x96u, (uint16_t)(rd16(m, a4 + 0x96u) - 1u)); /* 0x0981E4 */
        r->a[7] += 4u;                          /* 0x0981E8 rts */
        return 0;
    }

    push_long(m, r, 0x000981EEu);               /* 0x0981EA jsr $98c3e(pc) */
    if (Gl_098C3E(m, r) < 0) return -1;
    push_long(m, r, 0x000981F2u);               /* 0x0981EE jsr $9947e(pc) */
    if (Gl_09947E(m, r) < 0) return -1;
    push_long(m, r, 0x000981F6u);               /* 0x0981F2 jsr $9a326(pc) */
    sGl_09A326(m, r);
    if (r->d[0] == 0u) {                        /* 0x0981F6 beq.b $981fa */
        wr16(m, a4, 0u);                        /* 0x0981FA clr.w (a4) */
    }
    r->a[7] += 4u;                              /* 0x0981F8 / 0x0981FC rts */
    return 0;
}
