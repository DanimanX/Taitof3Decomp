/* ROM 0x000640: queue a three-byte sound/command packet (0xE2, the caller's
 * stack argument byte, 0xFF) through the 0x80-byte ring at 0x400000 and then
 * drain it with 0x0006E8 until that reports an empty queue:
 *
 *   000640  push.b 0xE2 ; bsr 0x077C ; SP += 2
 *   00064A  push.b (4,SP) (the caller's arg) ; bsr 0x077C ; SP += 2
 *   000654  push.b 0xFF ; bsr 0x077C ; SP += 2
 *   00065E  bsr 0x0006E8 ; tst.l d0 ; bne 0x00065E
 *   000666  rts
 *
 * 0x077C appends one byte at 0x400000 + w[A5-0x7F80], wraps the write index at
 * 0x80 and refuses (D0 = 0) when it would collide with the read index
 * w[A5-0x7F7E]. */
#include "ea_auto.h"

/* ROM 0x00077C: enqueue the byte at (4,SP) in the 0x400000 ring; D0 = 1 when
 * it was stored, 0 when the ring is full. */
static int s_077c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;
    uint8_t arg;

    r->a[0] = a5 - 0x8000u;                         /* 0x00077C lea.l -$8000(a5),a0 */
    d0 = rd16(m, a5 - 0x7F80u);                     /* 0x000780 move.w -$7f80(a5),d0 */
    arg = rd8(m, r->a[7] + 4u);                     /* 0x000784 move.b $4(a7),(a0,d0.w) */
    wr8(m, r->a[0] + d0, arg);

    d0 = (uint16_t)(d0 + 1u);                       /* 0x00078A addq.w #1,d0 */
    if (d0 == 0x0080u)                              /* 0x00078C/0x000790 */
        d0 = 0u;                                    /* 0x000792 moveq #0,d0 */

    /* 0x000794 cmp.w -$7f7e(a5),d0 ; 0x000798 bne.b 0x00079E */
    if (d0 == rd16(m, a5 - 0x7F7Eu)) {
        r->d[0] = 0u;                               /* 0x00079A moveq #0,d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0);                  /* 0x00079E */
        r->d[0] = 1u;                               /* 0x0007A2 moveq #1,d0 */
    }

    r->a[7] += 4u;                                  /* 0x0007A4 rts */
    return 0;
}

int Ea_000640(const f3mem_t *m, f3regs_t *r)
{
    uint8_t arg;

    r->a[7] -= 2u;                                  /* 0x000640 move.b #$e2,-(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x000648u);
    s_077c(m, r);  /* 0x000644 bsr 0x077C */
    r->a[7] += 2u;                                  /* 0x000648 addq.l #2,a7 */

    arg = rd8(m, r->a[7] + 4u);                     /* 0x00064A move.b (4,SP),-(a7) */
    r->a[7] -= 2u;
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x000652u);
    s_077c(m, r);  /* 0x00064E bsr 0x077C */
    r->a[7] += 2u;                                  /* 0x000652 addq.l #2,a7 */

    r->a[7] -= 2u;                                  /* 0x000654 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00065Cu);
    s_077c(m, r);  /* 0x000658 bsr 0x077C */
    r->a[7] += 2u;                                  /* 0x00065C addq.l #2,a7 */

    /* 0x00065E bsr 0x0006E8 ; 0x000662 tst.l d0 ; 0x000664 bne.b 0x00065E */
    for (;;) {
        uint32_t a5 = r->a[5];
        int had_byte = rd16(m, a5 - 0x7F7Eu) != rd16(m, a5 - 0x7F80u);

        push_long(m, r, 0x000662u);
        Ea_0006E8(m, r);
        if (had_byte)
            r->d[1] = 0x0000FFFFu;   /* 0x000430 dbra leaves D1 = -1; Ea_0006E8's
                                        0x000402 helper stops one step earlier */
        if (r->d[0] == 0u)
            break;
    }

    r->a[7] += 4u;                                  /* 0x000666 rts */
    return 0;
}
