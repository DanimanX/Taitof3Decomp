/* ROM 0x007B0C: validate grab/throw target A3 = *(A2+0x6C), align facing between A2 and A3, lock task A3+0x14, and return action script ptr in A1 (or D0=-1). */
#include "kk_auto.h"

int Kk_007B0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                              /* 0x007B0C movea.l $6c(a2),a3 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;
    uint32_t a1;

    r->a[3] = a3;
    if ((rd8(m, a3) & 0x80u) == 0u) {                              /* 0x007B10..0x007B16 btst.b #$7,$0(a3) ; beq.w $7a54 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x007A54 moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x007A56 rts */
        return 0;
    }
    if ((rd8(m, a3) & 0x04u) != 0u) {                              /* 0x007B1A..0x007B20 btst.b #$2,$0(a3) ; bne.w $7a54 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x007A54 moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x007A56 rts */
        return 0;
    }

    if (d1w == 0u) {                                               /* 0x007B24..0x007B26 tst.w d1 ; bne.b $7ac8 */
        int set_a2;
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x007B28..0x007B2E btst.b #$0,$c(a2) ; beq.b $7b3c */
            set_a2 = (rd8(m, a2 + 0x67u) & 0x04u) != 0u;           /* 0x007B30..0x007B38 btst.b #$2,$67(a2) ; beq.b $7ab8 ; bra.w $7aa8 */
        } else {
            set_a2 = (rd8(m, a2 + 0x67u) & 0x08u) == 0u;           /* 0x007B3C..0x007B46 btst.b #$3,$67(a2) ; beq.w $7aa8 ; bra.w $7ab8 */
        }
        if (set_a2) {
            /* 0x007AA8 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));  /* 0x007AA8 bset.b #$0,$c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) & ~0x01u)); /* 0x007AAE bclr.b #$0,$84(a3) */
        } else {
            /* 0x007AB8 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u)); /* 0x007AB8 bclr.b #$0,$c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) | 0x01u));  /* 0x007ABE bset.b #$0,$84(a3) */
        }
    } else {
        uint16_t d2w;
        if ((int16_t)d1w < 2) {                                    /* 0x007AC8..0x007ACC cmpi.w #$2,d1 ; bge.b $7ae6 */
            uint8_t d1b = (uint8_t)((~rd8(m, a2 + 0x67u)) & 0x0Fu);/* 0x007ACE..0x007AD4 move.b $67(a2),d1 ; not.b d1 ; andi.b #$f,d1 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (d1b != 4u && d1b != 8u) {                          /* 0x007AD8..0x007AE2 cmpi.b #$4,d1 ; beq.b $7ae6 ; cmpi.b #$8,d1 ; bne.w $7a54 */
                r->d[0] = 0xFFFFFFFFu;                             /* 0x007A54 moveq #$ff,d0 */
                r->a[7] += 4u;                                     /* 0x007A56 rts */
                return 0;
            }
        }
        d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));     /* 0x007AE6..0x007AEA move.w $4(a2),d2 ; sub.w $4(a3),d2 */
        r->d[2] = set_word(r->d[2], d2w);
        if ((d2w & 0x8000u) != 0u) {                               /* 0x007AEE bmi.b $7ab8 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u)); /* 0x007AB8 bclr.b #$0,$c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) | 0x01u));  /* 0x007ABE bset.b #$0,$84(a3) */
        } else {
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));  /* 0x007AF0 bset.b #$0,$c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) & ~0x01u)); /* 0x007AF6 bclr.b #$0,$84(a3) */
        }
    }

    /* 0x007B4A */
    push_word(m, r, rd16(m, a3 + 0x14u));                          /* 0x007B4A move.w $14(a3),-(a7) */
    push_long(m, r, 0x00007B52u);                                  /* 0x007B4E jsr $b98.w */
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B52 addq.l #$2,a7 */

    push_word(m, r, 0x0010u);                                      /* 0x007B54 move.w #$10,-(a7) */
    push_long(m, r, 0x00007B5Cu);                                  /* 0x007B58 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B5C addq.l #$2,a7 */

    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));          /* 0x007B5E bclr.b #$4,$2(a2) */
    wr16(m, a3 + 0x12u, 0x0010u);                                  /* 0x007B64 move.w #$10,$12(a3) */
    if (rd16(m, a3 + 0x14u) != 0x0006u) {                          /* 0x007B6A..0x007B70 cmpi.w #$6,$14(a3) ; beq.b $7b76 */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 2u)); /* 0x007B72 addq.w #$2,$12(a3) */
    }

    d0w = (uint16_t)r->d[0];
    a1 = rd32(m, 0x0008B250u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x007B76..0x007B7C lea.l $8b250.l,a1 ; movea.l (a1,d0.w*4),a1 */
    d0w = rd16(m, a3 + 0x56u);                                     /* 0x007B80 move.w $56(a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x007B84 movea.l (a1,d0.w*4),a1 */
    r->a[7] += 4u;                                                 /* 0x007B88 rts */
    return 0;
}
