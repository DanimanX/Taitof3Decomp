/* ROM 0x00142C: sound boot/reset timer driven by A5-0x7F5C (< 0 active) and frame counter A5-0x7F5A: clears sound DPRAM at 0, sets initial volume and plays boot sound commands 0/1/2 at 0xB4 (via 0x007530 and 0x0B5644), and clears A5-0x7F5C at >= 0xF0. */
#include "gl_auto.h"

/* ROM 0x007530: compute left/right sound volume pair from A5-0x5D46 / A5-0x5D45 and write to DPRAM 0xC007FA..0xC007FB. */
static int sGl_007530(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b0 = rd8(m, a5 - 0x5D46u);          /* 0x007530 move.b -$5d46(a5), d0 */
    uint8_t b7 = rd8(m, a5 - 0x5D45u);          /* 0x007534 move.b -$5d45(a5), d7 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | b7;

    if (b7 == 0u) {                            /* 0x007538 bne.b $753e */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | b0; /* 0x00753A move.b d0, d7 */
    } else {                                   /* 0x00753E (no capture reaches it yet, not counted) */
        int16_t s0 = (int16_t)(int8_t)b0;
        int16_t s7 = (int16_t)(int8_t)b7;
        int32_t prod = (int32_t)s0 * (int32_t)s7;
        int16_t quot = (int16_t)(prod / 32);
        int16_t rem = (int16_t)(prod % 32);

        r->d[0] = set_word(r->d[0], (uint16_t)s0);
        r->d[7] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
        if (quot < 0) {
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)((uint8_t)quot + b0);
        } else {
            uint8_t nb7 = (uint8_t)(-(int8_t)(uint8_t)quot + (int8_t)b0);
            uint32_t tmp;
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | nb7;
            tmp = r->d[0];
            r->d[0] = r->d[7];
            r->d[7] = tmp;
        }
    }

    wr8(m, 0x00C007FAu, (uint8_t)r->d[0]);     /* 0x007554 move.b d0, $c007fa.l */
    wr8(m, 0x00C007FBu, (uint8_t)r->d[7]);     /* 0x00755A move.b d7, $c007fb.l */
    r->a[7] += 4u;                             /* 0x007560 rts */
    return 0;
}

/* ROM 0x0B57BA: copy byte count bytes from A0 into DPRAM ring buffer at A1+D1 (mod 0x400). */
static int sGl_0B57BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t cnt = rd8(m, a0++);               /* 0x0B57BA..0x0B57BC */

    while (cnt-- != 0u) {                      /* 0x0B57BE..0x0B57CA bra -> dbra d0 */
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a0++)); /* 0x0B57C0 */
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);  /* 0x0B57C4..0x0B57C6 */
    }
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0B57CE rts */
    return 0;
}

/* ROM 0x0B5644: dispatch sound command index (word at SP+4) via pointer table *(A5+0x709C) and jump table 0x0B568E. */
static int sGl_0B5644(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t svd0 = r->d[0], svd1 = r->d[1], svd2 = r->d[2];
    uint32_t sva0 = r->a[0], sva1 = r->a[1], sva2 = r->a[2];
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2); /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) goto out;  /* 0x0B5648 (no capture reaches it yet, not counted) */
    cmd = (int16_t)rd16(m, sp + 4u);           /* 0x0B564E move.w $1c(a7), d0 */
    if (cmd < 0) goto out;                     /* 0x0B5652 (no capture reaches it yet, not counted) */
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);   /* 0x0B5654 */
    if (cmd > max_cmd) goto out;               /* 0x0B565A (no capture reaches it yet, not counted) */

    a1 = 0x00C00000u;                          /* 0x0B565E */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664..0x0B5668 */
    a0 = rd32(m, a5 + 0x709Cu);                /* 0x0B566A */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4)); /* 0x0B566E */
    op = rd8(m, a0++);                         /* 0x0B5674 */
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u); /* 0x0B5676 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);              /* 0x0B567E jsr $b568e(pc, d0.w) */
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B57BAu) {
        sGl_0B57BA(m, r);
    } else {
        return -1;                             /* other jump-table handlers (no capture reaches yet, not counted) */
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                  /* 0x0B5682 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1);                  /* 0x0B5684 */

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2; /* 0x0B5688 movem.l (a7)+ */
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;                         /* 0x0B568C rts */
    return 0;
}

int Gl_00142C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) == 0u) { /* 0x00142C (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                         /* 0x001432 rts */
        return 0;
    }

    d7 = rd16(m, a5 - 0x7F5Au);                /* 0x001434 move.w -$7f5a(a5), d7 */
    r->d[7] = set_word(r->d[7], d7);
    wr16(m, a5 - 0x7F5Au, (uint16_t)(d7 + 1u)); /* 0x001438 */

    if (d7 == 0u) {                            /* 0x00143C..0x00143E (no capture reaches it yet, not counted) */
        uint32_t a0 = 0x00C00000u;
        int i;
        wr8(m, 0x00C00488u, 0xFFu);            /* 0x001450 */
        wr16(m, 0x00C00480u, 0u);              /* 0x001458 */
        wr16(m, 0x00C00482u, 0u);              /* 0x00145E */
        for (i = 0; i < 256; i++) {            /* 0x00146A..0x001472 */
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        r->d[0] = 0u;
        r->d[1] = set_word(r->d[1], 0xFFFFu);
        r->a[0] = a0;
    } else if (d7 == 0x00B4u) {                /* 0x001440..0x001444 */
        push_long(m, r, 0x0000147Eu);          /* 0x001478 jsr $7530.l */
        sGl_007530(m, r);
        push_word(m, r, 0u);                   /* 0x00147E move.w #$0, -(a7) */
        push_long(m, r, 0x00001488u);          /* 0x001482 jsr $b5644.l */
        sGl_0B5644(m, r);
        wr16(m, r->a[7], 1u);                  /* 0x001488 move.w #$1, (a7) */
        push_long(m, r, 0x00001492u);          /* 0x00148C jsr $b5644.l */
        sGl_0B5644(m, r);
        wr16(m, r->a[7], 2u);                  /* 0x001492 move.w #$2, (a7) */
        push_long(m, r, 0x0000149Cu);          /* 0x001496 jsr $b5644.l */
        sGl_0B5644(m, r);
        r->a[7] += 2u;                         /* 0x00149C addq.l #$2, a7 */
    } else if (d7 >= 0x00F0u) {                /* 0x001446..0x00144A (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x7F5Cu, 0u);              /* 0x0014A0 sf.b -$7f5c(a5) */
    }

    r->a[7] += 4u;                             /* 0x00144E / 0x001476 / 0x00149E / 0x0014A4 rts */
    return 0;
}
