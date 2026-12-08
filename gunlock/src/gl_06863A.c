/* ROM 0x06863A: per-object tick: if the signed word counter at $66(A4) is >= 0,
 * load $68(A4)/$6C(A4) into D0/D1, D2=0, D3's low word=12, index a word table at
 * 0x686A2 by the counter to get D5's low word, call 0x02D184 with A0=0x000C056C,
 * then decrement the counter at $66(A4). */
#include "gl_auto.h"

int Gl_06863A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t cnt;

    cnt = rd16(m, a4 + 0x0066u);                    /* 0x06863A tst.w $66(a4) */

    if ((int16_t)cnt >= 0) {                        /* 0x06863E bmi.b $68668 */
        r->d[0] = rd32(m, a4 + 0x0068u);            /* 0x068640 move.l $68(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x006Cu);            /* 0x068644 move.l $6c(a4),d1 */
        r->d[2] = 0u;                               /* 0x068648 moveq #$0,d2 (full long) */

        /* 0x06864A move.w #$c,d3 : .w op touches only the LOW word of D3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;

        /* 0x06864E move.w $66(a4),d5 : .w op touches only the LOW word of D5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)cnt;

        /* 0x068652 move.w $686a2(pc,d5.w),d5 : base = extension word 0x068654 +
         * displacement $4E = 0x0686A2, index D5.W scaled by 2; .w op touches only
         * the LOW word of D5 (the high word survives from entry). */
        {
            uint32_t idx  = r->d[5] & 0xFFFFu;
            uint32_t addr = 0x000686A2u + idx * 2u;
            r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)rd16(m, addr);
        }

        r->a[0] = 0x000C056Cu;                      /* 0x068658 lea.l $c056c.l,a0 */

        push_long(m, r, 0x00068664u);               /* 0x06865E jsr $2d184.l */
        Gl_02D184(m, r);                            /* callee pops the return address */

        /* 0x068664 subq.w #$1,$66(a4) */
        wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - 1u));
    }

    r->a[7] = sp + 4u;                              /* 0x068668 rts */
    return 0;
}
