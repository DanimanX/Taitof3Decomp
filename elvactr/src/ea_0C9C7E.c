/* ROM 0x0C9C7E: state-0 handler of the two-slot window dispatcher at 0x0C9C70
 * (called from 0x0C9BFC twice per frame: A3 = A5-0x842 / A4 = A5+0x1C56 with
 * D7 = 0, then A3 = A5+0x9A / A4 = A5+0x1C5A with D7 = -1). It derives A3+0xCE
 * from the reach limits A3+0xF4/A3+0xEC plus A3+0xA4 (clamped to 0..0x70, times
 * 3/2, minus 0x116), and once the camera has passed A5+0x1BAC >= 0x1B0 and the
 * object flags line up (A3+0x86 >= 0, A3+0x2 < 0, (A3) != 0x1FF01, A3+0x9C > 0,
 * A3+0x66 > 0x7A, A3+0xEE + A3+0xA0 - 0xFF92 <= 4 unsigned, A3+0xAE > 0 and
 * bit 15 of the long it points at +0xC set) it arms the window (A4 = 1,
 * A4+2 = 0x88, A3+0x82A = 0xB4) and falls into the shared tail at 0x0C9D2C.
 * A3+0x66 <= 0x7A goes to 0x0C9D8C (A4 byte = 0xFF, i.e. "finished"). */
#include "ea_auto.h"

int Ea_0C9C7E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a3 = r->a[3];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t p;

    /* 0x0C9C7E cmpi.w #$ffa0,$1bc4(a5) ; bge.w $c9d2a */
    if ((int16_t)rd16(m, a5 + 0x1BC4u) >= (int16_t)0xFFA0u)
        goto done;

    d0 = set_word(d0, rd16(m, a3 + 0x00F4u));            /* 0x0C9C88 */
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a3 + 0x00ECu)) /* 0x0C9C8C bge */
        d0 = set_word(d0, rd16(m, a3 + 0x00ECu));        /* 0x0C9C92 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a3 + 0x00A4u))); /* 0x0C9C96 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x007Au));  /* 0x0C9C9A */
    if ((int16_t)(uint16_t)d0 < 0)                       /* 0x0C9C9E bpl */
        d0 = 0u;                                         /* 0x0C9CA0 moveq #0 */
    if ((int16_t)(uint16_t)d0 > 0x70)                    /* 0x0C9CA2 ble */
        d0 = set_word(d0, 0x0070u);                      /* 0x0C9CA8 */
    d1 = set_word(d1, (uint16_t)d0);                     /* 0x0C9CAC move.w d0,d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C9CAE */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x0C9CB0 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 1)); /* 0x0C9CB2 asr.w #1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0xFEEAu)); /* 0x0C9CB4 */
    wr16(m, a3 + 0x00CEu, (uint16_t)d0);                 /* 0x0C9CB8 */

    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x1B0)          /* 0x0C9CBC blt */
        goto done;
    if ((int16_t)rd16(m, a3 + 0x0086u) < 0)              /* 0x0C9CC4 bmi */
        goto done;
    if ((int16_t)rd16(m, a3 + 0x0002u) >= 0)             /* 0x0C9CCA bpl */
        goto done;
    if (rd32(m, a3) == 0x0001FF01u)                      /* 0x0C9CD0 beq */
        goto done;
    if ((int32_t)rd32(m, a3 + 0x009Cu) <= 0)             /* 0x0C9CD8 ble */
        goto done;

    if ((int16_t)rd16(m, a3 + 0x0066u) <= 0x7A)          /* 0x0C9CDE ble */
        goto L_C9D8C;

    d0 = set_word(d0, rd16(m, a3 + 0x00EEu));            /* 0x0C9CE8 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a3 + 0x00A0u))); /* 0x0C9CEC */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0xFF92u)); /* 0x0C9CF0 subi.w #$ff92 */
    if ((uint16_t)d0 > 4u)                               /* 0x0C9CF4 bhi */
        goto done;
    if ((int32_t)rd32(m, a3 + 0x00AEu) <= 0)             /* 0x0C9CFA ble */
        goto done;
    p = rd32(m, a3 + 0x00AEu);                           /* 0x0C9D00 ([$ae,a3],$c) */
    d0 = rd32(m, p + 0x000Cu) & 0x8000u;                 /* 0x0C9D08 andi.l #$8000 */
    if (d0 == 0u)                                        /* 0x0C9D0E beq */
        goto done;

    wr16(m, a4, 0x0001u);                                /* 0x0C9D10 */
    wr16(m, a4 + 0x0002u, 0x0088u);                      /* 0x0C9D14 */
    wr16(m, a3 + 0x082Au, 0x00B4u);                      /* 0x0C9D1A */
    wr16(m, a3 + 0x0826u, 0u);                           /* 0x0C9D20 */
    wr32(m, a3 + 0x005Au, 0u);                           /* 0x0C9D24 */

    /* 0x0C9D28 bra.b $c9d2c */
    if ((int16_t)rd16(m, a3) >= 0)                       /* 0x0C9D2C bpl */
        goto L_C9D46;
    if ((uint16_t)r->d[7] != 0u) {                       /* 0x0C9D30 tst.w d7/bne */
        wr8(m, a5 - 0x7F44u, 0xFFu);                     /* 0x0C9D3E st.b */
        wr8(m, a5 - 0x7F43u, 0u);                        /* 0x0C9D42 sf.b */
    } else {
        wr8(m, a5 - 0x7F48u, 0xFFu);                     /* 0x0C9D34 st.b */
        wr8(m, a5 - 0x7F47u, 0u);                        /* 0x0C9D38 sf.b */
    }

L_C9D46:
    wr16(m, a4 + 0x0002u, (uint16_t)(rd16(m, a4 + 0x0002u) - 1u)); /* 0x0C9D46 */
    if ((int16_t)rd16(m, a4 + 0x0002u) < 0)              /* 0x0C9D4A bmi */
        goto L_C9D8C;
    if ((int16_t)rd16(m, a4 + 0x0002u) >= 0x18) {        /* 0x0C9D4C blt */
        wr16(m, a3 + 0x00A4u, (uint16_t)(rd16(m, a3 + 0x00A4u) - 1u)); /* 0x0C9D54 */
        wr16(m, a3 + 0x00A6u, 0u);                       /* 0x0C9D58 */
    }
    wr32(m, a3 + 0x00A0u, rd32(m, a3 + 0x00A0u) - 0x18000u); /* 0x0C9D5C */
    wr32(m, a3 + 0x00C2u, 0u);                           /* 0x0C9D64 */
    wr32(m, a3 + 0x00C6u, 0u);                           /* 0x0C9D68 */
    wr32(m, a3 + 0x0048u, 0u);                           /* 0x0C9D6C */
    wr32(m, a3 + 0x004Au, 0u);                           /* 0x0C9D70 */
    wr16(m, a3 + 0x0826u, 0u);                           /* 0x0C9D74 */
    wr32(m, a3 + 0x005Au, 0u);                           /* 0x0C9D78 */
    wr16(m, a3 + 0x00CEu, 0x8000u);                      /* 0x0C9D7C */
    wr8(m, a3 + 0x0848u, 0xFFu);                         /* 0x0C9D82 st.b */
    wr8(m, a5 + 0x1C70u, 0xFFu);                         /* 0x0C9D86 st.b */
    goto done;

L_C9D8C:
    wr8(m, a4, 0xFFu);                                   /* 0x0C9D8C st.b (a4) */
    wr16(m, a3 + 0x00CEu, 0x8000u);                      /* 0x0C9D8E */
    wr16(m, a3 + 0x0848u, 0u);                           /* 0x0C9D94 */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                   /* rts */
    return 0;
}
