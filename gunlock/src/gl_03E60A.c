/* ROM 0x03E60A: advance descending/diving enemy phase; below Z=0x7F00 clear $D2, step $46, switch to 0x3E762; otherwise update Z curve via 0x00A454 and Y/X motion, then jump to 0x03F436. */
#include "gl_auto.h"

/* ROM 0x009E5E: signed cosine/sine table lookup at 0x009F76 indexed by (d0 & 0xFF). */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;                              /* 0x009E5E lea.l $9f76(pc), a0 */
    uint16_t idx = (uint16_t)r->d[0] & 0x00FFu;             /* 0x009E62 andi.w #$ff, d0 */
    int16_t v = (int16_t)rd16(m, a0 + (uint32_t)(idx * 2u)); /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)v;                         /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                          /* 0x009E6C rts */
    return 0;
}

int Gl_03E60A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd32(m, a4 + 0x10u) <= 0x00007F00u) {               /* 0x03E60A..0x03E612 bhi.b $3e62a */
        /* 0x03E614..0x03E626 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0xD0u) != 0u)                          /* 0x03E62A tst.b $d0(a4) / beq.b $3e634 */
        wr8(m, a4 + 0xD1u, 0xFFu);                          /* 0x03E630 st.b $d1(a4) */

    uint16_t d0w = (uint16_t)(rd16(m, a4 + 0x6Eu) - 0x0080u); /* 0x03E634..0x03E638 */
    wr16(m, a4 + 0x6Eu, d0w);                               /* 0x03E63C move.w d0, $6e(a4) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu); /* 0x03E640 move.b $6e(a4), d1 */

    d0w = (uint16_t)(((int16_t)d0w >> 6) & 0x03FF);         /* 0x03E644..0x03E646 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    uint32_t d2 = rd32(m, a4 + 0x10u);                      /* 0x03E64A move.l $10(a4), d2 */
    r->d[2] = d2;

    push_long(m, r, 0x0003E654u);                           /* 0x03E64E jsr $a454.l */
    if (Gl_00A454(m, r) < 0)
        return -1;

    uint32_t d0 = 0x00008000u - (r->d[0] << 1);             /* 0x03E654..0x03E658 */
    r->d[0] = d0;
    wr32(m, a4 + 0x10u, d0);                                /* 0x03E65E move.l d0, $10(a4) */
    d0 -= d2;                                               /* 0x03E662 sub.l d2, d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x20u, d0);                                /* 0x03E664 move.l d0, $20(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);  /* 0x03E668 move.b d1, d0 */
    push_long(m, r, 0x0003E670u);                           /* 0x03E66A jsr $9e5e.l */
    if (sGl_009E5E(m, r) < 0)
        return -1;

    d2 = rd32(m, a4 + 0x64u);                               /* 0x03E670 move.l $64(a4), d2 */
    r->d[2] = d2;
    int32_t s0 = (int32_t)r->d[0] >> 8;                     /* 0x03E674 asr.l #$8, d0 */
    s0 = ((int32_t)(int16_t)s0 * (int32_t)(int16_t)d2) >> 6; /* 0x03E676..0x03E678 muls.w d2, d0 / asr.l #$6, d0 */
    r->d[0] = (uint32_t)s0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)s0); /* 0x03E67A add.l d0, $c(a4) */

    d0 = rd32(m, a4 + 0x18u);                               /* 0x03E67E move.l $18(a4), d0 */
    r->d[0] = d0;
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d0);                /* 0x03E682 add.l d0, $8(a4) */

    return Gl_03F436(m, r);                                 /* 0x03E686 jmp $3f436(pc) */
}
