/* DATA 0x0084DA-0x0084E9: shift, mask and the texts D (2P) / E (1P), read by 0x008676 through A1
 * DATA 0x0084F4-0x008503: shift, mask and the texts INVERT / NORMAL, read by 0x008676 through A1
 * DATA 0x00850E-0x00851D: shift, mask and the texts WITHOUT / WITH, read by 0x008676 through A1
 * DATA 0x008528-0x008545: shift, mask and the texts EASY / NORMAL / HARD / VERY HARD, read by 0x008676 through A1
 * DATA 0x008550-0x00856D: shift, mask and the texts FAST / MIDDLE / SLOW / VERY SLOW, read by 0x008676 through A1
 * DATA 0x008578-0x008587: shift, mask and the texts WITHOUT / WITH, read by 0x008676 through A1
 * DATA 0x008592-0x0085A1: shift, mask and the texts WITHOUT / WITH, read by 0x008676 through A1
 * DATA 0x0085AC-0x0085C9: shift, mask and the texts SLOW / MIDDLE / FAST / VERY FAST, read by 0x008676 through A1
 * DATA 0x0085D4-0x0085E9: shift, mask and the texts 6 TRIGGER / 5 TRIGGER, read by 0x008676 through A1
 * DATA 0x0085F4-0x008603: shift, mask and the texts WITH / WITHOUT, read by 0x008676 through A1 */
/* ROM 0x0084D0: menu items of the configuration page, called through the records of the lists 0x008084, 0x008142 and 0x00824C: game style, 0x0084EA monitor, 0x008504 attract sound, 0x00851E difficulty, 0x008546 timer, 0x00856E continue play, 0x008588 blood mode, 0x0085A2 game speed, 0x0085CA control, 0x0085EA BGM */
#include "kk_auto.h"

int Kk_0084D0(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x000084D0u: goto L_0084D0;
    case 0x000084EAu: goto L_0084EA;
    case 0x00008504u: goto L_008504;
    case 0x0000851Eu: goto L_00851E;
    case 0x00008546u: goto L_008546;
    case 0x0000856Eu: goto L_00856E;
    case 0x00008588u: goto L_008588;
    case 0x000085A2u: goto L_0085A2;
    case 0x000085CAu: goto L_0085CA;
    case 0x000085EAu: goto L_0085EA;
    default: return -1;
    }

L_0084D0:
    r->a[1] = 0x000084DAu;                                             /* 0x0084D0 lea.l $84da(pc), a1 */
    push_long(m, r, 0x000084D8u);                                      /* 0x0084D4 jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0084D8 rts  */
    return 0;
L_0084EA:
    r->a[1] = 0x000084F4u;                                             /* 0x0084EA lea.l $84f4(pc), a1 */
    push_long(m, r, 0x000084F2u);                                      /* 0x0084EE jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0084F2 rts  */
    return 0;
L_008504:
    r->a[1] = 0x0000850Eu;                                             /* 0x008504 lea.l $850e(pc), a1 */
    push_long(m, r, 0x0000850Cu);                                      /* 0x008508 jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x00850C rts  */
    return 0;
L_00851E:
    r->a[1] = 0x00008528u;                                             /* 0x00851E lea.l $8528(pc), a1 */
    push_long(m, r, 0x00008526u);                                      /* 0x008522 jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x008526 rts  */
    return 0;
L_008546:
    r->a[1] = 0x00008550u;                                             /* 0x008546 lea.l $8550(pc), a1 */
    push_long(m, r, 0x0000854Eu);                                      /* 0x00854A jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x00854E rts  */
    return 0;
L_00856E:
    r->a[1] = 0x00008578u;                                             /* 0x00856E lea.l $8578(pc), a1 */
    push_long(m, r, 0x00008576u);                                      /* 0x008572 jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x008576 rts  */
    return 0;
L_008588:
    r->a[1] = 0x00008592u;                                             /* 0x008588 lea.l $8592(pc), a1 */
    push_long(m, r, 0x00008590u);                                      /* 0x00858C jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x008590 rts  */
    return 0;
L_0085A2:
    r->a[1] = 0x000085ACu;                                             /* 0x0085A2 lea.l $85ac(pc), a1 */
    push_long(m, r, 0x000085AAu);                                      /* 0x0085A6 jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0085AA rts  */
    return 0;
L_0085CA:
    r->a[1] = 0x000085D4u;                                             /* 0x0085CA lea.l $85d4(pc), a1 */
    push_long(m, r, 0x000085D2u);                                      /* 0x0085CE jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0085D2 rts  */
    return 0;
L_0085EA:
    r->a[1] = 0x000085F4u;                                             /* 0x0085EA lea.l $85f4(pc), a1 */
    push_long(m, r, 0x000085F2u);                                      /* 0x0085EE jsr $8676(pc) */
    r->pc = 0x00008676u;
    if (Kk_008676(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0085F2 rts  */
    return 0;
}
