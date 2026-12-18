/* ROM 0x09752A: enqueue (stack byte SP+4 | 0xC0) followed by 0xFF into A5+0x302E serial ring buffer via 0x097786. */
#include "kk_auto.h"

/* ROM 0x097786: enqueue byte at SP+4 into A5+0x302E ring buffer (write index A5+0x30B0, read index A5+0x30B2). */
static int sKk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x302Eu;                                    /* 0x097786 lea.l $302e(a5),a0 */
    uint16_t d0w = rd16(m, a5 + 0x30B0u);                          /* 0x09778A move.w $30b0(a5),d0 */

    wr8(m, a0 + (int16_t)d0w, rd8(m, r->a[7] + 4u));               /* 0x09778E move.b $4(a7),(a0,d0.w) */
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x097794 addq.w #$1,d0 */
    if (d0w == 0x0080u) {                                          /* 0x097796..0x09779A cmpi.w #$80,d0 ; bne.b $9779e */
        d0w = 0u;                                                  /* 0x09779C moveq #$0,d0 */
    }
    if (d0w == rd16(m, a5 + 0x30B2u)) {                            /* 0x09779E..0x0977A2 cmp.w $30b2(a5),d0 ; bne.b $977a8 */
        r->d[0] = 0u;                                              /* 0x0977A4 moveq #$0,d0 */
    } else {
        wr16(m, a5 + 0x30B0u, d0w);                                /* 0x0977A8 move.w d0,$30b0(a5) */
        r->d[0] = 1u;                                              /* 0x0977AC moveq #$1,d0 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0977AE rts */
    return 0;
}

int Kk_09752A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t cmd;

    push_long(m, r, r->a[6]);                                      /* 0x09752A link.w a6,#$0 */
    r->a[6] = r->a[7];

    cmd = (uint8_t)(rd8(m, r->a[6] + 8u) | 0xC0u);                 /* 0x09752E..0x097532 move.b $8(a6),d0 ; ori.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;                                                 /* 0x097536 move.b d0,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x0009753Cu);                                  /* 0x097538 bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x09753C addq.l #$2,a7 */

    r->a[7] -= 2u;                                                 /* 0x09753E move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097546u);                                  /* 0x097542 bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x097546 addq.l #$2,a7 */

    r->a[7] = r->a[6];                                             /* 0x097548 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x09754A rts */
    return 0;
}
