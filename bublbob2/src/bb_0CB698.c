/* ROM 0x0CB698: boss entry phase dispatcher (states 0..4 at +0x74) with
 * two ticks of the palette/flash fade counter (+0x10).
 * Stack fix: 0x0BDC16's movem.l d0-d4/a0-a2 save is written before the call. */
#include "bb_auto.h"

/* ROM 0x0CB6E6: initialize the spiral movement timer (+0x70 = 0x3C),
 * flash counter (+0x10 = 0xFFFF), clear velocity (+0x68/+0x6C), and advance +0x74. */
static void h_0CB6E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 0x10u, 0xFFFFu);              /* 0x0CB6E6 */
    wr16(m, a6 + 0x70u, 0x003Cu);              /* 0x0CB6EC */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0CB6F2 */
    wr32(m, a6 + 0x6Cu, 0u);                   /* 0x0CB6F6 */
    wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CB6FA */
    r->a[7] += 4u;                             /* 0x0CB6FE rts */
}

/* ROM 0x0CB6D6: decrement both bytes of +0x10/+0x11 while +0x10.w is nonzero. */
static void h_0CB6D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd16(m, a6 + 0x10u) != 0u) {           /* 0x0CB6D6 tst.w ; beq */
        wr8(m, a6 + 0x10u, (uint8_t)(rd8(m, a6 + 0x10u) - 1u)); /* 0x0CB6DC */
        wr8(m, a6 + 0x11u, (uint8_t)(rd8(m, a6 + 0x11u) - 1u)); /* 0x0CB6E0 */
    }
    r->a[7] += 4u;                             /* 0x0CB6E4 rts */
}

/* Accelerate toward fixed target (tx, ty), integrate position, and clamp
 * the velocity words (+0x68.w/+0x6C.w) to [min_v, max_v] (word-only store). */
static int steer_toward(const f3mem_t *m, f3regs_t *r, uint32_t tx, uint32_t ty,
                        int16_t min_v, int16_t max_v, uint32_t ret1, uint32_t ret2)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w;
    uint32_t d0, d1;

    r->d[0] = 0u;                              /* moveq #0,d0 */
    r->a[7] -= 4u; wr32(m, r->a[7], tx);
    r->a[7] -= 4u; wr32(m, r->a[7], ty);
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 6u));
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 0x0Au));
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);
    push_long(m, r, ret1);                     /* jsr 0x0BDC16 */
    wr32(m, r->a[7] - 32u, r->d[0]);           /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, r->a[7] - 28u, r->d[1]);
    wr32(m, r->a[7] - 24u, r->d[2]);
    wr32(m, r->a[7] - 20u, r->d[3]);
    wr32(m, r->a[7] - 16u, r->d[4]);
    wr32(m, r->a[7] - 12u, r->a[0]);
    wr32(m, r->a[7] -  8u, r->a[1]);
    wr32(m, r->a[7] -  4u, r->a[2]);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0w = rd16(m, r->a[7] + 4u);
    r->a[7] += 0x16u;
    d0w = (uint16_t)(d0w >> 8);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;

    r->a[7] -= 2u; wr16(m, r->a[7], d0w);
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0020u);
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);
    push_long(m, r, ret2);                     /* jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);
    d1 = rd32(m, r->a[7]);
    r->a[7] += 0x0Cu;
    wr32(m, a6 + 0x68u, rd32(m, a6 + 0x68u) + d0);
    wr32(m, a6 + 0x6Cu, rd32(m, a6 + 0x6Cu) + d1);
    d0 = rd32(m, a6 + 0x68u);
    d1 = rd32(m, a6 + 0x6Cu);
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1);

    {
        int16_t vx = (int16_t)rd16(m, a6 + 0x68u);
        if (vx < 0) {
            if (vx <= min_v)
                wr16(m, a6 + 0x68u, (uint16_t)min_v);
        } else if (vx >= max_v) {
            /* 0x0CB918/0x0CB920: max_v check is 8 while clamp value is 3 in state 3 */
            wr16(m, a6 + 0x68u, (uint16_t)(max_v == 8 && min_v == -3 ? 3 : max_v));
        }
    }
    {
        int16_t vy = (int16_t)rd16(m, a6 + 0x6Cu);
        if (vy < 0) {
            if (vy <= min_v)
                wr16(m, a6 + 0x6Cu, (uint16_t)min_v);
        } else {
            int16_t lim = (min_v == -3) ? 3 : max_v;
            if (vy >= lim)
                wr16(m, a6 + 0x6Cu, (uint16_t)lim);
        }
    }
    return 0;
}

static int h_0CB700(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);

    wr16(m, a6 + 0x70u, t);                    /* 0x0CB700 subq.w #1,$70(a6) ; bpl */
    if (t & 0x8000u) {
        wr16(m, a6 + 0x70u, 0x001Eu);          /* 0x0CB706 */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CB70C */
    }
    if (steer_toward(m, r, 0x00500000u, 0x00D00000u, -8, 8, 0x000CB736u, 0x000CB758u) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CB7C2 rts */
    return 0;
}

static int h_0CB7C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);

    wr16(m, a6 + 0x70u, t);                    /* 0x0CB7C4 subq.w #1,$70(a6) ; bpl */
    if (t & 0x8000u) {
        wr16(m, a6 + 0x70u, 0x005Au);          /* 0x0CB7CA */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CB7D0 */
    }
    if (steer_toward(m, r, 0x01300000u, 0x00D00000u, -8, 8, 0x000CB7FAu, 0x000CB81Cu) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CB886 rts */
    return 0;
}

static int h_0CB888(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);

    wr16(m, a6 + 0x70u, t);                    /* 0x0CB888 subq.w #1,$70(a6) ; bpl */
    if (t & 0x8000u) {
        wr16(m, a6 + 0x70u, 0x001Eu);          /* 0x0CB88E */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CB894 */
    }
    if (steer_toward(m, r, 0x00A00000u, 0x00700000u, -3, 8, 0x000CB8BEu, 0x000CB8E0u) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CB94A rts */
    return 0;
}

static void h_0CB94C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);

    wr16(m, a6 + 0x70u, t);                    /* 0x0CB94C subq.w #1,$70(a6) ; bpl */
    if (t & 0x8000u) {
        wr32(m, a6 + 6u, 0x00A00000u);         /* 0x0CB952 */
        wr32(m, a6 + 0x0Au, 0x00700000u);      /* 0x0CB95A */
        wr16(m, a6 + 0x64u, rd16(m, a5 + 0x6EDEu)); /* 0x0CB962 */
        wr8(m, a6 + 0x74u, 0u);                /* 0x0CB968 */
        wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CB96C */
    }
    r->a[7] += 4u;                             /* 0x0CB970 rts */
}

int Bb_0CB698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t st;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CB698 bset #6,$2(a6) */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x40u)); /* 0x0CB69E bset #6,$3(a6) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CB6A4 bset #7,$1(a6) */
    st = rd8(m, a6 + 0x74u);                   /* 0x0CB6AA-0x0CB6AC moveq #0,d0 ; move.b $74(a6),d0 */
    r->d[0] = (uint32_t)st;
    push_long(m, r, 0x000CB6B8u);              /* 0x0CB6B0 jsr ([$cb6c2,pc,d0.w*4]) */
    switch (st) {
    case 0: h_0CB6E6(m, r); break;
    case 1: if (h_0CB700(m, r) < 0) return -1; break;
    case 2: if (h_0CB7C4(m, r) < 0) return -1; break;
    case 3: if (h_0CB888(m, r) < 0) return -1; break;
    case 4: h_0CB94C(m, r); break;
    default: return -1;
    }
    push_long(m, r, 0x000CB6BCu);              /* 0x0CB6B8 bsr.w 0x0CB6D6 */
    h_0CB6D6(m, r);
    push_long(m, r, 0x000CB6C0u);              /* 0x0CB6BC bsr.w 0x0CB6D6 */
    h_0CB6D6(m, r);
    r->a[7] += 4u;                             /* 0x0CB6C0 rts */
    return 0;
}
