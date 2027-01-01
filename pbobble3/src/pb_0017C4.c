/* ROM 0x0017C4: write playfield scroll registers (0x660000..0x66001E) and sprite scroll (0x0029A0). */
#include "pb_auto.h"

/* ROM 0x0029A0: pack sprite scroll offsets (A5-0x23FE, A5-0x23FA) into 0x600024 and 0x608024. */
static int s0029A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->a[7] -= 8u;                              /* 0x0029A0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    d0 = ((uint32_t)rd16(m, a5 - 0x23FEu) << 16) | rd16(m, a5 - 0x23FAu); /* 0x0029A4-0x0029AA */
    d0 = (d0 & 0x0FFF0FFFu) | 0x50000000u;      /* 0x0029AE-0x0029B4 */
    wr32(m, 0x600024u, d0);                     /* 0x0029BA-0x0029C0 */
    wr32(m, 0x608024u, d0);                     /* 0x0029C2-0x0029C8 */
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0029CA movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                              /* 0x0029CE rts */
    return 0;
}

static void neg_scroll_planes(const f3mem_t *m, uint32_t a5)
{
    static const uint16_t offs[12] = {
        0x066Cu, 0x0668u, 0x0664u,
        0x065Cu, 0x0658u, 0x0654u,
        0x064Cu, 0x0648u, 0x0644u,
        0x063Cu, 0x0638u, 0x0634u
    };
    for (int i = 0; i < 12; i++) {
        wr32(m, a5 - offs[i], (uint32_t)(0u - rd32(m, a5 - offs[i])));
    }
}

int Pb_0017C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0;

    r->a[7] -= 16u;                             /* 0x0017C4 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    wr16(m, 0x66001Eu, rd16(m, a5 - 0x0674u)); /* 0x0017C8 */
    a0 = 0x407978u;                             /* 0x0017D0 lea $407978.l,a0 */
    r->d[1] = 10u;                              /* 0x0017D6 moveq #$a,d1 */
    r->d[2] = 9u;                               /* 0x0017D8 moveq #$9,d2 */
    if (rd16(m, a5 - 0x0628u) != 0u) {          /* 0x0017DA..0x0017DE tst.w -$628(a5) ; beq.w $1812 */
        neg_scroll_planes(m, a5);               /* 0x0017E2..0x00180E neg.l -$66c..-$634(a5) */
    }
    for (int i = 0; i < 4; i++) {               /* 0x001812-0x001894 four playfield planes */
        uint16_t base = (uint16_t)(0x066Cu - (uint16_t)(i * 0x10));
        d0 = rd32(m, a5 - base);
        d0 ^= 0x0000FFFFu;                      /* not.w d0 */
        d0 = (uint32_t)((int32_t)d0 >> 10);     /* asr.l d1,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a0));
        a0 += 2u;
        wr16(m, 0x660000u + (uint32_t)(i * 2), (uint16_t)d0);

        d0 = rd32(m, a5 - (base - 4u)) + rd32(m, a5 - (base - 8u));
        d0 = (uint32_t)((int32_t)d0 >> 9);      /* asr.l d2,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a0));
        a0 += 2u;
        wr16(m, 0x660008u + (uint32_t)(i * 2), (uint16_t)d0);
    }
    if (rd16(m, a5 - 0x0628u) != 0u) {          /* 0x00189A..0x00189E tst.w -$628(a5) ; beq.w $18d2 */
        neg_scroll_planes(m, a5);               /* 0x0018A2..0x0018CE neg.l -$66c..-$634(a5) */
    }
    wr32(m, a5 - 0x066Cu, rd32(m, a5 - 0x0670u)); /* 0x0018D2 */
    wr32(m, a5 - 0x065Cu, rd32(m, a5 - 0x0660u)); /* 0x0018D8 */
    wr32(m, a5 - 0x064Cu, rd32(m, a5 - 0x0650u)); /* 0x0018DE */
    wr32(m, a5 - 0x063Cu, rd32(m, a5 - 0x0640u)); /* 0x0018E4 */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 - 0x0630u) + rd16(m, a0)); /* 0x0018EA */
    a0 += 2u;                                   /* 0x0018EE add.w (a0)+, d0 */
    wr16(m, 0x660018u, (uint16_t)d0);           /* 0x0018F0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 - 0x062Cu) + rd16(m, a0)); /* 0x0018F6 */
    a0 += 2u;                                   /* 0x0018FA add.w (a0)+, d0 */
    wr16(m, 0x66001Au, (uint16_t)d0);           /* 0x0018FC */
    r->d[0] = d0;
    r->a[0] = a0;

    push_long(m, r, 0x001908u);                 /* 0x001902 jsr $29a0.l */
    if (s0029A0(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x001908 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                              /* 0x00190C rts */
    return 0;
}
