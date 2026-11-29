/* ROM 0x0BE218: first activation of the 0x0BE218 task. It clears the A5+0x980
 * word, copies the 0x400-byte ROM block at 0x0D25D8 into character RAM at
 * 0x61F000, runs the two setup helpers, latches the A5+0x1BEE flag into the
 * A5-0x60FA byte, and yields:
 *
 *   0BE218  clr.w $980(a5)
 *   0BE21C  jsr $d29fc.l    (a0 = 0x61F000 ; a1 = 0x0D25D8 ; 0x100 longs)
 *   0BE222  bsr.w $be260    clr $976(a5) ; a4 = A5-0x842 ; a3 = A5+0x9A ;
 *                           w(97A) = w(1BC6) ; w(97C) = w(1BC6)+0xE2 ;
 *                           bsr $be234 ; bsr $beb68 ; w(978)++
 *   0BE226  tst.w $1bee(a5) ; beq $be230 ; st.b #$ff,-$60fa(a5)
 *   0BE230  trap #5         yield this task for the frame
 *   0BE232  bra.w $be222    next activation
 *
 * The capture stops at the TRAP, so this translation ends there. */
#include "ea_auto.h"

/* 0x0D29FC: copy 0x100 longs from the ROM table at 0x0D25D8 to 0x61F000. */
static void s_0d29fc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061F000u;                     /* 0x0D29FC lea.l */
    uint32_t a1 = 0x000D25D8u;                     /* 0x0D2A02 lea.l */
    uint32_t i;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00FFu;   /* 0x0D2A06 move.w #$ff,d0 */
    for (i = 0; i < 0x100u; i++) {                 /* 0x0D2A0A move.l (a1)+,(a0)+ */
        wr32(m, a0, rd32(m, a1));
        a0 += 4u;
        a1 += 4u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;   /* dbra ends at -1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x0D2A10 rts */
}

/* 0x0BE260: frame setup. Points A4/A3 at the two A5 context structs, seeds
 * the A5+0x97A/0x97C scroll pair from A5+0x1BC6, then runs 0x0BE234 and
 * 0x0BEB68 and bumps the A5+0x978 frame counter. */
static int s_0be260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    wr16(m, a5 + 0x0976u, 0u);                     /* 0x0BE260 clr.w $976(a5) */
    r->a[4] = a5 - 0x0842u;                        /* 0x0BE264 lea.l -$842(a5),a4 */
    r->a[3] = a5 + 0x009Au;                        /* 0x0BE268 lea.l $9a(a5),a3 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1BC6u); /* 0x0BE26C */
    r->d[0] = d0;
    d1 = (r->d[1] & 0xFFFF0000u)
         | (uint16_t)((uint16_t)d0 + 0x00E2u);     /* 0x0BE270/0x0BE272 */
    r->d[1] = d1;
    wr16(m, a5 + 0x097Au, (uint16_t)d0);           /* 0x0BE276 */
    wr16(m, a5 + 0x097Cu, (uint16_t)d1);           /* 0x0BE27A */

    push_long(m, r, 0x0BE280u);                    /* 0x0BE27E bsr.b $be234 */
    if (Ea_0BE234(m, r) < 0)
        return -1;

    push_long(m, r, 0x0BE284u);                    /* 0x0BE280 bsr.w $beb68 */
    if (Ea_0BEB68(m, r) < 0)
        return -1;

    wr16(m, a5 + 0x0978u, (uint16_t)(rd16(m, a5 + 0x0978u) + 1u)); /* 0x0BE284 */
    r->a[7] += 4u;                                 /* 0x0BE288 rts */
    return 0;
}

int Ea_0BE218(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x0980u, 0u);                     /* 0x0BE218 clr.w $980(a5) */

    push_long(m, r, 0x0BE222u);                    /* 0x0BE21C jsr $d29fc.l */
    s_0d29fc(m, r);

    push_long(m, r, 0x0BE226u);                    /* 0x0BE222 bsr.w $be260 */
    if (s_0be260(m, r) < 0)
        return -1;

    if (rd16(m, a5 + 0x1BEEu) != 0)                /* 0x0BE226 tst.w / beq.b */
        wr8(m, a5 - 0x60FAu, 0xFFu);               /* 0x0BE22C st.b -$60fa(a5) */

    /* 0x0BE230 trap #5: the task yields; the capture's post state is taken
     * here, and 0x0BE232 bra.w $be222 is the next activation. */
    return 0;
}
