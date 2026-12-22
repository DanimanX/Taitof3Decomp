/* ROM 0x02DC08: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

int Kk_02DC08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d2 = r->d[2];
    uint32_t d6 = r->d[6];
    uint16_t d0w;

    push_long(m, r, r->d[1]);                                      /* 0x02DC08 movem.l d1,-(a7) */
    push_long(m, r, 0x0002DC12u);                                  /* 0x02DC0C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x02DC12 movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {             /* 0x02DC16..0x02DC1E tst.w d0 ; bmi ; cmpi.w #$a0,d0 ; bgt */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x02DC22 moveq #$ff,d1 */
        r->d[0] = 0u;                                              /* 0x02DC24 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02DC26 rts */
        return 0;
    }

    if ((d6 & 0x04000000u) == 0u && (int32_t)d6 < 0) {             /* 0x02DC28..0x02DC30 btst #$1a,d6 ; bne ; tst.l d6 ; bpl */
        if (rd32(m, a3 + 0x34u) != 0u && rd16(m, a3 + 0x58u) != 6u) { /* 0x02DC32..0x02DC3E tst.l $34(a3) ; beq ; cmpi.w #6,$58(a3) ; beq */
            if ((uint16_t)d2 <= 0x0088u) {                         /* 0x02DC40..0x02DC44 cmpi.w #$88,d2 ; bls (else 0x02DC46 bra.b $2dc54) */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x02DC4E moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x02DC50 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x02DC52 rts */
                return 0;
            }
        } else {
            if ((uint16_t)d2 <= 0x0058u) {                         /* 0x02DC48..0x02DC4C cmpi.w #$58,d2 ; bhi */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x02DC4E moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x02DC50 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x02DC52 rts */
                return 0;
            }
        }
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x02DC54 moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x02DC56 rts */
    return 0;
}
