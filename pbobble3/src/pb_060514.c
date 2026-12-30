/* ROM 0x060514: enqueue (arg0 | 0xC0) followed by 0xFF into the 128-byte ring buffer at A5-0x8000 via 0x06077C. */
#include "pb_auto.h"

/* ROM 0x06077C: push one byte from SP+4 into the 128-byte ring buffer at A5-0x8000 (write idx A5-0x7F80, read idx A5-0x7F7E), returning 1 on success or 0 if full. */
static int sPb_06077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                     /* 0x06077C lea.l -$8000(a5),a0 */
    uint16_t d0w = rd16(m, a5 - 0x7F80u);           /* 0x060780 move.w -$7f80(a5),d0 */

    r->a[0] = a0;
    /* 0x060784 move.b $4(a7),(a0,d0.w) */
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w, rd8(m, r->a[7] + 4u));
    d0w = (uint16_t)(d0w + 1u);                     /* 0x06078A addq.w #$1,d0 */
    if (d0w == 0x0080u) {                           /* 0x06078C..0x060790 cmpi.w #$80,d0 ; bne.b $60794 */
        r->d[0] = 0u;                               /* 0x060792 moveq #$0,d0 */
        d0w = 0u;
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    }

    if (d0w == rd16(m, a5 - 0x7F7Eu)) {             /* 0x060794..0x060798 cmp.w -$7f7e(a5),d0 ; bne.b $6079e */
        r->d[0] = 0u;                               /* 0x06079A moveq #$0,d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0w);                 /* 0x06079E move.w d0,-$7f80(a5) */
        r->d[0] = 1u;                               /* 0x0607A2 moveq #$1,d0 */
    }

    r->a[7] += 4u;                                  /* 0x0607A4 rts */
    return 0;
}

int Pb_060514(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint8_t d0b;

    wr32(m, a6, r->a[6]);                           /* 0x060514 link.w a6,#$0 */
    r->a[6] = a6;
    r->a[7] = a6;

    d0b = rd8(m, a6 + 8u);                          /* 0x060518 move.b $8(a6),d0 */
    d0b |= 0xC0u;                                   /* 0x06051C ori.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    r->a[7] -= 2u;                                  /* 0x060520 move.b d0,-(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x00060526u);                   /* 0x060522 bsr.w $6077c */
    sPb_06077C(m, r);
    r->a[7] += 2u;                                  /* 0x060526 addq.l #$2,a7 */

    r->a[7] -= 2u;                                  /* 0x060528 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00060530u);                   /* 0x06052C bsr.w $6077c */
    sPb_06077C(m, r);
    r->a[7] += 2u;                                  /* 0x060530 addq.l #$2,a7 */

    r->a[7] = a6;                                   /* 0x060532 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;                              /* 0x060534 rts */
    return 0;
}
