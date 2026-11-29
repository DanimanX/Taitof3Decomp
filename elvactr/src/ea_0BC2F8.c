/* ROM 0x0BC2F8: gate a per-frame object action on the 0x1338 poll result —
 * when its low 3 bits are clear, and (from 0xBDE8C) its low 2 bits are set,
 * and A5+0x4EB8 is non-zero, it plays sound 0x53, arms script 0x0BC422 and
 * resets the animation cursor at A4+0x34.
 *
 *   0BC2F8  jsr 0x1338 ; andi.w #7,D0 ; bne 0xBC354
 *   0BC304  D1.w = (A4+0x4A) ; D0.w = (A4+0x46) ; addi.w #0 to both (flags only)
 *   0BC314  jsr 0xBDE8C ; andi.w #3,D0 ; beq 0xBC354
 *   0BC320  tst.w (A5+0x4EB8) ; beq 0xBC354
 *   0BC326  (A4+0x4E).w = 6 ; (A4+0x54).w = 0x18
 *   0BC332  push.w #0x53 ; jsr 0x2F3A ; lea 2(A7),A7
 *   0BC340  (A4+0x1C).l = 0x0BC422 ; A0 = A4+0x34 ; (A4+0x20).l = A0
 *   0BC350  (A4+0x44).w = 0
 *   0BC354  rts
 *
 * Every register keeps its value except D0 after the calls, A0 in the body
 * path and A7 (arg pop / rts). The callees save everything they use. */
#include "ea_auto.h"

int Ea_0BC2F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t w;

    /* 0x0BC2F8 jsr 0x1338 */
    push_long(m, r, 0x0BC2FEu);
    Ea_001338(m, r);

    /* 0x0BC2FE andi.w #7,D0 ; 0x0BC302 bne.b 0x0BC354 */
    w = (uint16_t)(r->d[0] & 7u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w != 0u)
        goto done;

    /* 0x0BC304 move.w 0x4A(A4),D1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x4Au);
    /* 0x0BC308 move.w 0x46(A4),D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x46u);
    /* 0x0BC30C/0x0BC310 addi.w #0,D0 / D1: flags only, data untouched */

    /* 0x0BC314 jsr 0xBDE8C */
    push_long(m, r, 0x0BC31Au);
    Ea_0BDE8C(m, r);

    /* 0x0BC31A andi.w #3,D0 ; 0x0BC31E beq.b 0x0BC354 */
    w = (uint16_t)(r->d[0] & 3u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w == 0u)
        goto done;

    /* 0x0BC320 tst.w 0x4EB8(A5) ; 0x0BC324 beq.b 0x0BC354 */
    if (rd16(m, r->a[5] + 0x4EB8u) == 0u)
        goto done;

    /* 0x0BC326 move.w #6,0x4E(A4) */
    wr16(m, r->a[4] + 0x4Eu, 0x0006u);
    /* 0x0BC32C move.w #0x18,0x54(A4) */
    wr16(m, r->a[4] + 0x54u, 0x0018u);

    /* 0x0BC332 move.w #0x53,-(A7) ; 0x0BC336 jsr 0x2F3A */
    push_word(m, r, 0x0053u);
    push_long(m, r, 0x0BC33Cu);
    Ea_002F3A(m, r);
    /* 0x0BC33C lea 2(A7),A7 */
    r->a[7] += 2u;

    /* 0x0BC340 move.l #0x0BC422,0x1C(A4) */
    wr32(m, r->a[4] + 0x1Cu, 0x000BC422u);
    /* 0x0BC348 lea 0x34(A4),A0 ; 0x0BC34C move.l A0,0x20(A4) */
    r->a[0] = r->a[4] + 0x34u;
    wr32(m, r->a[4] + 0x20u, r->a[0]);
    /* 0x0BC350 clr.w 0x44(A4) */
    wr16(m, r->a[4] + 0x44u, 0u);

done:
    /* 0x0BC354 rts */
    r->a[7] = sp + 4u;
    return 0;
}
