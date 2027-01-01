/* ROM 0x099CDC: update falling sprite object velocity/position, queue 0x2319C sprite via Pb_002A70, and clear slot handler when A5+0x30E2 != 0 or Y >= 0xE8. */
#include "pb_auto.h"

int Pb_099CDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    int rc;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x099CDC..0x099CE0 tst.b $30e2(a5) ; bne.w $99d28 */
        goto L_099D28;
    }

    d0 = rd32(m, a4 + 0x10u);                       /* 0x099CE4 move.l $10(a4), d0 */
    d1 = rd32(m, a4 + 0x14u);                       /* 0x099CE8 move.l $14(a4), d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);  /* 0x099CEC add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);  /* 0x099CF0 add.l d1, $c(a4) */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + 0x2000u); /* 0x099CF4 addi.l #$2000, $14(a4) */

    push_word(m, r, 0x0000u);                       /* 0x099CFC move.w #$0, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x099D00 move.w #$1a2, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x0Cu));           /* 0x099D04 move.w $c(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x08u));           /* 0x099D08 move.w $8(a4), -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x099D0C move.w #$0, -(a7) */
    push_long(m, r, 0x0002319Cu);                   /* 0x099D10 move.l #$2319c, -(a7) */
    push_long(m, r, 0x00099D1Cu);                   /* 0x099D16 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x099D1C lea.l $e(a7), a7 */

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x00E8) {    /* 0x099D20..0x099D26 cmpi.w #$e8, $c(a4) ; blt.b $99cd4 */
        wr32(m, r->a[6], 0x00099CDCu);              /* re-arm handler at 99cdc via 99cd4 */
        r->a[7] += 4u;
        return 0;
    }

L_099D28:
    wr32(m, r->a[6], 0u);                           /* 0x099D28 clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x099D2A rts */
    return 0;
}
