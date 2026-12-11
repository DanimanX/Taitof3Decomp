/* ROM 0x065620: initialize the enemy state, project screen position, and draw via 0x0657FE. */
#include "gl_auto.h"

/* ROM 0x02A0D4: project D0/D1 with signed word division by A5-0x40FC. */
static int s_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    int16_t scale = (int16_t)rd16(m, r->a[5] - 0x40FCu);  /* 0x02A0D4 move.w -$40fc(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)scale);
    if (scale == 0)
        return -1;
    r->d[1] -= rd32(m, r->a[5] - 0x4100u);               /* 0x02A0DA sub.l -$4100(a5), d1 */
    for (unsigned i = 0; i < 2u; i++) {                  /* 0x02A0D8 divs.w d2, d0 ; 0x02A0DE divs.w d2, d1 */
        int32_t num = (int32_t)r->d[i];
        int32_t q = num / (int32_t)scale;
        if (q >= -32768 && q <= 32767)
            r->d[i] = ((uint32_t)(uint16_t)(num % (int32_t)scale) << 16) | (uint16_t)q;
    }
    r->a[7] += 4u;                                       /* 0x02A0E0 rts */
    return 0;
}

int Gl_065620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d0b;

    wr16(m, a4 + 0x46u, 0x00A0u);                        /* 0x065620 move.w #$a0, $46(a4) */
    wr16(m, a4 + 0x36u, 0x029Fu);                        /* 0x065626 move.w #$29f, $36(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                        /* 0x06562C move.w #$ffff, $3a(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x065632 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                       /* 0x065636 move.l $14(a4), d1 */
    push_long(m, r, 0x00065640u);                        /* 0x06563A jsr $2a0d4.l */
    if (s_02A0D4(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);              /* 0x065640 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);

    d0b = rd8(m, a4 + 0x41u);                            /* 0x065646 move.b $41(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    wr8(m, a4 + 0x38u, d0b);                             /* 0x06564A move.b d0, $38(a4) */
    wr8(m, a4 + 0x64u, d0b);                             /* 0x06564E move.b d0, $64(a4) */
    wr8(m, a4 + 0x66u, d0b);                             /* 0x065652 move.b d0, $66(a4) */
    wr8(m, a4 + 0x68u, d0b);                             /* 0x065656 move.b d0, $68(a4) */
    wr8(m, a4 + 0x6Au, d0b);                             /* 0x06565A move.b d0, $6a(a4) */

    r->d[0] = rd32(m, a4 + 0x10u) - 0x00006A00u;         /* 0x06565E..0x065662 move.l $10(a4), d0 ; subi.l #$6a00, d0 */
    wr32(m, a4 + 0x70u, r->d[0]);                        /* 0x065668 move.l d0, $70(a4) */
    wr32(m, a4 + 0x04u, 0x000656B0u);                    /* 0x06566C move.l #$656b0, $4(a4) */
    wr16(m, a4 + 0x60u, 0u);                             /* 0x065674 clr.w $60(a4) */
    wr8(m, a4 + 0x6Cu, 0u);                              /* 0x065678 clr.b $6c(a4) */
    return Gl_0657FE(m, r);                              /* 0x06567C bra.w $657fe */
}
