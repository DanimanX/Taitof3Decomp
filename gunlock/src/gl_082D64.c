/* ROM 0x082D64: advance a scroll/offset step by ($106-$36)(A4), latch $36 into $106, and spawn two objects. */
#include "gl_auto.h"

int Gl_082D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0_entry = r->d[0];
    uint16_t v106 = rd16(m, a4 + 0x0106u);       /* 0x082D64 move.w $106(a4),d0 */
    uint16_t v36  = rd16(m, a4 + 0x0036u);       /* 0x082D68 sub.w $36(a4),d0 */
    uint16_t diff = (uint16_t)(v106 - v36);
    uint32_t d0 = (d0_entry & 0xFFFF0000u) | diff;
    uint32_t d1, d2, a0, k;

    r->d[0] = d0;                                 /* 0x082D64/0x082D68 leave D0 = high | diff */

    /* 0x082D6C beq.b $82DC6; 0x082D6E cmpi.w #$6ff,d0; 0x082D72 bmi.b $82DC6 */
    if (diff != 0 && (int16_t)diff >= 0x06FF) {
        wr16(m, a4 + 0x0106u, v36);               /* 0x082D74 move.w $36(a4),$106(a4) */

        d0 = (uint32_t)(int32_t)(int16_t)diff;    /* 0x082D7A ext.l d0 */
        {
            uint32_t q = d0 / 0x06FFu;            /* 0x082D7C divu.w #$6ff,d0 */
            if (q <= 0xFFFFu) {
                uint32_t rem = d0 % 0x06FFu;
                d0 = (rem << 16) | q;
            }
            /* divu.w overflow leaves D0 unchanged */
        }
        d0 &= 0x0000000Fu;                        /* 0x082D80 andi.l #$f,d0 */
        k = d0;
        d1 = (uint16_t)k * 0x0062u;               /* 0x082D86/0x082D8C move.l/mulu.w */
        d2 = (uint16_t)k * 0x0014u;               /* 0x082D88/0x082D90 move.l/mulu.w */
        d0 = (uint32_t)(uint16_t)(k << 3);        /* 0x082D8A asl.w #$3,d0 */
        r->d[0] = d0;

        a0 = rd32(m, a4 + 0x0108u) + d0;          /* 0x082D94/0x082D98 movea.l/adda.l */
        wr32(m, a4 + 0x0108u, a0);                /* 0x082D9A move.l a0,$108(a4) */
        r->a[0] = a0;                             /* A0 still holds the new pointer */
        wr32(m, a4 + 0x00C0u, rd32(m, a4 + 0x00C0u) + d1); /* 0x082D9E add.l d1,$c0(a4) */
        wr32(m, a4 + 0x00C8u, rd32(m, a4 + 0x00C8u) + d2); /* 0x082DA2 add.l d2,$c8(a4) */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000046ECu; /* 0x082DA6 move.w #$46ec,d0 */
        r->d[1] = 0x00000003u;                    /* 0x082DAA moveq #$3,d1 */
        push_long(m, r, 0x082DB2u);               /* 0x082DAC jsr $2c50.l */
        Gl_002C50(m, r);

        a4 = r->a[4];
        (void)rd8(m, a4 + 0x007Cu);               /* 0x082DB2 tst.b $7c(a4) */
        r->a[0] = rd32(m, a4 + 0x00C8u);          /* 0x082DB6 movea.l $c8(a4),a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00004704u; /* 0x082DBA move.w #$4704,d0 */
        r->d[1] = 0x00000009u;                    /* 0x082DBE moveq #$9,d1 */
        push_long(m, r, 0x082DC6u);               /* 0x082DC0 jsr $2c50.l */
        Gl_002C50(m, r);
    }

    r->a[7] = sp + 4u;                            /* 0x082DC6 rts */
    return 0;
}
