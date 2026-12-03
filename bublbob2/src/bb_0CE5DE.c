/* ROM 0x0CE5DE: phase-1 boss tick: clear bit 7 of A6+1, dispatch by A6+0x6C
 * through 0x0CE60E (0x0CE71A / 0x0CE76C / 0x0CE780 / 0x0CE82E), run motion
 * 0x0CE9BC, and advance A5+0x6EFD when A5+0x6EF2 > (signed) A6+0x60. */
#include "bb_auto.h"

/* 0x0CE71A: sync facing A6+0x6E / A6+3 bit 0 from wall flags A6+1 bits 2/3,
 * tick timer A6+0x62, and transition to sub-state 1 on underflow. */
static void h_0CE71A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t;

    if (rd8(m, a6 + 1u) & 0x04u) {              /* 0x0CE71A btst.b #$2,$1(a6) */
        wr8(m, a6 + 0x6Eu, 1u);                 /* 0x0CE722 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CE728 */
        wr8(m, a5 + 0x6EFEu, 1u);               /* 0x0CE72E */
    } else if (rd8(m, a6 + 1u) & 0x08u) {       /* 0x0CE736 btst.b #$3,$1(a6) */
        wr8(m, a6 + 0x6Eu, 0u);                 /* 0x0CE73E */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CE742 */
        wr8(m, a5 + 0x6EFEu, 1u);               /* 0x0CE748 */
    }
    t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);   /* 0x0CE74E subq.w #$1,$62(a6) */
    wr16(m, a6 + 0x62u, t);
    if (t & 0x8000u) {                          /* 0x0CE752 bpl */
        wr16(m, a6 + 0x62u, 0x0060u);           /* 0x0CE754 */
        wr8(m, a6 + 0x6Cu, 1u);                 /* 0x0CE75A */
        wr16(m, a6 + 0x72u, 2u);                /* 0x0CE760 */
        wr32(m, a6 + 0x68u, 0u);                /* 0x0CE766 */
    }
    r->a[7] += 4u;                              /* 0x0CE76A rts */
}

/* 0x0CE76C: on floor hit (A6+2 bit 1), enter sub-state 2 and clear A6+0x74. */
static void h_0CE76C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 0x02u) {              /* 0x0CE76C btst.b #$1,$2(a6) */
        wr8(m, a6 + 0x6Cu, 2u);                 /* 0x0CE774 */
        wr8(m, a6 + 0x74u, 0u);                 /* 0x0CE77A */
    }
    r->a[7] += 4u;                              /* 0x0CE77E rts */
}

/* 0x0CE7AC (sub-step 0): increment A6+0x70; at >= 0x40 advance A6+0x74. */
static void h_0CE7AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t c = (uint8_t)(rd8(m, a6 + 0x70u) + 1u);

    wr8(m, a6 + 0x70u, c);                      /* 0x0CE7AC */
    if ((int8_t)c >= 0x40) {                    /* 0x0CE7B0 cmpi.b #$40 ; blt */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE7B8 */
        wr32(m, a6 + 0x64u, 0u);                /* 0x0CE7BC */
        wr8(m, a5 + 0x6F00u, 0u);               /* 0x0CE7C0 */
    }
    r->a[7] += 4u;                              /* 0x0CE7C4 rts */
}

/* 0x0CE7F4 (sub-step 4): when A5+0x6F00 has bits 2 and 3, clear it and advance A6+0x74. */
static void h_0CE7F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t f = rd8(m, a5 + 0x6F00u);

    if ((f & 0x04u) && (f & 0x08u)) {           /* 0x0CE7F4 / 0x0CE7FC */
        wr8(m, a5 + 0x6F00u, 0u);               /* 0x0CE804 */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE808 */
    }
    r->a[7] += 4u;                              /* 0x0CE80C rts */
}

/* 0x0CE780: dispatch sub-step A6+0x74 via table 0x0CE790 (0..6). */
static void h_0CE780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x74u);

    r->d[0] = d0;                               /* 0x0CE780 moveq #0,d0 ; move.b $74(a6),d0 */
    push_long(m, r, 0x000CE78Cu);               /* 0x0CE786 jsr ([$ce790,pc,d0.w*4]) */
    switch (d0) {
    case 0:
        h_0CE7AC(m, r);
        break;
    case 1:                                     /* 0x0CE7C6 */
        wr8(m, a5 + 0x6F00u, (uint8_t)(rd8(m, a5 + 0x6F00u) | 1u));
        wr16(m, a6 + 0x64u, 0x0078u);
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u));
        r->a[7] += 4u;
        break;
    case 2: {                                   /* 0x0CE7D8 */
        uint16_t t = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);
        wr16(m, a6 + 0x64u, t);
        if (t & 0x8000u) {
            wr8(m, a5 + 0x6F00u, (uint8_t)(rd8(m, a5 + 0x6F00u) | 2u));
            wr32(m, a6 + 0x64u, 0u);
            wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u));
        }
        r->a[7] += 4u;
        break;
    }
    case 3:                                     /* 0x0CE7EE */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u));
        r->a[7] += 4u;
        break;
    case 4:
        h_0CE7F4(m, r);
        break;
    case 5: {                                   /* 0x0CE80E */
        uint8_t b = (uint8_t)(rd8(m, a6 + 0x70u) - 1u);
        wr8(m, a6 + 0x70u, b);
        if (b & 0x80u) {
            wr8(m, a6 + 0x70u, (uint8_t)(b + 1u));
            wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u));
        }
        r->a[7] += 4u;
        break;
    }
    case 6:                                     /* 0x0CE81E */
        wr8(m, a6 + 0x70u, 0u);
        wr8(m, a6 + 0x74u, 0u);
        wr8(m, a6 + 0x6Cu, 3u);
        r->a[7] += 4u;
        break;
    default:
        r->a[7] += 4u;
        break;
    }
    r->a[7] += 4u;                              /* 0x0CE78E rts */
}

/* 0x0CE9BC: move boss by sub-state A6+0x6C via table 0x0CE9CC (0..3). */
static void h_0CE9BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x6Cu);

    r->d[0] = d0;                               /* 0x0CE9BC moveq #0,d0 ; move.b $6c(a6),d0 */
    push_long(m, r, 0x000CE9C8u);               /* 0x0CE9C2 jsr ([$ce9cc,pc,d0.w*4]) */
    switch (d0) {
    case 0: {                                   /* 0x0CE9DC horizontal walk */
        uint32_t mv = r->d[5] << 1;
        r->d[0] = mv;
        if (rd8(m, a6 + 0x6Eu) == 0u)
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + mv);
        else
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - mv);
        r->a[7] += 4u;
        break;
    }
    case 1: {                                   /* 0x0CE9F2 parabolic arc */
        int32_t s = (int32_t)(int16_t)rd16(m, a6 + 0x72u);
        uint32_t step = (uint32_t)(s << 8);
        wr32(m, a6 + 0x68u, rd32(m, a6 + 0x68u) + step);
        wr32(m, a6 + 0x72u, rd32(m, a6 + 0x72u) + step);
        r->d[0] = rd32(m, a6 + 0x68u);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]);
        r->a[7] += 4u;
        break;
    }
    case 2:                                     /* 0x0CEA0E rts */
        r->a[7] += 4u;
        break;
    case 3: {                                   /* 0x0CEA10 rise */
        uint32_t mv = (uint32_t)((int32_t)r->d[5] >> 1);
        r->d[0] = mv;
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - mv);
        r->a[7] += 4u;
        break;
    }
    default:
        r->a[7] += 4u;
        break;
    }
    r->a[7] += 4u;                              /* 0x0CE9CA rts */
}

int Bb_0CE5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x6Cu);
    uint16_t w;

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u)); /* 0x0CE5DE bclr.b #$7,$1(a6) */
    r->d[0] = d0;                               /* 0x0CE5E4 moveq #0,d0 ; move.b $6c(a6),d0 */
    push_long(m, r, 0x000CE5F0u);               /* 0x0CE5EA jsr ([$ce60e,pc,d0.w*4]) */
    switch (d0) {
    case 0: h_0CE71A(m, r); break;
    case 1: h_0CE76C(m, r); break;
    case 2: h_0CE780(m, r); break;
    case 3:                                     /* 0x0CE82E */
        if ((int16_t)rd16(m, a6 + 0x0Au) <= 0x0060)
            wr8(m, a6 + 0x6Cu, 0u);
        r->a[7] += 4u;
        break;
    default:
        r->a[7] += 4u;
        break;
    }

    push_long(m, r, 0x000CE5F6u);               /* 0x0CE5F2 bsr.w $ce9bc */
    h_0CE9BC(m, r);

    w = rd16(m, a5 + 0x6EF2u);                  /* 0x0CE5F6 move.w $6ef2(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w > (int16_t)rd16(m, a6 + 0x60u)) { /* 0x0CE5FA cmp.w $60(a6),d0 ; ble */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0CE600 */
        wr8(m, a5 + 0x6F01u, 0u);               /* 0x0CE604 */
        wr8(m, a5 + 0x6EFDu, (uint8_t)(rd8(m, a5 + 0x6EFDu) + 1u)); /* 0x0CE608 */
    }
    r->a[7] += 4u;                              /* 0x0CE60C rts */
    return 0;
}
