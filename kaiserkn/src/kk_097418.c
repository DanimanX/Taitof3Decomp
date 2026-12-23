/* ROM 0x097418: shift the low 10 bits of the word at 4(A7) out to the serial port 0x4A0013, bit 0 first: bit 0 of the
 * shadow byte A5+0x30AE is the data line, bit 1 the clock (low, then high). */
#include "kk_auto.h"

int Kk_097418(const f3mem_t *m, f3regs_t *r)
{
    int carry;

    r->a[0] = r->a[5] + 0x30AEu;                                   /* 0x097418 lea.l $30ae(a5), a0 */
    r->a[1] = 0x004A0013u;                                         /* 0x09741C lea.l $4a0013.l, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));            /* 0x097422 move.w $4(a7), d0 */
    r->d[1] = 9u;                                                  /* 0x097426 moveq #$9, d1 */
    do {
        carry = (int)(r->d[0] & 1u);
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1)); /* 0x097428 lsr.w #$1, d0 */
        if (!carry) {                                              /* 0x09742A bcs.b $97434 */
            wr8(m, r->a[0], rd8(m, r->a[0]) & 0xFEu);              /* 0x09742C bclr.b #$0, (a0) */
            wr8(m, r->a[1], rd8(m, r->a[0]));                      /* 0x097430 move.b (a0), (a1) ; 0x097432 bra.b $9743a */
        } else {
            wr8(m, r->a[0], rd8(m, r->a[0]) | 0x01u);              /* 0x097434 bset.b #$0, (a0) */
            wr8(m, r->a[1], rd8(m, r->a[0]));                      /* 0x097438 move.b (a0), (a1) */
        }
        wr8(m, r->a[0], rd8(m, r->a[0]) & 0xFDu);                  /* 0x09743A bclr.b #$1, (a0) */
        wr8(m, r->a[1], rd8(m, r->a[0]));                          /* 0x09743E move.b (a0), (a1) */
        wr8(m, r->a[0], rd8(m, r->a[0]) | 0x02u);                  /* 0x097440 bset.b #$1, (a0) */
        wr8(m, r->a[1], rd8(m, r->a[0]));                          /* 0x097444 move.b (a0), (a1) */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));     /* 0x097446 dbra d1, $97428 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x09744A rts */
    return 0;
}
