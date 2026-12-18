/* ROM 0x039440: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

int Kk_039440(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d2 = r->d[2];
    uint32_t d6 = r->d[6];
    uint16_t d0w;

    push_long(m, r, r->d[1]);                                      /* 0x039440 movem.l d1,-(a7) */
    push_long(m, r, 0x0003944Au);                                  /* 0x039444 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x03944A movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {             /* 0x03944E..0x039456 tst.w d0 ; bmi ; cmpi.w #$a0,d0 ; bgt */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x03945A moveq #$ff,d1 */
        r->d[0] = 0u;                                              /* 0x03945C moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x03945E rts */
        return 0;
    }

    if ((d6 & 0x04000000u) == 0u && (int32_t)d6 < 0) {             /* 0x039460..0x039468 btst #$1a,d6 ; bne ; tst.l d6 ; bpl */
        if (rd32(m, a3 + 0x34u) != 0u) {                           /* 0x03946A..0x03946E tst.l $34(a3) ; beq */
            if (rd16(m, a3 + 0x5Au) != 6u && (uint16_t)d2 <= 0x0090u) { /* 0x039470..0x03947C cmpi.w #6,$5a(a3) ; beq ; cmpi.w #$90,d2 ; bls */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x03948E moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x039490 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x039492 rts */
                return 0;
            }
        } else {
            if (rd16(m, a3 + 0x56u) == 0x000Au) {                  /* 0x039480..0x039486 cmpi.w #$a,$56(a3) ; beq */
                if ((uint16_t)d2 <= 0x00A0u) {                     /* 0x039494..0x039498 cmpi.w #$a0,d2 ; bls */
                    r->d[1] = 0xFFFFFFFDu;                         /* 0x03948E moveq #$fd,d1 */
                    r->d[0] = 0u;                                  /* 0x039490 moveq #$0,d0 */
                    r->a[7] += 4u;                                 /* 0x039492 rts */
                    return 0;
                }
            } else if ((uint16_t)d2 <= 0x0070u) {                  /* 0x039488..0x03948C cmpi.w #$70,d2 ; bhi */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x03948E moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x039490 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x039492 rts */
                return 0;
            }
        }
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x03949A moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x03949C rts */
    return 0;
}
