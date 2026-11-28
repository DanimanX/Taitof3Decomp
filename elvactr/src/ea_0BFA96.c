/* ROM 0x0BFA96: when the frame record's +0x80 word is set, fill the five tile
 * slot entries at +0xD2..+0xE5 with the packed (x,y) byte pair taken from the
 * current frame record's +0xA table (via helper 0x0BFA46), one entry per slot
 * selector 0..4 and the +0x6A word as the flip flag.
 *
 *   0BFA96  tst.w $80(a4) ; beq.w $bfb1e (rts)
 *   0BFA9E  D3 = long (A4+0x9C) = frame record ; D4 = word (A4+0x6A)
 *   0BFAA6  push D4.w, #k, D3 ; jsr $bfa46 ; pop two words into A4+0xD2/+0xD4
 *           (repeated for k = 0..4, the stores advancing by 4 bytes each time)
 *   0BFB1E  rts
 *
 * Only D3 and D4 change (D0-D2/A0 are saved and restored by the helper). */
#include "ea_auto.h"

/* ROM 0x0BFA46: obj[k] word at +0xA -> (sign-extended high byte, sign-extended
 * low byte). With a non-zero flag the selector k (0..3) is flipped to k^1, x is
 * negated and slid across the record's tile row: x += ((cols+1) << 4) - 1,
 * where cols is the word 2 bytes into the pointer held at (obj). */
static void h_BFA46(const f3mem_t *m, uint32_t obj, uint32_t sel, uint32_t flag,
                    uint16_t *px, uint16_t *py)
{
    uint32_t d0 = 0, d1 = 0, d2 = sel & 0xFFFFu;    /* 0x0BFA4E/0x0BFA50 moveq */

    /* 0x0BFA56 bmi.b $bfa72 */
    if ((int16_t)d2 >= 0) {
        /* 0x0BFA58 cmpi.w #$3,d2 ; bhi.b $bfa68 */
        if ((uint16_t)d2 <= 3u) {
            /* 0x0BFA5E tst.w $1a(a7) ; beq.b $bfa68 */
            if ((uint16_t)flag != 0u)
                d2 = (uint16_t)(d2 ^ 1u);           /* 0x0BFA64 eori.w #$1 */
        }
        /* 0x0BFA68 move.w $a(a0,d2.w),d1 (brief ext 0x220a: D2.w, scale 2) */
        d1 = rd16(m, obj + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 2u + 0x0Au);
        /* 0x0BFA6C bfexts d1{16:8},d0 = sign-extended bits 15..8 */
        d0 = (uint16_t)(int16_t)(int8_t)(uint8_t)(d1 >> 8);
        /* 0x0BFA70 ext.w d1: the low word becomes the sign-extended low byte */
        d1 = (uint16_t)(int16_t)(int8_t)(uint8_t)(d1 & 0xFFu);
    }
    /* 0x0BFA72 tst.w $1a(a7) ; beq.b $bfa88 */
    if ((uint16_t)flag != 0u) {
        d0 = (uint16_t)(-(int16_t)(uint16_t)d0);    /* 0x0BFA78 neg.w d0 */
        /* 0x0BFA7A move.w ([a0],$2),d2: postindexed memory indirect, base a0,
         * index suppressed, outer displacement word $2. */
        d2 = rd16(m, rd32(m, obj) + 2u);
        d2 = (uint16_t)(d2 + 1u);                   /* 0x0BFA80 addq.w #$1 */
        d2 = (uint16_t)(d2 << 4);                   /* 0x0BFA82 lsl.w #$4 */
        d2 = (uint16_t)(d2 - 1u);                   /* 0x0BFA84 subq.w #$1 */
        d0 = (uint16_t)(d0 + d2);                   /* 0x0BFA86 add.w d2,d0 */
    }
    *px = (uint16_t)d0;                             /* 0x0BFA88 move.w d0,$14(a7) */
    *py = (uint16_t)d1;                             /* 0x0BFA8C move.w d1,$16(a7) */
}

int Ea_0BFA96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d3, d4;
    uint32_t k;

    /* 0x0BFA96 tst.w $80(a4) ; beq.w $bfb1e */
    if (rd16(m, a4 + 0x080u) == 0u) {
        r->a[7] = sp0 + 4u;                         /* 0x0BFB1E rts */
        return 0;
    }

    /* 0x0BFA9E move.l $9c(a4),d3 ; 0x0BFAA2 move.w $6a(a4),d4 */
    d3 = rd32(m, a4 + 0x09Cu);
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x06Au);

    /* 0x0BFAA6..0x0BFB1C: five calls, each popping its two result words into
     * A4+0xD2/A4+0xD4 and advancing the slot pointer by 4 bytes. */
    for (k = 0u; k < 5u; k++) {
        uint16_t x, y;

        h_BFA46(m, d3, k, d4 & 0xFFFFu, &x, &y);
        wr16(m, a4 + 0x0D2u + 4u * k, x);
        wr16(m, a4 + 0x0D4u + 4u * k, y);
    }

    r->d[3] = d3;                                   /* both left as the loop leaves them */
    r->d[4] = d4;
    r->a[7] = sp0 + 4u;                             /* 0x0BFB1E rts */
    return 0;
}
