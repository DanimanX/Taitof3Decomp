/* ROM 0x090640: initialize camera/scroll positions, velocities, animation cursor 0x40B012, and phase timer from A4, then advance task to 0x0906AE. */
#include "pb_auto.h"

int Pb_090640(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0, d1;

    wr32(m, a5 + 0x2FF6u, 0u);                  /* 0x090640 clr.l $2ff6(a5) */
    wr32(m, a5 + 0x2FFAu, 0u);                  /* 0x090644 clr.l $2ffa(a5) */
    d0 = rd16(m, a4 + 0x20u);                   /* 0x090648 move.w $20(a4), d0 */
    d1 = rd16(m, a4 + 0x22u);                   /* 0x09064C move.w $22(a4), d1 */
    wr16(m, a5 + 0x2FF6u, d0);                  /* 0x090650 move.w d0, $2ff6(a5) */
    wr16(m, a5 + 0x2FFAu, d1);                  /* 0x090654 move.w d1, $2ffa(a5) */
    d0 = (uint16_t)(-(int16_t)d0);              /* 0x090658 neg.w d0 */
    d1 = (uint16_t)(-(int16_t)d1);              /* 0x09065A neg.w d1 */
    wr16(m, a5 + 0x3006u, d0);                  /* 0x09065C move.w d0, $3006(a5) */
    wr16(m, a5 + 0x300Au, d1);                  /* 0x090660 move.w d1, $300a(a5) */
    wr16(m, a5 + 0x2FF6u, (uint16_t)(rd16(m, a5 + 0x2FF6u) + 0x00A0u)); /* 0x090664 addi.w #$a0, $2ff6(a5) */
    wr16(m, a5 + 0x2FFAu, (uint16_t)(rd16(m, a5 + 0x2FFAu) + 0x0074u)); /* 0x09066A addi.w #$74, $2ffa(a5) */
    wr16(m, a5 + 0x3006u, (uint16_t)(d0 + 0x00A0u)); /* 0x090670 addi.w #$a0, $3006(a5) */
    wr16(m, a5 + 0x300Au, (uint16_t)(d1 + 0x0074u)); /* 0x090676 addi.w #$74, $300a(a5) */
    wr32(m, a5 + 0x2FFEu, rd32(m, a4 + 0x24u)); /* 0x09067C move.l $24(a4), $2ffe(a5) */
    wr32(m, a5 + 0x3002u, rd32(m, a4 + 0x28u)); /* 0x090682 move.l $28(a4), $3002(a5) */

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0040B012u);               /* 0x090688 move.l #$40b012, -(a7) */
    push_long(m, r, rd32(m, a4 + 0x5Cu));       /* 0x09068E move.l $5c(a4), -(a7) */
    push_long(m, r, 0x00090698u);               /* 0x090692 jsr $8a414.l */
    Pb_08A414(m, r);
    r->a[7] += 8u;                              /* 0x090698 addq.w #$8, a7 */

    wr16(m, a5 + 0x300Eu, rd16(m, a4 + 0x2Cu)); /* 0x09069A move.w $2c(a4), $300e(a5) */
    wr16(m, a5 + 0x3010u, 0u);                  /* 0x0906A0 clr.w $3010(a5) */
    wr32(m, a5 + 0x2FEEu, 0x000906AEu);         /* 0x0906A4 move.l #$906ae, $2fee(a5) */
    r->a[7] += 4u;                              /* 0x0906AC rts */
    return 0;
}
