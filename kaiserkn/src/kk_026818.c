/* ROM 0x026818: run the attract intro zoom-in sequence. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_026818(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00026818u:
        goto L_026818;
    case 0x0002685Cu:
        goto L_02685C;
    case 0x00026962u:
        goto L_026962;
    default:
        /* 0x026B78 and other resume points (no capture reaches it yet) */
        return -1;
    }

L_026818:
    /* 0x026818 link.w a6, #$ffd0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x30u;
    /* 0x02681C move.w #$5008, $40ea(a5) */
    wr16(m, a5 + 0x40EAu, 0x5008u);
    /* 0x026822 move.l #$ff100000, d0 */
    r->d[0] = 0xFF100000u;
    /* 0x026828 move.l d0, -$7eec(a5) */
    wr32(m, a5 - 0x7EECu, r->d[0]);
    /* 0x02682C move.l d0, $40f0(a5) */
    wr32(m, a5 + 0x40F0u, r->d[0]);
    /* 0x026830 move.l d0, $40f4(a5) */
    wr32(m, a5 + 0x40F4u, r->d[0]);
    /* 0x026834..0x026842 move.l #$27fb2,-(a7); move.w #$3a,-(a7); jsr $c56.w; addq.l #$6,a7 */
    push_long(m, r, 0x00027FB2u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026842u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    /* 0x026844..0x026852 move.l #$28058,-(a7); move.w #$3a,-(a7); jsr $c56.w; addq.l #$6,a7 */
    push_long(m, r, 0x00028058u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026852u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    /* 0x026854..0x026858 move.w #$1, -(a7); jsr $a86.w */
    return yield_frame(m, r, 1u, 0x0002685Cu);

L_02685C:
    /* 0x02685C addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x02685E clr.l -$30(a6) */
    wr32(m, r->a[6] - 0x30u, 0u);
    /* 0x026862 move.l #$2000000, -$2c(a6) */
    wr32(m, r->a[6] - 0x2Cu, 0x02000000u);
    /* 0x02686A clr.l -$28(a6) */
    wr32(m, r->a[6] - 0x28u, 0u);
    /* 0x02686E move.l #$788000, -$24(a6) */
    wr32(m, r->a[6] - 0x24u, 0x00788000u);
    /* 0x026876 clr.l -$20(a6) */
    wr32(m, r->a[6] - 0x20u, 0u);
    /* 0x02687A moveq #$0, d6 */
    r->d[6] = 0u;
    /* 0x02687C moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x02687E moveq #$1d, d7 */
    r->d[7] = 0x1Du;

L_026880:
    /* 0x026880 move.l #$2080000, d1 */
    r->d[1] = 0x02080000u;
    /* 0x026886 sub.l d6, d1 */
    r->d[1] -= r->d[6];
    /* 0x026888 cmpi.l #$1800000, d1; 0x02688E bgt.b $268ba */
    if ((int32_t)r->d[1] > (int32_t)0x01800000u)
        goto L_0268BA;
    /* 0x026890 asr.l #$5, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);
    /* 0x026892 cmp.l d5, d1; 0x026894 bgt.b $268ba */
    if ((int32_t)r->d[1] > (int32_t)r->d[5])
        goto L_0268BA;
    /* 0x026896 cmpi.l #$4000, d1; 0x02689C bge.b $268a4 */
    if ((int32_t)r->d[1] < (int32_t)0x00004000u) {
        /* 0x02689E move.l #$4000, d1 */
        r->d[1] = 0x00004000u;
    }
    /* 0x0268A4 move.l d1, d5 */
    r->d[5] = r->d[1];
    /* 0x0268A6 add.l d5, d6 */
    r->d[6] += r->d[5];
    /* 0x0268A8 cmpi.l #$2000000, d6; 0x0268AE ble.b $268c8 */
    if ((int32_t)r->d[6] > (int32_t)0x02000000u) {
        /* 0x0268B0 move.l #$2000000, d6 */
        r->d[6] = 0x02000000u;
        /* 0x0268B6 subq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    }
    goto L_0268C8;

L_0268BA:
    /* 0x0268BA move.l #$c0000, d0 */
    r->d[0] = 0x000C0000u;
    /* 0x0268C0 sub.l d5, d0 */
    r->d[0] -= r->d[5];
    /* 0x0268C2 asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x0268C4 add.l d0, d5 */
    r->d[5] += r->d[0];
    /* 0x0268C6 add.l d5, d6 */
    r->d[6] += r->d[5];

L_0268C8:
    /* 0x0268C8 move.l d6, d0; 0x0268CA swap d0; 0x0268CC subi.w #$f0, d0 */
    r->d[0] = (r->d[6] >> 16) | (r->d[6] << 16);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x00F0u));
    /* 0x0268D0 move.l $40f0(a5), $40f4(a5) */
    wr32(m, a5 + 0x40F4u, rd32(m, a5 + 0x40F0u));
    /* 0x0268D6 move.l -$7eec(a5), $40f0(a5) */
    wr32(m, a5 + 0x40F0u, rd32(m, a5 - 0x7EECu));
    /* 0x0268DC move.w d0, -$7eec(a5) */
    wr16(m, a5 - 0x7EECu, (uint16_t)r->d[0]);
    /* 0x0268E0 move.l d5, d0; 0x0268E2 asr.l #$3, d0; 0x0268E4 neg.l d0; 0x0268E6 add.l d5, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[5] >> 3);
    r->d[0] = 0u - r->d[0];
    r->d[0] += r->d[5];
    /* 0x0268E8 add.l d0, -$7edc(a5) */
    wr32(m, a5 - 0x7EDCu, rd32(m, a5 - 0x7EDCu) + r->d[0]);
    /* 0x0268EC cmpi.w #$e0, -$7edc(a5); 0x0268F2 ble.b $268fa */
    if ((int16_t)rd16(m, a5 - 0x7EDCu) > (int16_t)0x00E0u) {
        /* 0x0268F4 move.w #$e0, -$7edc(a5) */
        wr16(m, a5 - 0x7EDCu, 0x00E0u);
    }
    /* 0x0268FA movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    /* 0x0268FE move.l #$2000000, d3; 0x026904 sub.l d6, d3 */
    r->d[3] = 0x02000000u - r->d[6];
    /* 0x026906 move.l d3, d0; 0x026908 asr.l #$2, d0; 0x02690A sub.l d0, d3 */
    r->d[0] = (uint32_t)((int32_t)r->d[3] >> 2);
    r->d[3] -= r->d[0];
    /* 0x02690C swap d3; 0x02690E add.w -$24(a6), d3; 0x026912 addi.w #$10, d3 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + rd16(m, r->a[6] - 0x24u)));
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 0x0010u));
    /* 0x026916 move.l -$30(a6), d0; 0x02691A addi.l #$4800, d0 */
    r->d[0] = rd32(m, r->a[6] - 0x30u) + 0x00004800u;
    /* 0x026920 cmpi.l #$20000, d0; 0x026926 bcs.b $2692e */
    if (r->d[0] >= 0x00020000u) {
        /* 0x026928 subi.l #$20000, d0 */
        r->d[0] -= 0x00020000u;
    }
    /* 0x02692E move.l d0, -$30(a6) */
    wr32(m, r->a[6] - 0x30u, r->d[0]);
    /* 0x026932 swap d0; 0x026934 addi.w #$14ad, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x14ADu));
    /* 0x026938 move.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], 0x00A0u);
    /* 0x02693C move.w #$ab, d4; 0x026940 move.w d4, d7; 0x026942 lsl.w #$8, d4 */
    r->d[4] = set_word(r->d[4], 0x00ABu);
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[4]);
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) << 8));
    /* 0x026944 move.b d7, d4; 0x026946 swap d4; 0x026948 move.w #$200, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    r->d[4] = set_word(r->d[4], 0x0200u);
    /* 0x02694C move.w #$320, d5 */
    r->d[5] = set_word(r->d[5], 0x0320u);
    /* 0x026950 jsr $3e3c.l */
    push_long(m, r, 0x00026956u);
    if (Kk_003E3C(m, r) < 0)
        return -1;
    /* 0x026956 movem.l (a7)+, d5-d7 */
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02695A..0x02695E move.w #$1, -(a7); jsr $a86.w */
    return yield_frame(m, r, 1u, 0x00026962u);

L_026962:
    /* 0x026962 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x026964 tst.w d7; 0x026966 bpl.w $26880 */
    if ((int16_t)r->d[7] >= 0)
        goto L_026880;
    /* 0x02696A.. (no capture reaches it yet, not counted) */
    return -1;
}
