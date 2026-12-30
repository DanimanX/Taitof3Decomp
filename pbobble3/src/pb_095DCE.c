/* ROM 0x095DCE: draw 1P vs CPU mode overlay panel ("3 ROUNDS" / "ONLY") via Pb_09499C and sub_0949DA. */
#include "pb_auto.h"

/* ROM 0x0949DA: draw string arg0 at world (arg1, arg2) minus camera A5+0x3040/0x3044 with attr arg3 via Pb_08A8A8. */
static int sub_0949DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x0949DA link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 16u;                             /* 0x0949DE movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d0w = (uint16_t)(rd16(m, r->a[6] + 0x0Cu) - rd16(m, a5 + 0x3040u)); /* 0x0949E2..0x0949E6 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(rd16(m, r->a[6] + 0x0Eu) - rd16(m, a5 + 0x3044u)); /* 0x0949EA..0x0949EE */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x10u)); /* 0x0949F2 move.w $10(a6), d2 */
    r->a[0] = rd32(m, r->a[6] + 0x08u);         /* 0x0949F6 movea.l $8(a6), a0 */

    push_long(m, r, 0x00094A00u);               /* 0x0949FA jsr $8a8a8.l */
    rc = Pb_08A8A8(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x094A00 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] = r->a[6];                          /* 0x094A04 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x094A06 rts */
    return 0;
}

int Pb_095DCE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x01B9u);                   /* 0x095DCE move.w #$1b9, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x095DD2 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x095DD6 move.w #$0, -(a7) */
    push_word(m, r, 0x0130u);                   /* 0x095DDA move.w #$130, -(a7) */
    push_word(m, r, 0x0070u);                   /* 0x095DDE move.w #$70, -(a7) */
    push_long(m, r, 0x0001E728u);               /* 0x095DE2 move.l #$1e728, -(a7) */
    push_long(m, r, 0x00095DECu);               /* 0x095DE8 bsr.w $9499c */
    rc = Pb_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x0Eu;                           /* 0x095DEC lea.l $e(a7), a7 */

    push_word(m, r, 0x01B8u);                   /* 0x095DF0 move.w #$1b8, -(a7) */
    push_word(m, r, 0x0140u);                   /* 0x095DF4 move.w #$140, -(a7) */
    push_word(m, r, 0x0088u);                   /* 0x095DF8 move.w #$88, -(a7) */
    push_long(m, r, 0x00096200u);               /* 0x095DFC move.l #$96200, -(a7) */
    push_long(m, r, 0x00095E06u);               /* 0x095E02 bsr.w $949da */
    rc = sub_0949DA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x0Au;                           /* 0x095E06 lea.l $a(a7), a7 */

    push_word(m, r, 0x01B8u);                   /* 0x095E0A move.w #$1b8, -(a7) */
    push_word(m, r, 0x0150u);                   /* 0x095E0E move.w #$150, -(a7) */
    push_word(m, r, 0x0098u);                   /* 0x095E12 move.w #$98, -(a7) */
    push_long(m, r, 0x00096212u);               /* 0x095E16 move.l #$96212, -(a7) */
    push_long(m, r, 0x00095E20u);               /* 0x095E1C bsr.w $949da */
    rc = sub_0949DA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x0Au;                           /* 0x095E20 lea.l $a(a7), a7 */
    r->a[7] += 4u;                              /* 0x095E24 rts */
    return 0;
}
