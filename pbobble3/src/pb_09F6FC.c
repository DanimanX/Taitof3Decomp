/* ROM 0x09F6FC: draw sprite via Pb_09F772, advance X/Y position and gravity +0x2000, and loop until Y >= 0xE0, then play sound 0x35 and advance state (A6) to 09F746. */
#include "pb_auto.h"

int Pb_09F6FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    int rc;

    push_long(m, r, 0x0009F700u);                   /* 0x09F6FC bsr.w $9f772 */
    if ((rc = Pb_09F772(m, r)) < 0) {
        return rc;
    }

    d0 = rd32(m, a4 + 0x10u);                       /* 0x09F700 move.l $10(a4), d0 */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d0);        /* 0x09F704 add.l d0, $8(a4) */
    d0 = rd32(m, a4 + 0x14u);                       /* 0x09F708 move.l $14(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09F70C add.l d0, $c(a4) */
    d0 += 0x00002000u;                              /* 0x09F710 addi.l #$2000, d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x14u, d0);                        /* 0x09F716 move.l d0, $14(a4) */

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x00E0) {    /* 0x09F71A..0x09F720 cmpi.w #$e0, $c(a4) ; blt.b $9f6f4 */
        wr32(m, r->a[6], 0x0009F6FCu);              /* state-rearm thunk at 9f6f4 */
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x0035u);                       /* 0x09F722 move.w #$35, -(a7) */
    push_long(m, r, 0x0009F72Cu);                   /* 0x09F726 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09F72C lea.l $2(a7), a7 */

    wr32(m, a4 + 0x1Cu, 0x00013206u);               /* 0x09F730 move.l #$13206, $1c(a4) */
    wr16(m, a4 + 0x28u, 5u);                        /* 0x09F738 move.w #$5, $28(a4) */
    wr32(m, r->a[6], 0x0009F746u);                  /* 0x09F73E move.l #$9f746, (a6) */
    r->a[7] += 4u;                                  /* 0x09F744 rts */
    return 0;
}
