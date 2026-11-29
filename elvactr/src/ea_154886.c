/* ROM 0x154886: horizontal proximity probe — pass (w[A4+0x46], w[A4+0x4A],
 * A0, +0x80, -0x80) to 0x14F494 and return its D0 word (the +0xBA offset
 * distance when the object's column and probe agree, else 0).
 *
 *   154886  D0.W = w[A4+0x46] ; 15488A D1.W = w[A4+0x4A]
 *   15488E  push #$80 ; push #$FF80 ; 154896 push A0
 *   154898  push D1.W ; 15489A push D0.W
 *   15489C  jsr 0x14F494
 *   1548A2  lea $c(a7),a7 ; 1548A6 rts
 *
 * Callee stack frame: SP+4 = x, SP+6 = y, SP+8 = A0, SP+12/SP+14 = the
 * cmp2.w bounds {-128, 128}. */
#include "ea_auto.h"

/* ---- 0x14F494: (x, y, A0, hi=+0x80, lo=-0x80) -> D0.W distance or 0 ---- */
static void s_14F494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];                         /* entry SP: return address */
    uint16_t x = rd16(m, sp0 + 4u);                 /* $10(a7) */
    uint16_t y = rd16(m, sp0 + 6u);                 /* $12(a7) */
    uint32_t a1 = rd32(m, sp0 + 8u);                /* $14(a7) */
    int16_t lo = (int16_t)rd16(m, sp0 + 12u);       /* $18(a7) */
    int16_t hi = (int16_t)rd16(m, sp0 + 14u);
    uint32_t d0, d1, d2;

    push_long(m, r, r->a[1]);                       /* 0x14F494 movem.l d1-d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)y;     /* 0x14F498 move.w $12(a7),d0 */
    d2 = (r->d[2] & 0xFFFF0000u) | (uint32_t)rd16(m, a1 + 0x0066u); /* 0x14F4A0 */
    /* 0x14F4A4 subi.w #$0,d2 */
    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d2) /* 0x14F4A8 cmp.w d2,d0 ; bgt */
        goto zero;
    d1 = (r->d[1] & 0xFFFF0000u) | (uint32_t)(uint16_t)d0;  /* 0x14F4AE move.w d0,d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)x;          /* 0x14F4B0 move.w $10(a7),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    push_long(m, r, 0x0014F4BAu);                   /* 0x14F4B4 jsr 0x0BD9F2 */
    Ea_0BD9F2(m, r);
    d0 = r->d[0];
    d2 = r->d[2];
    if ((int16_t)(uint16_t)d2 > (int16_t)(uint16_t)d0) /* 0x14F4BA cmp.w d0,d2 ; bgt */
        goto zero;

    /* 0x14F4C0 move.w $ba(a1),d0 ; addq.w #8 ; sub.w $10(a7),d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)(rd16(m, a1 + 0x00BAu) + 8u - x);
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)d0; /* 0x14F4CA move.w d0,d1 */
    if ((uint16_t)d1 != 0u)                         /* 0x14F4CC bne.w 0x14F4D4 */
        goto test;
    d0 = (d0 & 0xFFFF0000u) | 1u;                   /* 0x14F4D0 move.w #1,d0 */
test:
    /* 0x14F4D4 cmp2.w $18(a7),d1 ; 0x14F4DA bcs.w 0x14F4E4 */
    if ((int16_t)(uint16_t)d1 < lo || (int16_t)(uint16_t)d1 > hi)
        goto zero;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[1] = rd32(m, r->a[7] + 8u);                /* 0x14F4DE movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 16u;                                 /* + 0x14F4E2 rts */
    return;

zero:
    r->d[0] = 0u;                                   /* 0x14F4E4 moveq #0,d0 */
    r->a[1] = rd32(m, r->a[7] + 8u);                /* 0x14F4E6 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 16u;                                 /* + rts (0x14F4EA) */
}

int Ea_154886(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x154886 move.w $46(a4),d0 */
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x15488A move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0080u);                       /* 0x15488E move.w #$80,-(a7) */
    push_word(m, r, 0xFF80u);                       /* 0x154892 move.w #$ff80,-(a7) */
    push_long(m, r, r->a[0]);                       /* 0x154896 move.l a0,-(a7) */
    push_word(m, r, d1w);                           /* 0x154898 move.w d1,-(a7) */
    push_word(m, r, d0w);                           /* 0x15489A move.w d0,-(a7) */
    push_long(m, r, 0x001548A2u);                   /* 0x15489C jsr 0x14F494.l */
    s_14F494(m, r);

    r->a[7] += 12u;                                 /* 0x1548A2 lea $c(a7),a7 */
    r->a[7] += 4u;                                  /* 0x1548A6 rts */
    return 0;
}
