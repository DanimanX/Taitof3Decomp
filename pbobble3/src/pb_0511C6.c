/* ROM 0x0511C6: (0x0511C6 is mid-instruction of 0x0511C4 move.w #$1a6, -(a7) in routine $511bc..$51216): queue 3 palette fade-out-to-white slots via unrelocated kernel entry $3090, save D5-D7/A2-A3 to (A4), and set state (A6) to $132ba8. */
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

int Pb_0511C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    switch (r->pc) {
    case 0x000511BCu: break;
    case 0x000511D4u: goto L_0511D4;
    case 0x000511F0u: goto L_0511F0;
    case 0x00051208u: goto L_051208;
    default: break;
    }

    push_word(m, r, 0x0010u);                       /* 0x0511BC move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x0511C0 move.w #$6, -(a7) */
    push_word(m, r, 0x01A6u);                       /* 0x0511C4..0x0511C6 move.w #$1a6, -(a7) */
    push_long(m, r, 0x00127330u);                   /* 0x0511C8 move.l #$127330, -(a7) */
    push_long(m, r, 0x000511D4u);                   /* 0x0511CE jsr $3090.l */
    r->pc = 0x00003090u;
    return 0;

L_0511D4:
    r->a[7] += 0x0Au;                               /* 0x0511D4 lea.l $a(a7), a7 */
    return call_003090(m, r, 0x0010u, 0x0006u, 0x0020u, 0x001299F0u, 0x000511F0u); /* 0x0511D8..0x0511EA */

L_0511F0:
    r->a[7] += 0x0Au;                               /* 0x0511F0 lea.l $a(a7), a7 */
    return call_003090(m, r, 0x0010u, 0x0006u, 0x01A8u, r->a[2], 0x00051208u); /* 0x0511F4..0x051202 */

L_051208:
    r->a[7] += 0x0Au;                               /* 0x051208 lea.l $a(a7), a7 */
    wr32(m, a4 + 0u, r->d[5]);                      /* 0x05120C movem.l d5-d7/a2-a3, (a4) */
    wr32(m, a4 + 4u, r->d[6]);
    wr32(m, a4 + 8u, r->d[7]);
    wr32(m, a4 + 12u, r->a[2]);
    wr32(m, a4 + 16u, r->a[3]);
    wr32(m, r->a[6], 0x00132BA8u);                  /* 0x051210 move.l #$132ba8, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x051216 rts */
    r->a[7] += 4u;
    return 0;
}
