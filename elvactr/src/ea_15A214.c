/* ROM 0x15A214: seed the random fields of the A1 record. The x velocity at
 * A1+0x18 comes from the 20-bit random word 0x15A260 masked to 0x7F000 and
 * raised to 0x10000, negated when the next 0x1338 draw is not negative; the y
 * velocity at A1+0x1C is the second 0x15A260 word forced into 0xFFF80000..;
 * the A1+0x16 word is (draw & 7) | 1.
 *
 *   15A214  D0 = 0x15A260() & 0x7F000 | 0x10000 ; long(A1+0x18) = D0
 *   15A228  jsr 0x1338 ; D0 >= 0 -> neg.l $18(a1)
 *   15A238  D0 = 0x15A260() | 0xFFF80000 ; long(A1+0x1C) = D0
 *   15A24C  jsr 0x1338 ; w(A1+0x16) = (D0 & 7) | 1
 */
#include "ea_auto.h"

static int s_15A260(const f3mem_t *m, f3regs_t *r);

/* 0x15A260: a 32-bit draw built from two 0x1338 calls, the first one's word in
 * the high half; D1 is preserved. */
static void s_1338(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    Ea_001338(m, r);
}

static int s_15A260(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d1;

    /* 0x15A260 movem.l d1,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[1]);

    s_1338(m, r, 0x0015A26Au);                       /* 0x15A264 jsr $1338.l */
    /* 0x15A26A move.w d0,d1 ; 0x15A26C swap d1 ; 0x15A26E clr.w d1 */
    d1 = ((r->d[0] & 0xFFFFu) << 16);
    /* 0x15A270 jsr $1338.l ; 0x15A276 andi.l #$ffff,d0 ;
     * 0x15A27C or.l d1,d0 */
    s_1338(m, r, 0x0015A276u);
    r->d[0] = (r->d[0] & 0x0000FFFFu) | d1;

    /* 0x15A27E movem.l (a7)+,d1 */
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    return 0;
}

int Ea_15A214(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a1 = r->a[1];
    const uint32_t sp = r->a[7];

    /* 0x15A214 bsr.w $15a260 ; 0x15A218 andi.l #$7f000,d0 ;
     * 0x15A21E ori.l #$10000,d0 ; 0x15A224 move.l d0,$18(a1) */
    push_long(m, r, 0x0015A218u);
    s_15A260(m, r);
    r->d[0] = (r->d[0] & 0x0007F000u) | 0x00010000u;
    wr32(m, a1 + 0x18u, r->d[0]);

    /* 0x15A228 jsr $1338.l ; 0x15A22E tst.l d0 ; 0x15A230 bmi.w $15a238 ;
     * 0x15A234 neg.l $18(a1) */
    s_1338(m, r, 0x0015A22Eu);
    if ((int32_t)r->d[0] >= 0)
        wr32(m, a1 + 0x18u, 0u - rd32(m, a1 + 0x18u));

    /* 0x15A238 bsr.w $15a260 ; 0x15A23C andi.l #$ffffffff,d0 ;
     * 0x15A242 ori.l #$fff80000,d0 ; 0x15A248 move.l d0,$1c(a1) */
    push_long(m, r, 0x0015A23Cu);
    s_15A260(m, r);
    r->d[0] |= 0xFFF80000u;
    wr32(m, a1 + 0x1Cu, r->d[0]);

    /* 0x15A24C jsr $1338.l ; 0x15A252 andi.w #$7,d0 ; 0x15A256 ori.w #$1,d0 ;
     * 0x15A25A move.w d0,$16(a1) ; 0x15A25E rts */
    s_1338(m, r, 0x0015A252u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(((uint16_t)r->d[0] & 7u) | 1u);
    wr16(m, a1 + 0x16u, (uint16_t)r->d[0]);

    r->a[7] = sp + 4u;
    return 0;
}
