/* ROM 0x0CBA0E: stage-3 screen-limit refresh. It resets the two 0x7FFF limit
 * words and, while w(A5+0x1BAC) is inside 0x700..0x898 (inclusive), runs
 * 0xCBA5A on both A4 objects at A5-0x842 and A5+0x9A. Once that budget word
 * has run out it installs the 0x3F/0x120 limits at A5-0x774/-0x772/+0x168/
 * +0x16A instead.
 *
 *   0CBA0E  w(A5-0x772) = w(A5+0x16A) = 0x7FFF
 *   0CBA1A  w(A5+0x1BAC) > 0x898 or < 0x700 -> skip both calls
 *   0CBA3A  w(A5+0x1BAC) == 0 -> the 0x3F/0x120 limits
 */
#include "ea_auto.h"

/* ROM 0xCBA5A: put the A4 object's +0xD0 x limit at 0x260, or 0x298 once its
 * +0x66 position has reached 0x620. */
static void s_CBA5A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    /* 0xCBA5A cmpi.w #$620,$66(a4) ; 0xCBA60 bge.b $cba6a */
    if ((int16_t)rd16(m, a4 + 0x66u) >= (int16_t)0x0620) {
        wr16(m, a4 + 0xD0u, 0x0298u);                /* 0xCBA6A */
    } else {
        wr16(m, a4 + 0xD0u, 0x0260u);                /* 0xCBA62 */
    }
    r->a[7] += 4u;
}

int Ea_0CBA0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    /* 0x0CBA0E move.w #$7fff,-$772(a5) ; 0x0CBA14 move.w #$7fff,$16a(a5) */
    wr16(m, a5 - 0x772u, 0x7FFFu);
    wr16(m, a5 + 0x16Au, 0x7FFFu);

    /* 0x0CBA1A cmpi.w #$898,$1bac(a5) ; 0x0CBA20 bgt.b $cba3a ;
     * 0x0CBA22 cmpi.w #$700,$1bac(a5) ; 0x0CBA28 blt.b $cba3a */
    if ((int16_t)rd16(m, a5 + 0x1BACu) <= (int16_t)0x0898 &&
        (int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x0700) {
        /* 0x0CBA2A lea.l -$842(a5),a4 ; 0x0CBA2E bsr.w $cba5a */
        r->a[4] = a5 - 0x842u;
        push_long(m, r, 0x000CBA32u);
        s_CBA5A(m, r);
        /* 0x0CBA32 lea.l $9a(a5),a4 ; 0x0CBA36 bsr.w $cba5a */
        r->a[4] = a5 + 0x9Au;
        push_long(m, r, 0x000CBA3Au);
        s_CBA5A(m, r);
    }

    /* 0x0CBA3A tst.w $1bac(a5) ; 0x0CBA3E bne.b $cba58 */
    if (rd16(m, a5 + 0x1BACu) == 0u) {
        wr16(m, a5 - 0x774u, 0x003Fu);               /* 0x0CBA40 */
        wr16(m, a5 - 0x772u, 0x0120u);               /* 0x0CBA46 */
        wr16(m, a5 + 0x168u, 0x003Fu);               /* 0x0CBA4C */
        wr16(m, a5 + 0x16Au, 0x0120u);               /* 0x0CBA52 */
    }

    /* 0x0CBA58 rts */
    r->a[7] = sp + 4u;
    return 0;
}
