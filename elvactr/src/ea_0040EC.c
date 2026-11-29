/* ROM 0x0040EC: pop the next long of the script stream at A3 into D0, feed it
 * to the 0x4216 sentinel hook (D0 == 0x3FF0 -> A4+0x44 = 1), latch D0 into
 * A4+0x18, then fall into the shared tail at 0x41FE: store the advanced A3
 * into A4+0x1C and, when the flag bit at A4+0x5E{13} is set and the counter
 * word at A4+0x44 is positive, add that counter to A4+0xB6.  A3 += 4, D0 holds
 * the popped long; no other register changes. */
#include "ea_auto.h"

/* ROM 0x004216: sentinel check shared by the 0x40E0/0x40EC tails.  Reads D0,
 * sets the A4+0x44 word to 1 when D0 == 0x3FF0, and pops its return address
 * itself like the callee's rts. */
static void ea_004216_hook(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 4u;                                  /* 0x004224 rts */
    if (r->d[0] == 0x3FF0u)                         /* 0x004216 cmpi.l #$3ff0,d0 */
        wr16(m, r->a[4] + 0x44u, 1u);               /* 0x00421E move.w #1,$44(a4) */
}

int Ea_0040EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t v;

    d0 = rd32(m, r->a[3]);                          /* 0x0040EC move.l (a3)+,d0 */
    r->a[3] = r->a[3] + 4u;
    r->d[0] = d0;

    push_long(m, r, 0x0040F2u);                     /* 0x0040EE bsr.w $4216 */
    ea_004216_hook(m, r);                           /* pops the return address */

    wr32(m, a4 + 0x18u, d0);                        /* 0x0040F2 move.l d0,$18(a4) */

    /* 0x0040F6 bra.w $41fe: shared continuation */
    wr32(m, a4 + 0x1Cu, r->a[3]);                   /* 0x0041FE move.l a3,$1c(a4) */

    /* 0x004202 bftst $5e(a4){13:1} ; 0x004208 beq -> rts.
     * Memory bit fields count from the MSB of the byte at A4+0x5E, so bit
     * offset 13 is word mask 0x0004. */
    if ((rd16(m, a4 + 0x5Eu) & 0x0004u) != 0u) {
        v = rd16(m, a4 + 0x44u);                    /* 0x00420A move.w $44(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
        if ((int16_t)v > 0)                         /* 0x00420E ble -> rts */
            wr16(m, a4 + 0xB6u,                     /* 0x004210 add.w d0,$b6(a4) */
                 (uint16_t)(rd16(m, a4 + 0xB6u) + v));
    }

    r->a[7] = sp + 4u;                              /* 0x004214 rts pops the caller's PC */
    return 0;
}
