/* ROM 0x05572C: compute direction angle from (A5+0x633A, A5+0x633E) to (A5+0x6342, A5+0x6344) via 0x0703D4 and store 4*sin and 4*cos velocity components via Kk_06FC8A/Kk_06FC8E at A5+0x6348/A5+0x634C. */
#include "kk_auto.h"

/* ROM 0x0703D4: compute 8-bit direction angle in D0.b from (D0.w, D1.w) to (D2.w, D3.w) using lookup table 0x070AC0 (or 0xFFFFFFFF in D0/D1 if max delta + 0x20 >= 0x1000). */
static void helper_0703D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint32_t tbl_base;
    int quad;
    uint16_t maxd;
    uint16_t idx;
    uint8_t val;

    r->a[0] = 0x00070AC0u;                                         /* 0x0703D4 lea.l $70ac0(pc),a0 */
    d3w = (uint16_t)(d3w - d1w);                                   /* 0x0703D8 sub.w d1,d3 */
    if ((int16_t)d3w >= 0) {                                       /* 0x0703DA bmi.w $70692 */
        d2w = (uint16_t)(d2w - d0w);                               /* 0x0703DE sub.w d0,d2 */
        if ((int16_t)d2w >= 0) {                                   /* 0x0703E0 bmi.w $70532 */
            quad = 0;
            tbl_base = 0x00070404u;
        } else {
            d2w = (uint16_t)(-(int16_t)d2w);                       /* 0x070532 neg.w d2 */
            quad = 1;
            tbl_base = 0x00070556u;
        }
    } else {
        d3w = (uint16_t)(-(int16_t)d3w);                           /* 0x070692 neg.w d3 */
        d2w = (uint16_t)(d2w - d0w);                               /* 0x070694 sub.w d0,d2 */
        if ((int16_t)d2w < 0) {                                    /* 0x070696 bpl.w $70808 */
            d2w = (uint16_t)(-(int16_t)d2w);                       /* 0x07069A neg.w d2 */
            quad = 2;
            tbl_base = 0x000706BEu;
        } else {
            quad = 3;
            tbl_base = 0x0007082Au;
        }
    }

    maxd = (d3w < d2w) ? d2w : d3w;                                /* cmp.w d2,d3 ; bcc/move */
    d0w = (uint16_t)(maxd + 0x0020u);                              /* addi.w #$20,d0 */
    if (d0w >= 0x1000u) {                                          /* cmpi.w #$1000,d0 ; bcc $703ce */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x0703CE moveq #$ff,d0 */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x0703D0 moveq #$ff,d1 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;                                             /* 0x0703D2 rts */
        return;
    }

    idx = (uint16_t)(d0w >> 6);                                    /* lsr.w #$6,d0 */
    d0w = rd16(m, tbl_base + (uint32_t)(idx * 2u));                /* add.w d0,d0 ; move.w tbl(pc,d0.w),d0 */

    if (idx == 0u) {
        d3w = (uint16_t)(d3w << 6);
        d2w = (uint16_t)(d2w + d3w);
        d2w = (uint16_t)(d2w + d2w);
    } else {
        uint16_t k = 0u;
        uint16_t add;
        if (idx >= 32u) {
            k = 5u;
            d1w = 0x0020u;
            r->d[1] = 0u;                                          /* moveq #$20,d1 clears the high word */
        } else if (idx >= 16u) {
            k = 4u;
            d1w = 0x0010u;
            r->d[1] = 0u;                                          /* moveq #$10,d1 clears the high word */
        } else if (idx >= 8u) {
            k = 3u;
        } else if (idx >= 4u) {
            k = 2u;
        } else if (idx >= 2u) {
            k = 1u;
        }
        add = (uint16_t)(1u << k);
        d2w = (uint16_t)(d2w + add);
        d3w = (uint16_t)(d3w + add);
        d3w = (uint16_t)((d3w << (6u - k)) & 0xFF80u);
        d2w = (uint16_t)((d2w >> k) & 0xFFFEu);
        d2w = (uint16_t)(d2w + d3w);
    }

    val = rd8(m, 0x00070AC0u + (uint32_t)(int32_t)(int16_t)d2w);   /* move.b (a0,d2.w),d0 */
    if (quad == 0) {
        val = (uint8_t)(-(int8_t)val);                             /* neg.b d0 */
    } else if (quad == 1) {
        val = (uint8_t)(val + 0x80u);                              /* addi.b #$80,d0 */
    } else if (quad == 2) {
        val = (uint8_t)(-(int8_t)(uint8_t)(val + 0x80u));          /* addi.b #$80,d0 ; neg.b d0 */
    }

    d0w = (uint16_t)((d0w & 0xFF00u) | val);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* rts */
}

int Kk_05572C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w;
    int32_t v;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x633Au));            /* 0x05572C move.w $633a(a5),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x633Eu));            /* 0x055730 move.w $633e(a5),d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6342u));            /* 0x055734 move.w $6342(a5),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x6344u));            /* 0x055738 move.w $6344(a5),d3 */

    push_long(m, r, 0x00055742u);                                  /* 0x05573C jsr $703d4.l */
    helper_0703D4(m, r);

    d6w = (uint16_t)r->d[0];                                       /* 0x055742 move.w d0,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->d[0] = set_word(r->d[0], (uint16_t)(d6w & 0x00FFu));        /* 0x055744 andi.w #$ff,d0 */

    push_long(m, r, 0x0005574Eu);                                  /* 0x055748 jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    v = (int32_t)(int16_t)(uint16_t)r->d[0] * 4;                   /* 0x05574E..0x055750 ext.l d0 ; lsl.l #$2,d0 */
    r->d[0] = (uint32_t)v;
    wr32(m, a5 + 0x6348u, (uint32_t)v);                            /* 0x055752 move.l d0,$6348(a5) */

    r->d[0] = set_word(r->d[0], (uint16_t)(d6w & 0x00FFu));        /* 0x055756..0x055758 move.w d6,d0 ; andi.w #$ff,d0 */

    push_long(m, r, 0x00055762u);                                  /* 0x05575C jsr $6fc8e.l */
    if (Kk_06FC8E(m, r) < 0) {
        return -1;
    }
    v = (int32_t)(int16_t)(uint16_t)r->d[0] * 4;                   /* 0x055762..0x055764 ext.l d0 ; lsl.l #$2,d0 */
    r->d[0] = (uint32_t)v;
    wr32(m, a5 + 0x634Cu, (uint32_t)v);                            /* 0x055766 move.l d0,$634c(a5) */

    r->a[7] += 4u;                                                 /* 0x05576A rts */
    return 0;
}
