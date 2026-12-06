/* ROM 0x0CD7A0: initialize enemy/boss slot A6 with palette group 3 (0x01BC70), timers (0x0C95AA), and mode 1 (0x01BE54).
 * Fixed (stack compare): D0 must hold the ROM's value at the 0x01BE54 call (lsr.w result 0x1E); the callee's movem save showed it stale.
 */
#include "bb_auto.h"

/* ROM 0x01BC70: return cached palette slot for group SP+4, or 0 if cache is full. */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group = rd16(m, sp + 4u);
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */

    if (slot == 0u) {                          /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u) /* 0x01BC80-0x01BC8A */
            return -1;                         /* 0x01BCC0 Line-A 0xA01F */
        wr16(m, sp + 4u, 0u);                  /* 0x01BCD0 */
    } else {
        wr16(m, sp + 4u, slot);                /* 0x01BCCA */
    }
    r->a[7] += 4u;                             /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: cycle enemy timer tables into +0x7A and +0x78. */
static void h_0C95AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t i1 = rd8(m, a5 + 0x6EC8u), i2 = rd8(m, a5 + 0x6EC9u);
    uint16_t v;

    if ((int8_t)i1 > 0x14) i1 = 0u;            /* 0x0C95B2-0x0C95BA */
    if ((int8_t)i2 > 0x14) i2 = 0u;            /* 0x0C95BE-0x0C95C6 */
    v = rd16(m, 0x000C94F4u + 2u * i1);        /* 0x0C95CA-0x0C95CE */
    if (v & 0x80u) { v = rd16(m, 0x000C94F4u); i1 = 0u; } /* 0x0C95D4-0x0C95DC */
    wr16(m, a6 + 0x7Au, v);                    /* 0x0C95E0 */
    v = rd16(m, 0x000C951Eu + 2u * i2);        /* 0x0C95E4-0x0C95E8 */
    if (v & 0x80u) { v = rd16(m, 0x000C951Eu); i2 = 0u; } /* 0x0C95EE-0x0C95F6 */
    wr16(m, a6 + 0x78u, v);                    /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(i1 + 1u));  /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(i2 + 1u));  /* 0x0C9602 */
    r->a[7] += 4u;                             /* 0x0C9606-0x0C960A */
}

int Bb_0CD7A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], saved_d0 = r->d[0];
    uint16_t slot, seq, t78, t7a;

    push_long(m, r, saved_d0);                 /* 0x0CD7A0 movem.l d0,-(a7) */
    push_long(m, r, 0x000CD8AEu);              /* 0x0CD7A4 pea $cd8ae(pc) */
    push_word(m, r, 3u);                       /* 0x0CD7A8 move.w #$3,-(a7) */
    push_long(m, r, 0x000CD7B2u);              /* 0x0CD7AC jsr $1bc70 */
    if (h_01BC70(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                   /* 0x0CD7B2 */
    r->a[7] += 6u;                             /* 0x0CD7B4 */
    if (slot == 0u) {                          /* 0x0CD7B8-0x0CD7BA */
        wr32(m, a6, 0u);                       /* 0x0CD7BE clr.l (a6) */
        goto out;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)slot);         /* 0x0CD7C4 */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);         /* 0x0CD7C8 */
    wr16(m, a6 + 4u, 0x14u);                   /* 0x0CD7CC */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0CD7D2 */
    seq = rd16(m, a5 + 0x6E7Au);               /* 0x0CD7E4 */
    wr16(m, a6 + 0x12u, (uint16_t)(0x100u + (seq & 0x3Fu))); /* 0x0CD7D8, 0x0CD7EC */
    wr16(m, a6 + 0x18u, 0x7F81u);              /* 0x0CD7DE */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(seq + 2u)); /* 0x0CD7F0 */
    push_long(m, r, 0x000CD7FAu);              /* 0x0CD7F4 jsr $c95aa */
    h_0C95AA(m, r);
    wr16(m, a6 + 0x76u, 0u);                   /* 0x0CD7FA */
    for (uint32_t off = 0x60u; off <= 0x72u; ++off)
        wr8(m, a6 + off, 0u);                  /* 0x0CD7FE-0x0CD84E */
    if ((rd8(m, a6) & 2u) != 0u)               /* 0x0CD852-0x0CD856 */
        wr8(m, a6 + 0x68u, 1u);                /* 0x0CD858 */
    wr8(m, a6 + 0x67u, 0x40u);                 /* 0x0CD85E */
    wr8(m, a6 + 0x6Au, 0x10u);                 /* 0x0CD864 */
    t78 = rd16(m, a6 + 0x78u);                 /* 0x0CD87A */
    wr16(m, a6 + 0x62u, (uint16_t)(t78 << 1)); /* 0x0CD87E-0x0CD880 */
    t7a = rd16(m, a6 + 0x7Au);                 /* 0x0CD884 */
    r->d[0] = set_word(r->d[0], (uint16_t)(t7a << 2)); /* 0x0CD888-0x0CD88A */
    wr16(m, a6 + 0x60u, (uint16_t)(t7a << 2));
    t7a = rd16(m, a6 + 0x7Au);                 /* 0x0CD88E */
    r->d[0] = set_word(r->d[0], (uint16_t)(t7a >> 1)); /* 0x0CD892 */
    wr16(m, a6 + 0x74u, (uint16_t)(t7a >> 1)); /* 0x0CD894 */
    push_long(m, r, a6);                       /* 0x0CD898 */
    push_word(m, r, 1u);                       /* 0x0CD89A */
    push_long(m, r, 0x000CD8A4u);              /* 0x0CD89E jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0CD8A4 */
out:
    r->d[0] = saved_d0;                        /* 0x0CD8A8 movem.l (a7)+,d0 */
    r->a[7] += 8u;                             /* +4 movem +4 rts */
    return 0;
}
