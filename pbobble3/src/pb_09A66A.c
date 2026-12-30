/* ROM 0x09A66A: tick intro tasks via 0x09A6C2, then stay at 0x09A66A until A5+0x30FD is non-zero before advancing A5+0x30EC to 0x09A67E. */
#include "pb_auto.h"

/* ROM 0x09A6C2: poll player confirmations via Pb_098920 when A5+0x30FD != 0, then tick coroutine tasks via Pb_08A6C0. */
static int sub_09A6C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x30FDu) != 0u) {               /* 0x09A6C2..0x09A6C6 tst.b $30fd(a5) ; beq.b $9a6ce */
        push_long(m, r, 0x0009A6CEu);               /* 0x09A6C8 jsr $98920.l */
        if (Pb_098920(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x0009A6D4u);                   /* 0x09A6CE jsr $8a6c0.l */
    if (Pb_08A6C0(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x09A6D4 rts */
    return 0;
}

int Pb_09A66A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0009A66Eu);                   /* 0x09A66A bsr.w $9a6c2 */
    if (sub_09A6C2(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a5 + 0x30FDu) == 0u) {               /* 0x09A66E..0x09A672 tst.b $30fd(a5) ; beq.b $9a660 */
        wr32(m, a5 + 0x30ECu, 0x0009A66Au);         /* 0x09A660 move.l #$9a66a, $30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A668 rts */
        return 0;
    }

    wr32(m, a5 + 0x30ECu, 0x0009A67Eu);             /* 0x09A674 move.l #$9a67e, $30ec(a5) */
    r->a[7] += 4u;                                  /* 0x09A67C rts */
    return 0;
}
