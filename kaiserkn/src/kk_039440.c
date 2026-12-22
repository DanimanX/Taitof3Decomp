/* ROM 0x039440: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_039440(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                          /* 0x039440 movem.l d1, -(a7) */
    push_long(m, r, 0x03944Au);                                        /* 0x039444 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x03944A movem.l (a7)+, d1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x03944E tst.w d0; 0x039450 bmi.b $39460 */
        if ((int16_t)r->d[0] <= 0xA0) {                                /* 0x039452 cmpi.w #$a0, d0; 0x039456 bgt.w $39460 */
            r->d[1] = 0xFFFFFFFFu;                                     /* 0x03945A moveq #$ff, d1 */
            r->d[0] = 0u;                                              /* 0x03945C moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03945E rts */
        }
    }
    if ((r->d[6] & 0x4000000u) == 0u) {                                /* 0x039460 btst.b #$1a, d6; 0x039464 bne.b $3949a */
        if ((int32_t)r->d[6] < 0) {                                    /* 0x039466 tst.l d6; 0x039468 bpl.b $3949a */
            if (rd32(m, r->a[3] + 0x34u) != 0u) {                      /* 0x03946A tst.l $34(a3); 0x03946E beq.b $39480 */
                if (rd16(m, r->a[3] + 0x5Au) == 6u) goto L_03949A;     /* 0x039470 cmpi.w #$6, $5a(a3); 0x039476 beq.b $3949a */
                if ((uint16_t)r->d[2] <= 0x90u) goto L_03948E;         /* 0x039478 cmpi.w #$90, d2; 0x03947C bls.b $3948e */
                goto L_03949A;                                         /* 0x03947E bra.b $3949a */
            }
            if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_039494;       /* 0x039480 cmpi.w #$a, $56(a3); 0x039486 beq.b $39494 */
            if ((uint16_t)r->d[2] > 0x70u) goto L_03949A;              /* 0x039488 cmpi.w #$70, d2; 0x03948C bhi.b $3949a */
L_03948E:
            r->d[1] = 0xFFFFFFFDu;                                     /* 0x03948E moveq #$fd, d1 */
            r->d[0] = 0u;                                              /* 0x039490 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x039492 rts */
L_039494:
            if ((uint16_t)r->d[2] <= 0xA0u) goto L_03948E;             /* 0x039494 cmpi.w #$a0, d2; 0x039498 bls.b $3948e */
        }
    }
L_03949A:
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x03949A moveq #$ff, d0 */
    return rts(m, r);                                                  /* 0x03949C rts */
}
