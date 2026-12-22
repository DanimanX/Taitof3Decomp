/* ROM 0x03BC44: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03BC44(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                          /* 0x03BC44 movem.l d1, -(a7) */
    push_long(m, r, 0x03BC4Eu);                                        /* 0x03BC48 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x03BC4E movem.l (a7)+, d1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x03BC52 tst.w d0; 0x03BC54 bmi.b $3bc64 */
        if ((int16_t)r->d[0] <= 0xA0) {                                /* 0x03BC56 cmpi.w #$a0, d0; 0x03BC5A bgt.w $3bc64 */
            r->d[1] = 0xFFFFFFFFu;                                     /* 0x03BC5E moveq #$ff, d1 */
            r->d[0] = 0u;                                              /* 0x03BC60 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03BC62 rts */
        }
    }
    if ((r->d[6] & 0x4000000u) == 0u) {                                /* 0x03BC64 btst.b #$1a, d6; 0x03BC68 bne.b $3bc9e */
        if ((int32_t)r->d[6] < 0) {                                    /* 0x03BC6A tst.l d6; 0x03BC6C bpl.b $3bc9e */
            if (rd32(m, r->a[3] + 0x34u) != 0u) {                      /* 0x03BC6E tst.l $34(a3); 0x03BC72 beq.b $3bc84 */
                if (rd16(m, r->a[3] + 0x5Au) != 6u) {                  /* 0x03BC74 cmpi.w #$6, $5a(a3); 0x03BC7A beq.b $3bc84 */
                    if ((uint16_t)r->d[2] <= 0xB0u) goto L_03BC92;     /* 0x03BC7C cmpi.w #$b0, d2; 0x03BC80 bls.b $3bc92 */
                    goto L_03BC9E;                                     /* 0x03BC82 bra.b $3bc9e */
                }
            }
            if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_03BC98;       /* 0x03BC84 cmpi.w #$a, $56(a3); 0x03BC8A beq.b $3bc98 */
            if ((uint16_t)r->d[2] > 0x88u) goto L_03BC9E;              /* 0x03BC8C cmpi.w #$88, d2; 0x03BC90 bhi.b $3bc9e */
L_03BC92:
            r->d[1] = 0xFFFFFFFDu;                                     /* 0x03BC92 moveq #$fd, d1 */
            r->d[0] = 0u;                                              /* 0x03BC94 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03BC96 rts */
L_03BC98:
            if ((uint16_t)r->d[2] <= 0xA8u) goto L_03BC92;             /* 0x03BC98 cmpi.w #$a8, d2; 0x03BC9C bls.b $3bc92 */
        }
    }
L_03BC9E:
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x03BC9E moveq #$ff, d0 */
    return rts(m, r);                                                  /* 0x03BCA0 rts */
}
