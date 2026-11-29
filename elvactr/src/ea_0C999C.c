/* ROM 0x0C999C: stage cue for the elevator panels. With the control byte
 * A5+0x1C5E bit 7 clear and state A5+0x1C02 == 3 it sets the bit, arms the
 * script PC 0x0C9D9A and the redraw byte, then claims two sprite-ring slots
 * (0x0C76EA) and writes panel records 0xB4/0x9D and 0x14A/0x9D into them.
 * Section two does the same for bit 6 and state 2 with 0x78/0x9E. */
#include "ea_auto.h"

/* ROM 0x0C76EA: find a free word in the 16-entry ring at A5+0x1B1C (4-byte
 * stride, next index A5+0x1CAC), claim it, bump A5+0x1CAE and store the slot
 * pointer in A5+0x1ADC[index]. Returns the caller's D0 when it found a slot
 * (D0 is restored by the movem), A0 = slot; returns D0 = 0 when all 16 words
 * are taken. D1 and A1 are restored either way. */
static uint32_t s_76ea(const f3mem_t *m, uint32_t a5, uint32_t d0_in,
                       uint32_t *a0_out)
{
    uint16_t d0 = 15u;                               /* 0x0C76EE moveq #$f,d0 */
    uint32_t a0 = a5 + 0x1B1Cu;                      /* 0x0C76F0 lea $1b1c(a5),a0 */
    uint16_t d1 = (uint16_t)(rd16(m, a5 + 0x1CACu) + 4u); /* 0x0C76F4..0x0C76F8 */
    d1 = (uint16_t)(d1 & 0x003Cu);                   /* 0x0C76FA andi.w #$3c */

    for (;;) {
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w */
            break;
        if (d0 == 0u) {                              /* 0x0C7704 dbra d0 */
            *a0_out = a0;                            /* movem restores D0/D1/A1 */
            return 0u;                               /* 0x0C770C moveq #0,d0 */
        }
        d0 = (uint16_t)(d0 - 1u);
        d1 = (uint16_t)((d1 + 4u) & 0x003Cu);
    }

    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;            /* 0x0C7714 lea (a0,d1.w),a0 */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    d1 = rd16(m, a5 + 0x1CAEu);                      /* 0x0C771C move.w $1cae(a5),d0 */
    wr32(m, a5 + 0x1ADCu + (uint32_t)(int32_t)(int16_t)d1 * 4u, a0); /* 0x0C7724 */
    *a0_out = a0;
    return d0_in;                                    /* 0x0C7728 movem restores D0 */
}

int Ea_0C999C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];

    /* 0x0C999C tst.b $1c5e(a5) ; 0x0C99A0 bmi.b $c99dc */
    if ((int8_t)rd8(m, a5 + 0x1C5Eu) >= 0) {
        /* 0x0C99A2 cmpi.w #$3,$1c02(a5) ; 0x0C99A8 bne.b $c99dc */
        if (rd16(m, a5 + 0x1C02u) == 3u) {
            wr8(m, a5 + 0x1C5Eu, (uint8_t)(rd8(m, a5 + 0x1C5Eu) | 0x80u)); /* 0x0C99AA bset */
            wr32(m, a5 + 0x1C42u, 0x000C9D9Au);      /* 0x0C99B0 */
            wr8(m, a5 + 0x1C36u, 0xFFu);             /* 0x0C99B8 st.b */

            push_long(m, r, 0x000C99C0u);            /* 0x0C99BC bsr 0x0C76EA */
            d0 = s_76ea(m, a5, d0, &a0);
            r->a[7] += 4u;                           /* the callee's rts */
            if (d0 != 0u) {                          /* 0x0C99C0 beq.b */
                wr16(m, a0 + 0x02u, 0x009Du);        /* 0x0C99C2 */
                wr16(m, a0 + 0x00u, 0x00B4u);        /* 0x0C99C8 */
            }
            push_long(m, r, 0x000C99CCu);            /* 0x0C99CC bsr 0x0C76EA */
            d0 = s_76ea(m, a5, d0, &a0);
            r->a[7] += 4u;
            if (d0 != 0u) {
                wr16(m, a0 + 0x02u, 0x009Du);        /* 0x0C99D2 */
                wr16(m, a0 + 0x00u, 0x014Au);        /* 0x0C99D8 */
            }
        }
    }
    /* 0x0C99DC btst.b #$6,$1c5e(a5) ; 0x0C99E2 bne.b $c9a02 */
    if ((rd8(m, a5 + 0x1C5Eu) & 0x40u) == 0u) {
        /* 0x0C99E4 cmpi.w #$2,$1c02(a5) ; 0x0C99EA bne.b $c9a02 */
        if (rd16(m, a5 + 0x1C02u) == 2u) {
            wr8(m, a5 + 0x1C5Eu, (uint8_t)(rd8(m, a5 + 0x1C5Eu) | 0x40u)); /* 0x0C99EC bset */
            push_long(m, r, 0x000C99F6u);            /* 0x0C99F2 bsr 0x0C76EA */
            d0 = s_76ea(m, a5, d0, &a0);
            r->a[7] += 4u;
            if (d0 != 0u) {
                wr16(m, a0 + 0x02u, 0x009Eu);        /* 0x0C99F8 */
                wr16(m, a0 + 0x00u, 0x0078u);        /* 0x0C99FE */
            }
        }
    }
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] = sp0 + 4u;                              /* 0x0C9A02 rts */
    return 0;
}
