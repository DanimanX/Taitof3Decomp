/* ROM 0x09764A: enqueue 0xE2, byte at SP+4, and 0xFF into A5+0x302E serial ring buffer via 0x097786, then flush via Kk_0976F2. */
#include "kk_auto.h"

/* ROM 0x097786: enqueue byte at SP+4 into A5+0x302E ring buffer (write index A5+0x30B0, read index A5+0x30B2). */
static int sKk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x302Eu;                    /* 0x097786 lea.l $302e(a5),a0 */
    uint16_t d0w = rd16(m, a5 + 0x30B0u);          /* 0x09778A move.w $30b0(a5),d0 */

    wr8(m, a0 + (int16_t)d0w, rd8(m, r->a[7] + 4u)); /* 0x09778E move.b $4(a7),(a0,d0.w) */
    d0w = (uint16_t)(d0w + 1u);                    /* 0x097794 addq.w #$1,d0 */
    if (d0w == 0x0080u) {                          /* 0x097796..0x09779A cmpi.w #$80,d0 ; bne.b $9779e */
        d0w = 0u;                                  /* 0x09779C moveq #$0,d0 */
    }
    if (d0w == rd16(m, a5 + 0x30B2u)) {            /* 0x09779E..0x0977A2 cmp.w $30b2(a5),d0 ; bne.b $977a8 */
        r->d[0] = 0u;                              /* 0x0977A4 moveq #$0,d0 */
    } else {
        wr16(m, a5 + 0x30B0u, d0w);                /* 0x0977A8 move.w d0,$30b0(a5) */
        r->d[0] = 1u;                              /* 0x0977AC moveq #$1,d0 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0977AE rts */
    return 0;
}

int Kk_09764A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t arg;

    r->a[7] -= 2u;                                 /* 0x09764A move.b #$e2,-(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x00097652u);                  /* 0x09764E bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                 /* 0x097652 addq.l #$2,a7 */

    arg = rd8(m, r->a[7] + 4u);                    /* 0x097654 move.b $4(a7),-(a7) */
    r->a[7] -= 2u;
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x0009765Cu);                  /* 0x097658 bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                 /* 0x09765C addq.l #$2,a7 */

    r->a[7] -= 2u;                                 /* 0x09765E move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097666u);                  /* 0x097662 bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                 /* 0x097666 addq.l #$2,a7 */

    do {
        push_long(m, r, 0x0009766Cu);              /* 0x097668 bsr.w $976f2 */
        if (Kk_0976F2(m, r) < 0) {
            return -1;
        }
    } while (r->d[0] != 0u);                       /* 0x09766C..0x09766E tst.l d0 ; bne.b $97668 */

    r->a[7] += 4u;                                 /* 0x097670 rts */
    return 0;
}
