/* ROM 0x131E94: drain the pending-command counter at A5+0x1CF2 into the
 * write pointer at A5+0x1D04.  Each pass pre-decrements the pointer by 18
 * bytes and builds one 10-word record there (long id 0x25526 / 0x2562A
 * followed by seven words), then decrements the counter.  The two blocks
 * are identical apart from the record's id and payload words; when the
 * counter is already 0 both are skipped and nothing changes.
 *
 *   131E94  tst.w  $1cf2(a5) ; beq 131EC0
 *   131E9A  a0 = $1d04(a5) ; clr.w -(a0) x2 ; move.w #$110 / #$68 / #0 -(a0)
 *   131EAE  clr.w -(a0) x2 ; move.l #$25526,-(a0)
 *   131EB8  subq.w #1,$1cf2(a5) ; move.l a0,$1d04(a5)
 *   131EC0  tst.w  $1cf2(a5) ; beq 131EEC
 *   131EC6  same push with #$112 / #$28 / #$d0 and id $2562a
 *   131EEC  rts
 *
 * Only A0 (and Work RAM at A5+0x1CF2/0x1D04 and at the pushed record) change. */
#include "ea_auto.h"

int Ea_131E94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];                     /* F3_A5 = 0x408000 */
    uint32_t a0 = r->a[0];
    uint16_t n;

    /* 0x131E94 tst.w $1cf2(a5) ; 0x131E98 beq.b $131ec0 */
    n = rd16(m, a5 + 0x1CF2u);
    if (n != 0u) {
        /* 0x131E9A movea.l $1d04(a5),a0 */
        a0 = rd32(m, a5 + 0x1D04u);

        /* 0x131E9E clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EA0 clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EA2 move.w #$110,-(a0) */
        a0 -= 2u;
        wr16(m, a0, 0x0110u);
        /* 0x131EA6 move.w #$68,-(a0) */
        a0 -= 2u;
        wr16(m, a0, 0x0068u);
        /* 0x131EAA move.w #$0,-(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EAE clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EB0 clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EB2 move.l #$25526,-(a0) */
        a0 -= 4u;
        wr32(m, a0, 0x00025526u);

        /* 0x131EB8 subq.w #$1,$1cf2(a5) */
        n = (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u);
        wr16(m, a5 + 0x1CF2u, n);

        /* 0x131EBC move.l a0,$1d04(a5) */
        wr32(m, a5 + 0x1D04u, a0);
    }

    /* 0x131EC0 tst.w $1cf2(a5) ; 0x131EC4 beq.b $131eec */
    n = rd16(m, a5 + 0x1CF2u);
    if (n != 0u) {
        /* 0x131EC6 movea.l $1d04(a5),a0 */
        a0 = rd32(m, a5 + 0x1D04u);

        /* 0x131ECA clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131ECC clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131ECE move.w #$112,-(a0) */
        a0 -= 2u;
        wr16(m, a0, 0x0112u);
        /* 0x131ED2 move.w #$28,-(a0) */
        a0 -= 2u;
        wr16(m, a0, 0x0028u);
        /* 0x131ED6 move.w #$d0,-(a0) */
        a0 -= 2u;
        wr16(m, a0, 0x00D0u);
        /* 0x131EDA clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EDC clr.w -(a0) */
        a0 -= 2u;
        wr16(m, a0, 0u);
        /* 0x131EDE move.l #$2562a,-(a0) */
        a0 -= 4u;
        wr32(m, a0, 0x0002562Au);

        /* 0x131EE4 subq.w #$1,$1cf2(a5) */
        n = (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u);
        wr16(m, a5 + 0x1CF2u, n);

        /* 0x131EE8 move.l a0,$1d04(a5) */
        wr32(m, a5 + 0x1D04u, a0);
    }

    /* 0x131EEC rts: D0-D7 and A1-A6 untouched, A0 as last written */
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                    /* the rts pops the caller's PC */
    return 0;
}
