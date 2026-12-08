/* ROM 0x033298: builds 48 8-byte sprite records walking A0 downwards
 * (subq.l #8,A0), each record = a command word from the inline immediate
 * sequence followed by one word read with -(A4); then sets bits 8/11 of D5
 * and stores it as the final command, followed by a long D1 and a word D4
 * plus one more table word. A4 ends at entry+0x28, A0 at entry-0x190. */
#include "gl_auto.h"

int Gl_033298(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][5] = {
        { 0x7500, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x03329E..0x0332C6 */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x0332D4..0x0332FC */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x03330A..0x033332 */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x033340..0x033368 */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0x0000 }   /* 0x033376..0x033394 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    int b, i, n;

    a4 += 0xAu;                                    /* 0x033298 lea 0xa(a4),a4 */

    for (b = 0; b < 5; b++) {
        n = (b == 4) ? 4 : 5;                      /* 0x03339C goes to the tail */
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            a4 -= 2u;                              /* move.w -(a4),(a0) */
            wr16(m, a0, rd16(m, a4));
        }
        if (b < 4)                                 /* lea 0x14(a4),a4 */
            a4 += 0x14u;                           /* 0x0332CE 0x033304 0x03333A 0x033370 */
    }

    a0 -= 8u;                                      /* 0x03339C subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0x900u);      /* 0x03339E ori.w #$900,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x0333A2 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x0333A4 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x0333A6 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a4 -= 2u;                                      /* 0x0333A8 move.w -(a4),-(a0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x0333AA rts */
    return 0;
}
