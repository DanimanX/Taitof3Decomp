/* ROM 0x02B568: check incoming projectile distance via Kk_02ACB4 and fighter state D6/D2 to return evasion/guard action code D0/D1. */
#include "kk_auto.h"

int Kk_02B568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);

    push_long(m, r, r->d[1]);                                      /* 0x02B568 movem.l d1,-(a7) */
    push_long(m, r, 0x0002B572u);                                  /* 0x02B56C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }

    r->d[1] = rd32(m, r->a[7]);                                    /* 0x02B572 movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {             /* 0x02B576..0x02B57E tst.w d0 ; bmi.b ; cmpi.w #$a0,d0 ; bgt.w */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x02B582 moveq #$ff,d1 */
        r->d[0] = 0u;                                              /* 0x02B584 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02B586 rts */
        return 0;
    }

    if ((d6 & (1u << 26)) == 0u && (int32_t)d6 < 0) {              /* 0x02B588..0x02B590 btst #$1a,d6 ; bne.b ; tst.l d6 ; bpl.b */
        if (rd32(m, a3 + 0x34u) != 0u) {                           /* 0x02B592..0x02B596 tst.l $34(a3) ; beq.b $2b5a0 */
            if (d2w <= 0x0088u) {                                  /* 0x02B598..0x02B59C cmpi.w #$88,d2 ; bls.b $2b5a6 (else 0x02B59E bra.b $2b5ac) */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x02B5A6 moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x02B5A8 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x02B5AA rts */
                return 0;
            }
        } else {
            if (d2w <= 0x0060u) {                                  /* 0x02B5A0..0x02B5A4 cmpi.w #$60,d2 ; bhi.b $2b5ac */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x02B5A6 moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x02B5A8 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x02B5AA rts */
                return 0;
            }
        }
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x02B5AC moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x02B5AE rts */
    return 0;
}
