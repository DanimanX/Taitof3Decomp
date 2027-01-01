/* ROM 0x051436: (0x051436 is mid-instruction of 0x051434 move.w #$1a7, -(a7) in routine 0x05142C..0x05146E): queue 2 palette fade-out-to-white slots via unrelocated kernel entry $3090, save D7 to (A4), and set state (A6) to $132e00. */
#include "pb_auto.h"

static int call_003090(const f3mem_t *m, f3regs_t *r, uint16_t w0, uint16_t w1,
                       uint16_t w2, uint32_t ptr, uint32_t ret_pc)
{
    push_word(m, r, w0);
    push_word(m, r, w1);
    push_word(m, r, w2);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    r->pc = 0x00003090u;
    return 0;
}

int Pb_051436(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0005142Cu: break;
    case 0x00051444u: goto L_051444;
    case 0x00051460u: goto L_051460;
    default: break;
    }

    push_word(m, r, 0x0010u);                       /* 0x05142C move.w #$10, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x051430 move.w #$8, -(a7) */
    push_word(m, r, 0x01A7u);                       /* 0x051434..0x051436 move.w #$1a7, -(a7) */
    push_long(m, r, 0x00124370u);                   /* 0x051438 move.l #$124370, -(a7) */
    push_long(m, r, 0x00051444u);                   /* 0x05143E jsr $3090.l */
    r->pc = 0x00003090u;
    return 0;

L_051444:
    r->a[7] += 0x0Au;                               /* 0x051444 lea.l $a(a7), a7 */
    return call_003090(m, r, 0x0010u, 0x0008u, 0x01A9u, 0x00125B30u, 0x00051460u); /* 0x051448..0x05145A */

L_051460:
    r->a[7] += 0x0Au;                               /* 0x051460 lea.l $a(a7), a7 */
    wr32(m, r->a[4], r->d[7]);                      /* 0x051464 movem.l d7, (a4) */
    wr32(m, r->a[6], 0x00132E00u);                  /* 0x051468 move.l #$132e00, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x05146E rts */
    r->a[7] += 4u;
    return 0;
}
