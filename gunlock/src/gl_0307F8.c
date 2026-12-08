/* ROM 0x0307F8: for two 8-bit masks at (A0) and 2(A0), promote each set bit that has a live
   0x1C0-stride entry at A5+0x4648 / A5+0x5448 into D1 (11-bit offset + 2-bit plane in the top). */
#include "gl_auto.h"

/* Per-bit scan of one mask over 8 entries of stride 0x1C0 starting at BASE.
   No capture reaches 0x0307FE..0x030838 / 0x030840..0x03087A (both masks are 0 in every
   captured call), so those addresses are marked not-counted below. */
static void a1_scan8(const f3mem_t *m, f3regs_t *r, uint32_t base)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = base;
    uint16_t d0w = 0u;
    uint16_t d1w, w;

    r->d[0] = 0u;                                      /* 0x030802/0x030844 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[2] = 8u;                                      /* 0x030804/0x030846 (no capture reaches it yet, not counted) moveq #$8, d2 */
    for (;;) {
        /* 0x030806/0x030848 (no capture reaches it yet, not counted) btst.l d0, d3 ; 0x030808/0x03084A beq */
        if ((r->d[3] & (1u << (d0w & 31u))) != 0u) {
            /* 0x03080A tst.w (a1) ; 0x03080C beq
               0x03080E tst.b -$34ee(a5) ; 0x030812 beq */
            if (rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                d1w = (uint16_t)r->d[1];
                push_word(m, r, d1w);                  /* 0x030814 (no capture reaches it yet, not counted) move.w d1, -(a7) */
                w = (uint16_t)((d1w & 0x3FFFu) + 0x0010u); /* 0x030816 andi.w #$3fff ; 0x03081A addi.w #$10 */
                if (w > 0x3FFFu) {                     /* 0x03081E cmpi.w #$3fff ; 0x030822 bls */
                    w = 0x3FFFu;                       /* 0x030824 move.w #$3fff, (a7) */
                }
                wr16(m, r->a[7], w);
                r->a[7] += 2u;                         /* 0x03082E add.w (a7)+, d1 */
                d1w = (uint16_t)(((uint16_t)rd16(m, a1) | d1w) & 0xC000u); /* 0x030828 or.w (a1), d1 ; 0x03082A andi.w #$c000, d1 */
                d1w = (uint16_t)(d1w + w);
                r->d[1] = set_word(r->d[1], d1w);
            }
        }
        a1 += 0x1C0u;                                  /* 0x030830 (no capture reaches it yet, not counted) lea.l $1c0(a1), a1 */
        d0w = (uint16_t)(d0w + 1u);                    /* 0x030834 addq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (!(d0w < (uint16_t)r->d[2])) {              /* 0x030836 cmp.w d2, d0 ; 0x030838 bcs */
            break;
        }
    }
}

int Gl_0307F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b;

    r->d[1] = 0u;                                      /* 0x0307F8 moveq #$0, d1 */
    b = rd8(m, r->a[0]);                               /* 0x0307FA move.b (a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                     /* 0x0307FC beq.b $3083a */
        /* 0x0307FE lea.l $4648(a5), a1 .. 0x030838 bcs (8 planes) */
        a1_scan8(m, r, a5 + 0x4648u);
    }

    b = rd8(m, r->a[0] + 2u);                          /* 0x03083A move.b $2(a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                     /* 0x03083E beq.b $3087c */
        /* 0x030840 lea.l $5448(a5), a1 .. 0x03087A bcs (8 planes) */
        a1_scan8(m, r, a5 + 0x5448u);
    }

    /* 0x03087C tst.w d1 (flags only) ; 0x03087E rts */
    r->a[7] += 4u;
    return 0;
}
