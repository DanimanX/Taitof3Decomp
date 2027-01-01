/* ROM 0x09F678: draw falling character sprite via Pb_09F772, apply gravity +0x2000 to Y velocity/position, and advance (A6) to $9F6C8 on landing at Y >= 0xE0. */
#include "pb_auto.h"

int Pb_09F678(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int rc;

    push_long(m, r, 0x0009F67Cu);                   /* 0x09F678 bsr.w $9f772 */
    if ((rc = Pb_09F772(m, r)) < 0) {
        return rc;
    }

    d0 = rd32(m, a4 + 0x14u);                       /* 0x09F67C move.l $14(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09F680 add.l d0, $c(a4) */
    d0 += 0x00002000u;                              /* 0x09F684 addi.l #$2000, d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x14u, d0);                        /* 0x09F68A move.l d0, $14(a4) */

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x00E0) {    /* 0x09F68E cmpi.w #$e0, $c(a4) */
        wr32(m, r->a[6], 0x0009F678u);              /* 0x09F694 blt.b $9f670 */
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x0035u);                       /* 0x09F696 move.w #$35, -(a7) */
    push_long(m, r, 0x0009F6A0u);                   /* 0x09F69A jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09F6A0 lea.l $2(a7), a7 */

    wr16(m, a4 + 0x0Cu, 0x00E0u);                   /* 0x09F6A4 move.w #$e0, $c(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x09F6AA clr.w $e(a4) */
    wr32(m, a4 + 0x1Cu, 0x00013206u);               /* 0x09F6AE move.l #$13206, $1c(a4) */
    wr8(m, a5 - 0x03EEu, 0xFFu);                    /* 0x09F6B6 st.b -$3ee(a5) */
    wr16(m, a4 + 0x28u, 5u);                        /* 0x09F6BA move.w #$5, $28(a4) */
    wr32(m, r->a[6], 0x0009F6C8u);                  /* 0x09F6C0 move.l #$9f6c8, (a6) */
    r->a[7] += 4u;                                  /* 0x09F6C6 rts */
    return 0;
}
