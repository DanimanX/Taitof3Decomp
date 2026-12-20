/* ROM 0x043434: task body that uploads the palettes of two fighters (D0, D1 = character/colour words), one frame after being started. */
#include "kk_auto.h"

/* ROM 0x040E46: palette upload 0x0027FA, retrying once per frame while the DMA queue is full.
 * Returns 1 when the task yields. */
static int s40e46_043434(const f3mem_t *m, f3regs_t *r)
{
    int full = 1;
    for (uint32_t i = 0; i < 16u; i++)
        if (rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u)
            full = 0;
    push_long(m, r, 0x00040E4Au);                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0)
        return -1;
    if (!full) {                                   /* 0x040E4A beq.b $40e58 */
        r->a[7] += 4u;                             /* 0x040E58 rts */
        return 0;
    }
    push_word(m, r, 1u);                           /* 0x040E4C (no capture reaches it yet) */
    push_long(m, r, 0x00040E54u);                  /* 0x040E50 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 1;
}

static int upload_043434(const f3mem_t *m, f3regs_t *r, uint32_t desc, uint32_t ret)
{
    r->d[0] = desc;                                /* move.l #desc, d0 */
    push_long(m, r, r->a[0]);                      /* move.l a0, -(a7) */
    push_long(m, r, ret);                          /* jsr $40e46(pc) */
    int res = s40e46_043434(m, r);
    if (res == 0) {
        r->a[0] = rd32(m, r->a[7]);                /* movea.l (a7)+, a0 */
        r->a[7] += 4u;
    }
    return res;
}

/* Second and third palette of one character word; table = 0x043400 or 0x04341A.
 * Returns the table entry (negative: skip the rest). */
static int16_t index_043434(const f3mem_t *m, uint32_t table, uint16_t who)
{
    int16_t x = (int16_t)(int8_t)who;
    return (int16_t)rd16(m, table + (uint32_t)(int32_t)(x * 2));
}

int Kk_043434(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w, v;
    int16_t e;
    int res;

    switch (r->pc) {
    case 0x043434u: goto L_43434;
    case 0x043444u: goto L_43444;
    case 0x0434BEu: goto L_434BE;
    case 0x040E54u: goto L_40E54;
    default: return -1;
    }

L_43434:
    push_long(m, r, r->d[3]);                      /* 0x043434 movem.l d2-d3, -(a7) */
    push_long(m, r, r->d[2]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x043438 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]); /* 0x04343A */
    push_word(m, r, 1u);                           /* 0x04343C */
    push_long(m, r, 0x00043444u);                  /* 0x043440 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_40E54:                                           /* (no capture reaches it yet) */
    return -1;

L_43444:
    r->a[7] += 2u;                                 /* 0x043444 */
    w = (uint16_t)r->d[0];                         /* 0x043446 move.w d0, d1 */
    v = (uint16_t)((int16_t)(int8_t)w * 2);        /* 0x043448..0x04344A */
    r->d[1] = set_word(r->d[1], (uint16_t)(w >> 8)); /* 0x04344C */
    v = (uint16_t)((v + (w >> 8)) << 6);           /* 0x04344E..0x043450 */
    r->a[0] = 0x0003D66Cu + (uint32_t)(int32_t)(int16_t)v; /* 0x043452 */
    res = upload_043434(m, r, 0x1100001Fu, 0x00043464u);
    if (res)
        return res < 0 ? -1 : 0;

    w = (uint16_t)r->d[2];                         /* 0x043466..0x043468 */
    r->d[1] = set_word(r->d[1], w);
    e = index_043434(m, 0x00043400u, w);           /* 0x04346A..0x04346C */
    r->d[0] = set_word(r->d[0], (uint16_t)e);
    if (e < 0)                                     /* 0x043470 bmi */
        goto L_434B6;
    r->d[1] = set_word(r->d[1], (uint16_t)(w >> 8)); /* 0x043474 */
    v = (uint16_t)((uint16_t)(e * 2 + (w >> 8)) << 6);
    r->d[0] = set_word(r->d[0], v);
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)v; /* 0x04347A */
    res = upload_043434(m, r, 0x1140001Fu, 0x0004348Cu);
    if (res)
        return res < 0 ? -1 : 0;

    w = (uint16_t)r->d[2];                         /* 0x04348E..0x043490 */
    r->d[1] = set_word(r->d[1], w);
    e = index_043434(m, 0x0004341Au, w);           /* 0x043492..0x043494 */
    r->d[0] = set_word(r->d[0], (uint16_t)e);
    if (e < 0)                                     /* 0x043498 bmi */
        goto L_434B6;
    r->d[1] = set_word(r->d[1], (uint16_t)(w >> 8)); /* 0x04349C */
    v = (uint16_t)((uint16_t)(e * 2 + (w >> 8)) << 6);
    r->d[0] = set_word(r->d[0], v);
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)v; /* 0x0434A2 */
    res = upload_043434(m, r, 0x11C0001Fu, 0x000434B4u);
    if (res)
        return res < 0 ? -1 : 0;

L_434B6:
    push_word(m, r, 1u);                           /* 0x0434B6 */
    push_long(m, r, 0x000434BEu);                  /* 0x0434BA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_434BE:
    r->a[7] += 2u;                                 /* 0x0434BE */
    w = (uint16_t)r->d[3];                         /* 0x0434C0..0x0434C2 */
    v = (uint16_t)((int16_t)(int8_t)w * 2);        /* 0x0434C4..0x0434C6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(w >> 8)); /* 0x0434C8 */
    v = (uint16_t)((v & 0xFF00u) | (uint8_t)(v + (w >> 8))); /* 0x0434CA add.b */
    v = (uint16_t)(v << 6);
    r->a[0] = 0x0003D66Cu + (uint32_t)(int32_t)(int16_t)v; /* 0x0434CE */
    res = upload_043434(m, r, 0x1120001Fu, 0x000434E0u);
    if (res)
        return res < 0 ? -1 : 0;

    w = (uint16_t)r->d[3];                         /* 0x0434E2..0x0434E4 */
    r->d[0] = set_word(r->d[0], w);
    e = index_043434(m, 0x00043400u, w);           /* 0x0434E6..0x0434E8 */
    r->d[1] = set_word(r->d[1], (uint16_t)e);
    if (e < 0)                                     /* 0x0434EE bmi */
        goto L_43536;
    v = (uint16_t)((uint16_t)(e * 2 + (w >> 8)) << 6);
    r->d[1] = set_word(r->d[1], (uint16_t)(e * 2));
    r->d[0] = set_word(r->d[0], v);
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)v; /* 0x0434F8 */
    res = upload_043434(m, r, 0x1160001Fu, 0x0004350Au);
    if (res)
        return res < 0 ? -1 : 0;

    w = (uint16_t)r->d[3];                         /* 0x04350C..0x04350E */
    r->d[0] = set_word(r->d[0], w);
    e = index_043434(m, 0x0004341Au, w);           /* 0x043510..0x043512 */
    r->d[1] = set_word(r->d[1], (uint16_t)e);
    if (e < 0)                                     /* 0x043518 bmi */
        goto L_43536;
    v = (uint16_t)((uint16_t)(e * 2 + (w >> 8)) << 6);
    r->d[1] = set_word(r->d[1], (uint16_t)(e * 2));
    r->d[0] = set_word(r->d[0], v);
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)v; /* 0x043522 */
    res = upload_043434(m, r, 0x11E0001Fu, 0x00043534u);
    if (res)
        return res < 0 ? -1 : 0;

L_43536:
    r->d[2] = rd32(m, r->a[7]);                    /* 0x043536 movem.l (a7)+, d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                 /* 0x04353A rts */
    r->pc = rd32(m, r->a[7] - 4u);
    return 0;
}
