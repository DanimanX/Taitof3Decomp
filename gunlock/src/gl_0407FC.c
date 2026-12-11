/* ROM 0x0407FC: set state (+0x04) to 0x040812, set Y velocity (+0x1C) to -+0x64
 * and +0xD4=0xFF, adjust Z velocity (+0x20) toward 0x200 when Z < 0x6000 or
 * toward 0 when Z >= 0x6000, integrate Z and Y, and tail-jump to tick 0x0409BA. */
#include "gl_auto.h"

int Gl_0407FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr32(m, a4 + 0x04u, 0x00040812u);                   /* 0x0407FC move.l #$40812, $4(a4) */
    d0 = (uint32_t)(-(int32_t)rd32(m, a4 + 0x64u));     /* 0x040804 move.l $64(a4), d0 ; 0x040808 neg.l d0 */
    wr32(m, a4 + 0x1Cu, d0);                            /* 0x04080A move.l d0, $1c(a4) */
    wr8(m, a4 + 0xD4u, 0xFFu);                          /* 0x04080E st.b $d4(a4) */

    if ((int32_t)(rd32(m, a4 + 0x10u) - 0x6000u) < 0) { /* 0x040812 cmpi.l #$6000, $10(a4) ; 0x04081A bpl.b $40830 */
        if ((int32_t)(rd32(m, a4 + 0x20u) - 0x200u) < 0) { /* 0x04081C cmpi.l #$200, $20(a4) ; 0x040824 bpl.b $4083e */
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x40u); /* 0x040826 addi.l #$40, $20(a4) */
        }
        goto add_z;                                     /* 0x04082E bra.b $4083e */
    }
    if ((int32_t)rd32(m, a4 + 0x20u) <= 0) {            /* 0x040830 tst.l $20(a4) ; 0x040834 ble.b $40846 */
        goto add_y;
    }
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x40u);   /* 0x040836 subi.l #$40, $20(a4) */

add_z:
    d0 = rd32(m, a4 + 0x20u);                           /* 0x04083E move.l $20(a4), d0 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0);      /* 0x040842 add.l d0, $10(a4) */

add_y:
    d0 = rd32(m, a4 + 0x1Cu);                           /* 0x040846 move.l $1c(a4), d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);      /* 0x04084A add.l d0, $c(a4) */

    return Gl_0409BA(m, r);                             /* 0x04084E jmp $409ba(pc) */
}
