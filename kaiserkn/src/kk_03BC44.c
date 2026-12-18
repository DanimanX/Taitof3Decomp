/* ROM 0x03BC44: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

int Kk_03BC44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d2 = r->d[2];
    uint32_t d6 = r->d[6];
    uint16_t d0w;

    push_long(m, r, r->d[1]);                                      /* 0x03BC44 movem.l d1,-(a7) */
    push_long(m, r, 0x0003BC4Eu);                                  /* 0x03BC48 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x03BC4E movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {             /* 0x03BC52..0x03BC5A tst.w d0 ; bmi ; cmpi.w #$a0,d0 ; bgt */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x03BC5E moveq #$ff,d1 */
        r->d[0] = 0u;                                              /* 0x03BC60 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x03BC62 rts */
        return 0;
    }

    if ((d6 & 0x04000000u) == 0u && (int32_t)d6 < 0) {             /* 0x03BC64..0x03BC6C btst #$1a,d6 ; bne ; tst.l d6 ; bpl */
        if (rd32(m, a3 + 0x34u) != 0u && rd16(m, a3 + 0x5Au) != 6u) { /* 0x03BC6E..0x03BC7A tst.l $34(a3) ; beq ; cmpi.w #6,$5a(a3) ; beq */
            if ((uint16_t)d2 <= 0x00B0u) {                         /* 0x03BC7C..0x03BC80 cmpi.w #$b0,d2 ; bls */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x03BC92 moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x03BC94 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x03BC96 rts */
                return 0;
            }
        } else {
            if (rd16(m, a3 + 0x56u) == 0x000Au) {                  /* 0x03BC84..0x03BC8A cmpi.w #$a,$56(a3) ; beq */
                if ((uint16_t)d2 <= 0x00A8u) {                     /* 0x03BC98..0x03BC9C cmpi.w #$a8,d2 ; bls */
                    r->d[1] = 0xFFFFFFFDu;                         /* 0x03BC92 moveq #$fd,d1 */
                    r->d[0] = 0u;                                  /* 0x03BC94 moveq #$0,d0 */
                    r->a[7] += 4u;                                 /* 0x03BC96 rts */
                    return 0;
                }
            } else if ((uint16_t)d2 <= 0x0088u) {                  /* 0x03BC8C..0x03BC90 cmpi.w #$88,d2 ; bhi */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x03BC92 moveq #$fd,d1 */
                r->d[0] = 0u;                                      /* 0x03BC94 moveq #$0,d0 */
                r->a[7] += 4u;                                     /* 0x03BC96 rts */
                return 0;
            }
        }
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x03BC9E moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x03BCA0 rts */
    return 0;
}
