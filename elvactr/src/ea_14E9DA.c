/* ROM 0x14E9DA: for each of the two flag bits in the byte at A5-0x6105,
 * if the matching trigger word (A5+0x373E / A5+0x3748) is clear and the
 * pending counter A5+0x1CF0 is non-zero, push an 18-byte task record
 * (handler 0x00040922 / 0x0004092A, kind word 0x10 / 0x12, plus the word
 * from the 4-entry table at ROM 0x14EA78 indexed by the 2-bit field at
 * A5+0x373C / A5+0x3746) onto the descending list at A5+0x1D00, then
 * decrement the counter:
 *
 *   14E9DA  movem.l D0/A0,-(SP)          (mask $8080 -> D0 at SP-8, A0 at SP-4)
 *   14E9DE  btst.b #0,A5-0x6105 ; beq 14EA28
 *   14E9E8  tst.w A5+0x373E ; bne 14EA28 ; D0 = A5+0x373C & 3 ; tst.w A5+0x1CF0 ; beq 14EA28
 *   14E9FE  A0 = (A5+0x1D00) ; 7 word pushes + 1 long push down to A0-18
 *   14EA20  subq.w #1,A5+0x1CF0 ; A5+0x1D00 = A0
 *   14EA28  same block again for bit 1 / A5+0x3748 / A5+0x3746 / kind 0x12 / 0x4092A
 *   14EA72  movem.l (SP)+,D0/A0 ; rts
 *
 * D0 and A0 are restored, so only Work RAM changes. */
#include "ea_auto.h"

/* Push one 18-byte record below the list head at A5+0x1D00 and re-link it.
 * ROM 0x14E9FE..0x14EA24 (first block) and 0x14EA48..0x14EA6E (second block). */
static void ea_14E9DA_push_rec(const f3mem_t *m, uint32_t a5, uint16_t idx,
                               uint16_t kind, uint32_t handler)
{
    uint32_t a0 = rd32(m, a5 + 0x1D00u);           /* movea.l $1d00(a5),a0 */
    uint16_t w;

    /* move.w tbl(pc,d0.w*2),-(a0) with tbl = ROM 0x14EA78 (4 words:
     * 0x0038 0x0098 0x00f8 0x0000). */
    w = rd16(m, 0x14EA78u + (uint32_t)idx * 2u);

    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, kind);                   /* move.w #$10 / #$12,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x006Bu);                /* move.w #$6b,-(a0) */
    a0 -= 2u; wr16(m, a0, w);                      /* move.w tbl(pc,d0.w*2),-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, handler);                /* move.l #$40922 / #$4092a,-(a0) */

    wr16(m, a5 + 0x1CF0u,                          /* subq.w #1,$1cf0(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                     /* move.l a0,$1d00(a5) */
}

int Ea_14E9DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    /* 0x14E9DA movem.l d0/a0,-(a7): predecrement stores A0 first at SP-4,
     * then D0 at SP-8; SP ends at entry SP-8. */
    wr32(m, sp - 8u, r->d[0]);
    wr32(m, sp - 4u, r->a[0]);

    if (rd8(m, a5 - 0x6105u) & 0x01u) {            /* 0x14E9DE btst.b #0 */
        if (rd16(m, a5 + 0x373Eu) == 0u) {         /* 0x14E9E8 tst.w */
            d0 = (uint16_t)(rd16(m, a5 + 0x373Cu) & 0x0003u); /* 0x14E9F0..0x14E9F4 */
            if (rd16(m, a5 + 0x1CF0u) != 0u)       /* 0x14E9F8 tst.w */
                ea_14E9DA_push_rec(m, a5, d0, 0x0010u, 0x00040922u); /* 0x14E9FE */
        }
    }

    if (rd8(m, a5 - 0x6105u) & 0x02u) {            /* 0x14EA28 btst.b #1 */
        if (rd16(m, a5 + 0x3748u) == 0u) {         /* 0x14EA32 tst.w */
            d0 = (uint16_t)(rd16(m, a5 + 0x3746u) & 0x0003u); /* 0x14EA3A..0x14EA3E */
            if (rd16(m, a5 + 0x1CF0u) != 0u)       /* 0x14EA42 tst.w */
                ea_14E9DA_push_rec(m, a5, d0, 0x0012u, 0x0004092Au); /* 0x14EA48 */
        }
    }

    /* 0x14EA72 movem.l (a7)+,d0/a0: postincrement reads D0 then A0. */
    r->d[0] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
