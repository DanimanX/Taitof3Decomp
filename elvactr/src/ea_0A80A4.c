/* ROM 0x0A80A4: refresh a floor-walking actor's facing flag. When the flags
 * byte A4+0x5E has bit 7 (and bit 6) set the actor switches to script 0x0A8E62
 * with its +0x34 block and a cleared A4+0x44. Otherwise 0x0471A returns the
 * x/y of the nearer live player and bit 0 of A4+0xAD is set when that player is
 * to the right of A4+0x46 (or when the actor is flagged into it), else cleared. */
#include "ea_auto.h"

/* 0x0471A: pick the live player record -- A5-0x842 (player 1 word negative =
 * active) or A5+0x9A -- by the smaller |y difference| to A4+0x4A and then the
 * smaller |x difference| to A4+0x46. D0 = word(record+0xBA), D1 =
 * word(record+0x66), A0 = the record; with both players live D0/D1 come from
 * the A5+0x1BC4/0x1BC6 origin instead and A0 = 0. */
static void pick_player(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0 = a5 - 0x842u, a1 = a5 + 0x9Au;
    uint32_t d0, d1;

    r->a[1] = a1;                                   /* 0x0471E lea.l $9a(a5),a1 (never moved) */

    if ((int16_t)rd16(m, a0) < 0) {                 /* 0x04722 tst.w (a0) / bge.b $472c */
        if ((int16_t)rd16(m, a1) >= 0)              /* 0x04726 / 0x04728 bge.b $4772 */
            goto use_a0;
        /* both records free -> the 0x04734 arm */
    } else {
        if ((int16_t)rd16(m, a1) >= 0) {            /* 0x0472E bge.b $477c */
            d0 = (uint16_t)(rd16(m, a5 + 0x1BC4u) + 0x00A0u); /* 0x0477C..0x04784 */
            d1 = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0078u); /* 0x04780..0x04788 */
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            r->d[1] = set_word(r->d[1], (uint16_t)d1);
            r->a[0] = 0u;                           /* 0x0478C movea.l #$0,a0 */
            return;
        }
        a0 = a1;                                    /* 0x04730 movea.l a1,a0 */
        goto use_a0;
    }

    /* 0x04734: compare the depth distances */
    a0 = a5 - 0x842u;
    a1 = a5 + 0x9Au;
    d0 = rd16(m, a4 + 0x4Au);                       /* 0x0473C move.w $4a(a4),d0 */
    d1 = d0;                                        /* 0x04740 move.w d0,d1 */
    d0 = (uint16_t)(d0 - rd16(m, a0 + 0x66u));      /* 0x04742 sub.w $66(a0),d0 */
    d1 = (uint16_t)(d1 - rd16(m, a1 + 0x66u));      /* 0x04746 sub.w $66(a1),d1 */
    if ((int16_t)d0 != (int16_t)d1) {               /* 0x0474A cmp.w d0,d1 / beq */
        if (d0 == 0u)                               /* 0x0474E tst.w d0 / beq $4772 */
            goto use_a0;
        a0 = a1;                                    /* 0x04752 movea.l a1,a0 */
        goto use_a0;
    }
    d0 = rd16(m, a4 + 0x46u);                       /* 0x04756 move.w $46(a4),d0 */
    d1 = d0;                                        /* 0x0475A move.w d0,d1 */
    d0 = (uint16_t)(d0 - rd16(m, a0 + 0xBAu));      /* 0x0475C sub.w $ba(a0),d0 */
    if ((int16_t)d0 < 0)                            /* 0x04760 bge.b */
        d0 = (uint16_t)(0u - d0);                   /* 0x04762 neg.w d0 */
    d1 = (uint16_t)(d1 - rd16(m, a1 + 0xBAu));      /* 0x04764 sub.w $ba(a1),d1 */
    if ((int16_t)d1 < 0)                            /* 0x04768 bge.b */
        d1 = (uint16_t)(0u - d1);                   /* 0x0476A neg.w d1 */
    if ((int16_t)d1 < (int16_t)d0)                  /* 0x0476C cmp.w d0,d1 / bge $4772 */
        a0 = a1;                                    /* 0x04770 movea.l a1,a0 */

use_a0:
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xBAu)); /* 0x04772 move.w $ba(a0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x66u)); /* 0x04776 move.w $66(a0),d1 */
    r->a[0] = a0;
}

int Ea_0A80A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint8_t flags = rd8(m, a4 + 0x5Eu);

    /* 0x0A80A4 bftst $5e(a4){7:1} / beq ; 0x0A80AC {6:1} / bne $a80de */
    if ((flags & 0x01u) != 0u && (flags & 0x02u) != 0u) {
        wr32(m, a4 + 0x1Cu, 0x000A8E62u);           /* 0x0A80DE move.l #$a8e62,$1c(a4) */
        r->a[0] = a4 + 0x34u;                       /* 0x0A80E6 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);               /* 0x0A80EA move.l a0,$20(a4) */
        wr16(m, a4 + 0x44u, 0u);                    /* 0x0A80EE clr.w $44(a4) */
        r->a[7] += 4u;                              /* 0x0A80F2 rts */
        return 0;
    }

    push_long(m, r, 0x000A80B8u);                   /* 0x0A80B4 jsr $471a.w */
    pick_player(m, r);

    /* 0x0A80B8 cmp.w $46(a4),d0 ; 0x0A80BC ble.b $a80ce ; 0x0A80BE bftst {7:1} */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x46u)
        && (flags & 0x01u) == 0u) {
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u)); /* 0x0A80C6 bset.b #0 */
    } else if ((flags & 0x02u) != 0u) {             /* 0x0A80CE bftst {6:1} / bne $a80c6 */
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u)); /* 0x0A80C6 */
    } else {
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) & (uint8_t)~0x01u)); /* 0x0A80D6 */
    }

    r->a[7] += 4u;                                  /* 0x0A80DC rts */
    return 0;
}
