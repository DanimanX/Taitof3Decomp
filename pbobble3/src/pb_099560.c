/* ROM 0x099560: continue-screen timer/flag state handler; triggers palette/slot reset via Pb_002EE4 and Pb_0994CA on input or advances A5+0x30D6. */
#include "pb_auto.h"

int Pb_099560(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30CFu) != 0u) {               /* 0x099560..0x099568 tst.b $30cf(a5) ; sne.b $30e2(a5) ; bne.b $99572 */
        wr8(m, a5 + 0x30E2u, 0xFFu);
        push_long(m, r, 0x00099578u);               /* 0x099572 jsr $2ee4.l */
        if ((rc = Pb_002EE4(m, r)) < 0) {
            return rc;
        }
        push_long(m, r, 0x0009957Cu);               /* 0x099578 bsr.w $994ca */
        if ((rc = Pb_0994CA(m, r)) < 0) {
            return rc;
        }
        wr32(m, a5 + 0x30D6u, 0x00099696u);         /* 0x09957C..0x09968C bra.w $9968c ; move.l #$99696, $30d6(a5) */
        r->a[7] += 4u;                              /* 0x099694 rts */
        return 0;
    }

    wr8(m, a5 + 0x30E2u, 0x00u);                    /* 0x099564 sne.b $30e2(a5) */
    {
        uint16_t cnt = (uint16_t)(rd16(m, a5 - 0x03F4u) - 1u); /* 0x09956A subq.w #$1, -$3f4(a5) */
        wr16(m, a5 - 0x03F4u, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x09956E bpl.b $99556 */
            wr32(m, a5 + 0x30D6u, 0x00099560u);     /* 0x099556 move.l #$99560, $30d6(a5) */
            r->a[7] += 4u;                          /* 0x09955E rts */
            return 0;
        }
    }

    push_long(m, r, r->d[0]);                       /* 0x099580 movem.l d0, -(a7) */
    wr32(m, a5 - 0x03EEu, rd32(m, a5 - 0x03EEu) | 1u); /* 0x099584..0x09958C move.l -$3ee(a5),d0 ; bset #0,d0 ; move.l d0,-$3ee(a5) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099590 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x30D6u, 0x0009959Eu);             /* 0x099594 move.l #$9959e, $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x09959C rts */
    return 0;
}
