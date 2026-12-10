/* ROM 0x098B72: verify the four 0x50-byte sub-records at A4+0xC0..A4+0x1B0: for every
 * record whose first word is non-negative the packed fields (+0x14>>8, +0x16>>4,
 * +0x18>>4 and, unless byte +0x45 is set, +0x1A>>4) must equal the words at +0x0C,
 * +0x0E, +0x10 and +0x12; D0=1 as soon as one differs (loop left with D1=3), else D0=0. */
#include "gl_auto.h"

int Gl_098B72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[4] + 0x00C0u;   /* 098B72 lea.l $c0(a4),a3 */
    int16_t v;

    r->d[1] = 3u;                      /* 098B76 moveq #$3,d1 */

    for (;;) {
        /* 098B78 tst.w (a3) ; 098B7A bmi.b $98bb2 -> skip this record when negative */
        if ((int16_t)rd16(m, a3) >= 0) {
            /* 098B7C move.w $14(a3),d0 ; 098B80 asr.w #$8,d0 ; 098B82 cmp.w $c(a3),d0 */
            v = (int16_t)((int16_t)rd16(m, a3 + 0x14u) >> 8);
            if (v != (int16_t)rd16(m, a3 + 0x0Cu)) {
                /* 098B86 bne.b $98bbe -> 098BBE moveq #1,d0 ; 098BC0 rts (D1 untouched) */
                r->a[3] = a3;
                r->d[0] = 1u;
                r->a[7] = sp + 4u;     /* the rts pops the caller's PC */
                return 0;
            }

            /* 098B88 move.w $16(a3),d0 ; 098B8C asr.w #$4,d0 ; 098B8E cmp.w $e(a3),d0 */
            v = (int16_t)((int16_t)rd16(m, a3 + 0x16u) >> 4);
            if (v != (int16_t)rd16(m, a3 + 0x0Eu)) {
                r->a[3] = a3;
                r->d[0] = 1u;
                r->a[7] = sp + 4u;
                return 0;
            }

            /* 098B94 move.w $18(a3),d0 ; 098B98 asr.w #$4,d0 ; 098B9A cmp.w $10(a3),d0 */
            v = (int16_t)((int16_t)rd16(m, a3 + 0x18u) >> 4);
            if (v != (int16_t)rd16(m, a3 + 0x10u)) {
                r->a[3] = a3;
                r->d[0] = 1u;
                r->a[7] = sp + 4u;
                return 0;
            }

            /* 098BA0 tst.b $45(a3) ; 098BA4 bne.b $98bb2 -> non-zero skips the last test */
            if (rd8(m, a3 + 0x45u) == 0u) {
                /* 098BA6 move.w $1a(a3),d0 ; 098BAA asr.w #$4,d0 ; 098BAC cmp.w $12(a3),d0 */
                v = (int16_t)((int16_t)rd16(m, a3 + 0x1Au) >> 4);
                if (v != (int16_t)rd16(m, a3 + 0x12u)) {
                    r->a[3] = a3;
                    r->d[0] = 1u;
                    r->a[7] = sp + 4u;
                    return 0;
                }
            }
        }

        a3 += 0x50u;                                       /* 098BB2 lea.l $50(a3),a3 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] - 1);        /* 098BB6 dbra d1,$98b78 */
        if ((int32_t)r->d[1] == -1) break;
    }

    r->a[3] = a3;                                          /* loop finished: A4+0x200 */
    r->d[0] = 0u;                                          /* 098BBA moveq #$0,d0 */
    r->a[7] = sp + 4u;                                     /* 098BBC rts pops the caller's PC */
    return 0;
}
