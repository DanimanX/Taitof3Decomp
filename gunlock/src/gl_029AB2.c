/* ROM 0x029AB2: append one record to two parallel buffers in Work RAM:
 * a 4-byte {frame counter, scaled divisor} entry at A5-0x2918 and a 20-byte
 * {0, palette byte from the ROM table at 0x2EE74, D3, X, Y, D5, A0, 0x32686}
 * command at A5-0x2914. D0/D1 are projected through the divisor; gives up
 * (D0 = D1 = 0x7FF, D2 = 0xFFFF) when the counter is full or the divisor
 * degenerates. */
#include "gl_auto.h"

int Gl_029AB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint16_t d6;
    int16_t div;
    int32_t dv, q, rem;
    uint8_t b;

    /* 0x029AB2 move.w -$291a(a5),d6 ; 0x029AB6 cmpi.w #$7f,d6 ; 0x029ABA bge.w $29b06 */
    d6 = rd16(m, a5 - 0x291Au);
    if ((int16_t)d6 < 0x7F) {
        /* 0x029ABE asr.l #$8,d2 ; 0x029AC0 addi.w #$100,d2 */
        d2 = (uint32_t)((int32_t)d2 >> 8);
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u);
        /* 0x029AC4 bmi.b $29b06 ; 0x029AC6 beq.b $29b06 */
        if (((int16_t)(uint16_t)d2 >= 0) && ((uint16_t)d2 != 0u)) {
            /* 0x029AC8 sub.l -$2968(a5),d0 */
            d0 -= rd32(m, a5 - 0x2968u);
            /* 0x029ACC divs.w d2,d0 ; 0x029ACE divs.w d2,d1 */
            div = (int16_t)(uint16_t)d2;
            dv = (int32_t)d0;
            q = dv / div;
            rem = dv % div;
            if (q >= -32768 && q <= 32767)
                d0 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
            dv = (int32_t)d1;
            q = dv / div;
            rem = dv % div;
            if (q >= -32768 && q <= 32767)
                d1 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;

            /* 0x029AD0 addq.w #$1,d6 ; 0x029AD2 move.w d6,-$291a(a5) */
            d6 = (uint16_t)(d6 + 1u);
            wr16(m, a5 - 0x291Au, d6);

            /* 0x029AD6 movea.l -$2918(a5),a1 ; 0x029ADA move.w d6,(a1)+ */
            a1 = rd32(m, a5 - 0x2918u);
            wr16(m, a1, d6);
            a1 += 2u;
            /* 0x029ADC move.w d2,(a1)+ */
            wr16(m, a1, (uint16_t)d2);
            a1 += 2u;
            /* 0x029ADE move.l a1,-$2918(a5) */
            wr32(m, a5 - 0x2918u, a1);

            /* 0x029AE2 movea.l -$2914(a5),a1 ; 0x029AE6 clr.w (a1)+ */
            a1 = rd32(m, a5 - 0x2914u);
            wr16(m, a1, 0u);
            a1 += 2u;
            /* 0x029AE8 move.b $538a(a16,d2.w),d4 — byte table at 0x2ee74 */
            b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2);
            d4 = (d4 & 0xFFFFFF00u) | (uint32_t)b;
            /* 0x029AEE move.w d4,(a1)+ */
            wr16(m, a1, (uint16_t)d4);
            a1 += 2u;
            /* 0x029AF0 move.w d3,(a1)+ */
            wr16(m, a1, (uint16_t)d3);
            a1 += 2u;
            /* 0x029AF2 move.w d0,(a1)+ */
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            /* 0x029AF4 move.w d1,(a1)+ */
            wr16(m, a1, (uint16_t)d1);
            a1 += 2u;
            /* 0x029AF6 move.w d5,(a1)+ */
            wr16(m, a1, (uint16_t)d5);
            a1 += 2u;
            /* 0x029AF8 move.l a0,(a1)+ */
            wr32(m, a1, r->a[0]);
            a1 += 4u;
            /* 0x029AFA move.l #$32686,(a1)+ */
            wr32(m, a1, 0x00032686u);
            a1 += 4u;
            /* 0x029B00 move.l a1,-$2914(a5) ; 0x029B04 rts */
            wr32(m, a5 - 0x2914u, a1);

            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[4] = d4;
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            r->a[1] = a1;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x029B06 move.w #$7ff,d0 ; 0x029B0A move.w #$7ff,d1 ; 0x029B0E move.w #$ffff,d2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->a[7] = sp + 4u;                              /* 0x029B12 rts */
    return 0;
}
