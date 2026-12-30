/* ROM 0x060640: enqueue 0xE2, byte arg SP+4, and 0xFF into ring buffer A5-0x8000 via 0x06077C, then flush all bytes via 0x0606E8. */
#include "pb_auto.h"

/* ROM 0x060402: bit-bang 10-bit serial word from SP+4 out to A5-0x7F36 and 0x4A0013. */
static int sPb_060402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7F36u;                /* 0x060402 lea.l -$7f36(a5), a0 */
    uint32_t a1 = 0x004A0013u;                      /* 0x060406 lea.l $4a0013.l, a1 */
    uint16_t d0w = rd16(m, r->a[7] + 4u);           /* 0x06040C move.w $4(a7), d0 */
    uint16_t d1w = 9u;                              /* 0x060410 moveq #$9, d1 */
    uint8_t latch;

    do {                                            /* 0x060412..0x060430 */
        uint16_t c = d0w & 1u;
        d0w >>= 1;                                  /* 0x060412 lsr.w #$1, d0 */
        latch = rd8(m, a0);
        if (c) {                                    /* 0x060414 bcs.b $6041e */
            latch |= 0x01u;                         /* 0x06041E bset.b #$0, (a0) */
        } else {
            latch &= (uint8_t)~0x01u;               /* 0x060416 bclr.b #$0, (a0) */
        }
        wr8(m, a0, latch);
        wr8(m, a1, latch);                          /* 0x06041A/0x060422 move.b (a0), (a1) */
        latch &= (uint8_t)~0x02u;                   /* 0x060424 bclr.b #$1, (a0) */
        wr8(m, a0, latch);
        wr8(m, a1, latch);                          /* 0x060428 */
        latch |= 0x02u;                             /* 0x06042A bset.b #$1, (a0) */
        wr8(m, a0, latch);
        wr8(m, a1, latch);                          /* 0x06042E */
    } while (d1w-- != 0u);                          /* 0x060430 dbra d1, $60412 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x060434 rts */
    return 0;
}

/* ROM 0x0606E8: pop one byte from ring buffer A5-0x8000 and clock it out via 0x060402; return 1 if popped or 0 if empty. */
static int sPb_0606E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x7F7Eu);           /* 0x0606E8 move.w -$7f7e(a5), d0 */
    uint32_t a0;

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a5 - 0x7F80u)) {             /* 0x0606EC..0x0606F0 cmp.w -$7f80(a5), d0 ; beq.b $6071e */
        r->d[0] = 0u;                               /* 0x06071E moveq #$0, d0 */
        r->a[7] += 4u;                              /* 0x060720 rts */
        return 0;
    }

    push_word(m, r, d0w);                           /* 0x0606F2 move.w d0, -(a7) */
    a0 = a5 - 0x8000u;                              /* 0x0606F4 lea.l -$8000(a5), a0 */
    r->a[0] = a0;
    d0w = (uint16_t)((d0w & 0xFF00u) | rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x0606F8 move.b (a0, d0.w), d0 */
    d0w = (uint16_t)((d0w << 1) | 0x0200u);         /* 0x0606FC..0x0606FE asl.w #$1, d0 ; ori.w #$200, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_word(m, r, d0w);                           /* 0x060702 move.w d0, -(a7) */
    push_long(m, r, 0x00060708u);                   /* 0x060704 bsr.w $60402 */
    if (sPb_060402(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x060708 addq.l #$2, a7 */

    d0w = rd16(m, r->a[7]);                         /* 0x06070A move.w (a7)+, d0 */
    r->a[7] += 2u;
    d0w = (uint16_t)(d0w + 1u);                     /* 0x06070C addq.w #$1, d0 */
    if (d0w == 0x0080u) {                           /* 0x06070E..0x060712 cmpi.w #$80, d0 ; bne.b $60716 */
        r->d[0] = 0u;                               /* 0x060714 moveq #$0, d0 */
        d0w = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }
    wr16(m, a5 - 0x7F7Eu, d0w);                     /* 0x060716 move.w d0, -$7f7e(a5) */
    r->d[0] = 1u;                                   /* 0x06071A moveq #$1, d0 */
    r->a[7] += 4u;                                  /* 0x060720 rts */
    return 0;
}

/* ROM 0x06077C: enqueue one byte from SP+4 into ring buffer A5-0x8000, returning 1 on success or 0 if full. */
static int sPb_06077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                     /* 0x06077C lea.l -$8000(a5), a0 */
    uint16_t d0w = rd16(m, a5 - 0x7F80u);           /* 0x060780 move.w -$7f80(a5), d0 */

    r->a[0] = a0;
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w, rd8(m, r->a[7] + 4u)); /* 0x060784 move.b $4(a7), (a0, d0.w) */
    d0w = (uint16_t)(d0w + 1u);                     /* 0x06078A addq.w #$1, d0 */
    if (d0w == 0x0080u) {                           /* 0x06078C..0x060790 cmpi.w #$80, d0 ; bne.b $60794 */
        r->d[0] = 0u;                               /* 0x060792 moveq #$0, d0 */
        d0w = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }

    if (d0w == rd16(m, a5 - 0x7F7Eu)) {             /* 0x060794..0x060798 cmp.w -$7f7e(a5), d0 ; bne.b $6079e */
        r->d[0] = 0u;                               /* 0x06079A moveq #$0, d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0w);                 /* 0x06079E move.w d0, -$7f80(a5) */
        r->d[0] = 1u;                               /* 0x0607A2 moveq #$1, d0 */
    }

    r->a[7] += 4u;                                  /* 0x0607A4 rts */
    return 0;
}

int Pb_060640(const f3mem_t *m, f3regs_t *r)
{
    uint8_t arg;

    r->a[7] -= 2u;                                  /* 0x060640 move.b #$e2, -(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x00060648u);                   /* 0x060644 bsr.w $6077c */
    if (sPb_06077C(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x060648 addq.l #$2, a7 */

    arg = rd8(m, r->a[7] + 4u);                     /* 0x06064A move.b $4(a7), -(a7) */
    r->a[7] -= 2u;
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x00060652u);                   /* 0x06064E bsr.w $6077c */
    if (sPb_06077C(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x060652 addq.l #$2, a7 */

    r->a[7] -= 2u;                                  /* 0x060654 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0006065Cu);                   /* 0x060658 bsr.w $6077c */
    if (sPb_06077C(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x06065C addq.l #$2, a7 */

    do {                                            /* 0x06065E..0x060664 */
        push_long(m, r, 0x00060662u);               /* 0x06065E bsr.w $606e8 */
        if (sPb_0606E8(m, r) < 0) return -1;
    } while (r->d[0] != 0u);                        /* 0x060662..0x060664 tst.l d0 ; bne.b $6065e */

    r->a[7] += 4u;                                  /* 0x060666 rts */
    return 0;
}
