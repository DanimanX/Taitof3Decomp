/* ROM 0x15BD08: arm the elevator-car "arrived/stop" state on object A4 --
 * clear +0x5E, state 3, +0x56 = 1, +0x52 = 0, +0x54 = 2, step vector
 * 0x15BD3E -- then tail-jump into 0x3A4A, which installs the four renderer
 * slots, points +0x20 at A4+0x34 and the A6 step vector at 0x3A7A.
 *
 *   15BD08  clr.w $5e(a4) ; move.w #$3,$4e(a4) ; move.w #$1,$56(a4)
 *   15BD18  move.w #$0,$52(a4) ; move.w #$2,$54(a4)
 *   15BD24  move.l #$15bd3e,$1c(a4) ; lea $34(a4),a0 ; move.l a0,$20(a4)
 *   15BD34  clr.w $44(a4) ; jmp $3a4a.l   (0x3A4A ends in rts)
 */
#include "ea_auto.h"

/* ROM 0x003A4A: install the four fixed renderer slots on A4, point +0x20 at
 * A4+0x34, set the A6 step vector to 0x3A7A and store it at (A4). rts. */
static int s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);              /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);              /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);              /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);              /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                          /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                          /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* rts */
    return 0;
}

int Ea_15BD08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x5Eu, 0u);                       /* 0x15BD08 clr.w $5e(a4) */
    wr16(m, a4 + 0x4Eu, 0x0003u);                  /* 0x15BD0C */
    wr16(m, a4 + 0x56u, 0x0001u);                  /* 0x15BD12 */
    wr16(m, a4 + 0x52u, 0x0000u);                  /* 0x15BD18 */
    wr16(m, a4 + 0x54u, 0x0002u);                  /* 0x15BD1E */
    wr32(m, a4 + 0x1Cu, 0x0015BD3Eu);              /* 0x15BD24 */
    r->a[0] = a4 + 0x34u;                          /* 0x15BD2C lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x15BD30 */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x15BD34 clr.w $44(a4) */

    return s_3a4a(m, r);                           /* 0x15BD38 jmp $3a4a */
}
