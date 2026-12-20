/* ROM 0x04882C: update projectile/object state machine and draw parts */
#include "kk_auto.h"

/* 0x048766: draw 3-part sprite stack anchored at a4 (tail callee of 0x04882C) */
static int helper_048766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)((r->d[6] & 0xFFFFu) + 0x00A0u);      /* 0x048766 addi.w #$a0,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;

    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x04u); /* 0x04876A movem.w 4(a4),d2-d3/d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x06u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x08u);

    w = (uint16_t)((r->d[2] & 0xFFFFu) - rd16(m, a5 - 0x7EC4u)); /* 0x048770 sub.w -$7ec4(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w;
    w = (uint16_t)((r->d[3] & 0xFFFFu) - rd16(m, a5 - 0x7ECCu)); /* 0x048774 sub.w -$7ecc(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);     /* 0x048778 move.w $c(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x0Eu);                               /* 0x04877C move.l $e(a4),d4 */
    push_long(m, r, 0x048784u);                                  /* 0x048780 jsr $48798(pc) */
    if (Kk_048798(m, r) != 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x12u);     /* 0x048784 move.w $12(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x14u);                               /* 0x048788 move.l $14(a4),d4 */
    push_long(m, r, 0x048790u);                                  /* 0x04878C jsr $48798(pc) */
    if (Kk_048798(m, r) != 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x18u);     /* 0x048790 move.w $18(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x1Au);                               /* 0x048794 move.l $1a(a4),d4 */
    return Kk_048798(m, r);                                      /* 0x048798 fallthrough */
}

/* 0x048532: spawn debris particles from ROM table (no capture reaches it yet) */
static int helper_048532(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x0483FEu;                                     /* 0x048532 lea $483fe(pc),a1 */
    uint32_t a3 = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x048536 movea.w d0,a3 */
    uint32_t d5 = r->d[1];                                       /* 0x048538 move.l d1,d5 */
    uint16_t w = (uint16_t)((r->d[2] & 0xFFFFu) - 0x00A0u);      /* 0x04853A..0x04853C */
    uint32_t d6 = r->d[6];
    uint16_t cnt;
    int first = 1;

    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w >= 0) {                                       /* 0x048540 bmi.b 0x48548 */
        a1 = 0x048498u;                                          /* 0x048542 lea $48498(pc),a1 */
        d5 = (d5 >> 16) | (d5 << 16);                            /* 0x048546 swap d5 */
    }
    w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, r->a[5] + 0x616Au)); /* 0x048548..0x04854A */
    d6 = (w << 16);                                              /* 0x04854E..0x048550 swap d6; clr.w d6 */
    r->d[4] = 0u;                                                /* 0x048552 moveq #0,d4 */
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[1] = a1;

    for (first = 1; first >= 0; first--) {
        if (first) {
            cnt = 7u;                                            /* 0x048554 moveq #7,d7 */
            push_long(m, r, 0x04855Au);                          /* 0x048556 jsr $4855e(pc) */
        } else {
            r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);         /* 0x04855A swap d5 */
            cnt = 2u;                                            /* 0x04855C moveq #2,d7 */
        }
        for (;;) {
            r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;           /* 0x04855E movem.l (a1)+,d0-d2 */
            r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;
            r->d[2] = rd32(m, r->a[1]); r->a[1] += 4u;
            r->d[3] = r->d[5];                                   /* 0x048562 move.l d5,d3 */
            w = (uint16_t)(rd16(m, r->a[1]) + (a3 & 0xFFFFu));   /* 0x048564..0x048566 */
            r->a[1] += 2u;
            r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
            r->d[2] = r->d[2] + r->d[6];                         /* 0x048568 add.l d6,d2 */
            push_long(m, r, 0x04856Eu);                          /* 0x04856A jsr $4d1ce(pc) */
            if (Kk_04D1CE(m, r) != 0) return -1;
            if (cnt == 0u) break;                                /* 0x04856E dbra d7,0x4855e */
            cnt--;
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
        if (first) {
            r->a[7] += 4u;                                       /* 0x048572 rts back to 0x04855A */
        }
    }
    r->a[7] += 4u;                                               /* 0x048572 rts */
    return 0;
}

/* 0x048872: compute animation frame offset and call 0x048766 */
static int helper_048872(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d0w >>= 8;                                                   /* 0x048872 lsr.w #8,d0 */
    d0w = (uint16_t)(d0w + rd16(m, r->a[4] + 0x0Au));            /* 0x048874 add.w $a(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    return helper_048766(m, r);                                  /* 0x048878 bra.w $48766 */
}

int Kk_04882C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = rd32(m, a2 - 8u);                              /* 0x04882C movea.l -$8(a2),a4 */
    uint16_t d0w, d1w;

    r->a[4] = a4;
    r->d[6] = 0u;                                                /* 0x048830 moveq #0,d6 */
    if (rd8(m, a2) != 0u) {                                      /* 0x048832 tst.b (a2); beq.w 0x48856 */
        if (rd8(m, a2 + 1u) != 0u) {                             /* 0x048838 tst.b 1(a2); beq.w 0x4887c */
            /* 0x048840..0x04884A: jsr $96d0a.l (sound cmd $1ed) (no capture reaches it yet) */
            return -1;
        }
        /* 0x04887C (no capture reaches it yet) */
        wr32(m, a2 - 0x0Cu, 0x000487B6u);                        /* 0x04887C move.l #$487b6,-$c(a2) */
        push_long(m, r, 0x048888u);                              /* 0x048884 jsr $483b8(pc) */
        if (Kk_0483B8(m, r) != 0) return -1;
        r->d[0] = 0u;                                            /* 0x048888 moveq #0,d0 */
        push_long(m, r, 0x04888Eu);                              /* 0x04888A jsr $48872(pc) */
        if (helper_048872(m, r) != 0) return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x1Eu); /* 0x04888E move.w $1e(a4),d0 */
        d1w = rd16(m, r->a[4] + 0x08u);                          /* 0x048892..0x048898 */
        r->d[1] = ((uint32_t)d1w << 16) | (uint32_t)d1w;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (r->a[3] & 0xFFFFu); /* 0x04889C move.w a3,d2 */
        return helper_048532(m, r);                              /* 0x04889E bra.w $48532 */
    }

    d0w = rd16(m, a2 + 2u);                                      /* 0x048856 move.w 2(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    d1w = rd16(m, a2 + 4u);                                      /* 0x04885A move.w 4(a2),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0u) {                                             /* 0x04885E beq.b 0x48872 */
        d0w = (uint16_t)(d0w + d1w);                             /* 0x048860 add.w d1,d0 */
        if (d0w >= 0x0400u) {                                    /* 0x048862..0x048866 bcs.b 0x4886e */
            d0w = 0u;                                            /* 0x048868 clr.w d0 */
            wr16(m, a2 + 4u, 0u);                                /* 0x04886A clr.w 4(a2) */
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr16(m, a2 + 2u, d0w);                                   /* 0x04886E move.w d0,2(a2) */
    }
    return helper_048872(m, r);                                  /* 0x048872 */
}
