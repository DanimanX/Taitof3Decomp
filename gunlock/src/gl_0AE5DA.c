/* ROM 0x0AE5DA: set object callback 0x0AE60C, trigger sound command 0x6D via 0x0B563E, and reset scroll/fade globals at 0x4000B0..0x4000D3. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy staged packet at A5+0x7122 into DPRAM ring buffer at A1+D1 (mod 0x400). */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x7122u;            /* 0x0B55EA lea.l $7122(a5), a2 */
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = rd8(m, a2++);                 /* 0x0B55EE..0x0B55F0 moveq #0,d0 ; move.b (a2)+,d0 */

    wr8(m, a1 + (uint32_t)(int16_t)d1, (uint8_t)d0); /* 0x0B55F2 move.b d0, (a1, d1.w) */
    d0 = (uint16_t)(d0 - 1u);                   /* 0x0B55F6 subq.w #1, d0 */
    d1 = (uint16_t)((d1 + 1u) & 0x03FFu);       /* 0x0B55F8..0x0B5600 */
    while (d0-- != 0u) {                        /* 0x0B5604 dbra d0, $b55fa */
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++)); /* 0x0B55FA */
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);   /* 0x0B55FE..0x0B5600 */
    }
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x0B5608 rts */
    return 0;
}

/* ROM 0x0B5698: sound command handler 0 (channel track/volume setup via 0x0B55EA). */
static int sGl_0B5698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);                    /* 0x0B5698..0x0B569A */

    r->d[0] = (uint32_t)ch;
    if ((ch & 0x80u) != 0u) {                   /* 0x0B569C bmi.b $b56c8 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 + 0x70A2u + (uint32_t)ch, ch);    /* 0x0B569E..0x0B56A2 */
    wr16(m, a5 + 0x7122u, 0x0381u);             /* 0x0B56A6..0x0B56AA */
    wr8(m, a5 + 0x7124u, ch);                   /* 0x0B56AE */
    push_long(m, r, 0x000B56B4u);               /* 0x0B56B0 bsr.w $b55ea */
    sGl_0B55EA(m, r);

    wr16(m, a5 + 0x7122u, 0x0486u);             /* 0x0B56B4..0x0B56B8 */
    wr8(m, a5 + 0x7124u, ch);                   /* 0x0B56BC */
    wr8(m, a5 + 0x7125u, rd8(m, a0 + 1u));      /* 0x0B56BE */
    push_long(m, r, 0x000B56C6u);               /* 0x0B56C2 bsr.w $b55ea */
    sGl_0B55EA(m, r);

    r->a[7] += 4u;                              /* 0x0B56C6 rts */
    return 0;
}

/* ROM 0x0B563E: guard on A5-0x7F5C and dispatch sound command word at SP+4 via 0x0B5644. */
static int sGl_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t svd0 = r->d[0], svd1 = r->d[1], svd2 = r->d[2];
    uint32_t sva0 = r->a[0], sva1 = r->a[1], sva2 = r->a[2];
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) { /* 0x0B563E..0x0B5642 tst.b -$7f5c(a5) ; bmi.b $b563c */
        /* 0x0B563C (no capture reaches it yet, not counted) */
        r->a[7] = sp + 4u;
        return 0;
    }

    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2); /* 0x0B5644 movem.l */
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) goto out;   /* 0x0B5648 (no capture reaches it yet, not counted) */
    cmd = (int16_t)rd16(m, sp + 4u);            /* 0x0B564E move.w $1c(a7), d0 */
    if (cmd < 0) goto out;                      /* 0x0B5652 (no capture reaches it yet, not counted) */
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);    /* 0x0B5654 */
    if (cmd > max_cmd) goto out;                /* 0x0B565A (no capture reaches it yet, not counted) */

    a1 = 0x00C00000u;                           /* 0x0B565E */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664..0x0B5668 */
    a0 = rd32(m, a5 + 0x709Cu);                 /* 0x0B566A */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4)); /* 0x0B566E */
    op = rd8(m, a0++);                          /* 0x0B5674 */
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u); /* 0x0B5676 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);               /* 0x0B567E jsr $b568e(pc, d0.w) */
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B5698u) {
        if (sGl_0B5698(m, r) < 0)
            return -1;
    } else {
        return -1;                              /* 0x0B568E+off (no capture reaches it yet, not counted) */
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                   /* 0x0B5682 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1);                   /* 0x0B5684 */

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2; /* 0x0B5688 movem.l (a7)+ */
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;                          /* 0x0B568C rts */
    return 0;
}

int Gl_0AE5DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 4u, 0x000AE60Cu);              /* 0x0AE5DA move.l #$ae60c, $4(a4) */
    push_word(m, r, 0x006Du);                   /* 0x0AE5E2 move.w #$6d, -(a7) */
    push_long(m, r, 0x000AE5ECu);               /* 0x0AE5E6 jsr $b563e.l */
    if (sGl_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;                              /* 0x0AE5EC addq.l #$2, a7 */
    wr32(m, 0x004000B4u, 0u);                   /* 0x0AE5EE clr.l $4000b4.l */
    wr32(m, 0x004000B0u, 0u);                   /* 0x0AE5F4 clr.l $4000b0.l */
    wr8(m, 0x004000CEu, 0x70u);                 /* 0x0AE5FA move.b #$70, $4000ce.l */
    wr8(m, 0x004000D3u, 0x00u);                 /* 0x0AE602 move.b #$0, $4000d3.l */
    r->a[7] += 4u;                              /* 0x0AE60A rts */
    return 0;
}
