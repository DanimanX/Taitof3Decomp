/* ROM 0x02A618: debug input toggle/command check gated by A5+0x13CB (reads fighter input buffers via 0x02A5A2). */
#include "kk_auto.h"

/* ROM 0x02A5A2: pack active-low/edge input bytes from (A2+0x116) and (A2+0x11A) into D0 (high word = masked edge, low word = inverted held) and D1.w. */
static int sKk_02A5A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + 0x116u);                           /* 0x02A5A2 movea.l $116(a2),a0 */
    uint32_t a1 = rd32(m, a2 + 0x11Au);                           /* 0x02A5A6 movea.l $11a(a2),a1 */
    uint16_t d1w = (uint16_t)(((uint16_t)rd8(m, a1) << 8) | rd8(m, a0)); /* 0x02A5AA..0x02A5AE */
    uint16_t d0_hi = (uint16_t)(~(((uint16_t)rd8(m, a1 + 1u) << 8) | rd8(m, a0 + 1u))) & d1w; /* 0x02A5B0..0x02A5BC */
    uint16_t d0_lo = (uint16_t)(~(((uint16_t)rd8(m, a1 + 1u) << 8) | rd8(m, a0 + 1u)));       /* 0x02A5C0..0x02A5CA */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = ((uint32_t)d0_hi << 16) | d0_lo;                     /* 0x02A5BE swap d0 */
    r->a[7] += 4u;                                                 /* 0x02A5CC rts */
    return 0;
}

int Kk_02A618(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2];
    uint32_t d0, d1;

    if (rd8(m, r->a[5] + 0x13CBu) == 0u) {                         /* 0x02A618..0x02A61C tst.b $13cb(a5) ; bne.b $2a620 */
        r->a[7] = sp + 4u;                                         /* 0x02A61E rts */
        return 0;
    }

    r->a[7] = sp - 16u;                                            /* 0x02A620 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    push_long(m, r, 0x0002A628u);                                  /* 0x02A624 jsr $2a5a2(pc) */
    if (sKk_02A5A2(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0002A65Au);                                  /* 0x02A628 pea.l $2a65a(pc) */
    d0 = r->d[0];
    d1 = set_word(r->d[1], (uint16_t)(((uint16_t)d0 ^ 0x0070u) & 0x0070u)); /* 0x02A62C..0x02A632 */
    r->d[1] = d1;
    if ((uint16_t)d1 == 0u) {                                      /* 0x02A636 beq.w $2a6a4 */
        return -1;                                                 /* 0x02A6A4 (no capture reaches it yet, not counted) */
    }

    d1 = set_word(d1, (uint16_t)(((uint16_t)d0 ^ 0x0700u) & 0x0700u)); /* 0x02A63A..0x02A640 */
    r->d[1] = d1;
    if ((uint16_t)d1 == 0u) {                                      /* 0x02A644 beq.w $2a6b4 */
        return -1;                                                 /* 0x02A6B4 (no capture reaches it yet, not counted) */
    }

    if ((d0 & (1u << 20)) != 0u) {                                 /* 0x02A648..0x02A64C btst.b #$14,d0 ; bne.w $2a660 */
        wr8(m, a2 + 0x113u, (uint8_t)~rd8(m, a2 + 0x113u));        /* 0x02A660 not.b $113(a2) */
        wr8(m, a2 + 0x112u, (uint8_t)~rd8(m, a2 + 0x112u));        /* 0x02A664 not.b $112(a2) */
    } else if ((d0 & (1u << 23)) != 0u) {                          /* 0x02A650..0x02A654 btst.b #$17,d0 ; bne.w $2a664 */
        wr8(m, a2 + 0x112u, (uint8_t)~rd8(m, a2 + 0x112u));        /* 0x02A664 not.b $112(a2) */
    }

    r->a[7] += 4u;                                                 /* 0x02A658 / 0x02A668 rts -> 0x02A65A */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x02A65A movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x02A65E rts */
    return 0;
}
