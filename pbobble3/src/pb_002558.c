/* ROM 0x002558: initialize coin/EEPROM subsystem via Pb_0023A0, load Coin A/B tables from ROM 0x1FFF9E, and verify JAMMA DIP bits at 0x4A0002. */
#include "pb_auto.h"

int Pb_002558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d1;
    uint8_t d2b, d3b;

    push_long(m, r, 0x0000255Cu);                   /* 0x002558 jsr $23a0.w */
    if (Pb_0023A0(m, r) < 0) {
        return -1;
    }

    wr8(m, a5 - 0x06B0u, 0x00u);                    /* 0x00255C move.b #$0, -$6b0(a5) */
    wr8(m, a5 - 0x241Au, 0x1Du);                    /* 0x002562 move.b #$1d, -$241a(a5) */
    wr8(m, a5 - 0x2416u, 0x1Du);                    /* 0x002568 move.b #$1d, -$2416(a5) */

    a0 = 0x001FFF9Eu;                               /* 0x00256E lea.l $1fff9e.l, a0 */
    d2b = rd8(m, 0x001FFFFFu);                      /* 0x002574 move.b $1fffff.l, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    d1 = (uint32_t)rd8(m, a5 - 0x0699u);            /* 0x00257A..0x00257C moveq #$0, d1 ; move.b -$699(a5), d1 */
    wr32(m, a5 - 0x240Cu, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d1 * 4u)); /* 0x002580 move.l (a0, d1.w * 4), -$240c(a5) */
    wr16(m, a5 - 0x240Eu, 0x0000u);                 /* 0x002586 clr.w -$240e(a5) */

    if (d2b == 2u) {                                /* 0x00258A cmpi.b #$2, d2 ; bne.b $25a6 (no capture reaches it yet, not counted) */
        d1 = (uint32_t)rd8(m, a5 - 0x0698u);        /* 0x002590..0x002592 */
        if (d1 == 0u || (int16_t)d1 >= (int16_t)rd16(m, a5 - 0x240Cu)) { /* 0x002596..0x00259C */
            d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 - 0x240Cu); /* 0x00259E move.w -$240c(a5), d1 */
        }
        wr16(m, a5 - 0x240Eu, (uint16_t)d1);        /* 0x0025A2 move.w d1, -$240e(a5) */
        wr32(m, a5 - 0x2408u, rd32(m, a5 - 0x240Cu)); /* 0x0025AC move.l -$240c(a5), -$2408(a5) */
        wr32(m, a5 - 0x2412u, 0x00405BE2u);         /* 0x0025B2 move.l #$405be2, -$2412(a5) */
    } else {                                        /* 0x0025AA..0x0025CC */
        d1 = (uint32_t)rd8(m, a5 - 0x0698u);        /* 0x0025BC..0x0025BE moveq #$0, d1 ; move.b -$698(a5), d1 */
        wr32(m, a5 - 0x2408u, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d1 * 4u)); /* 0x0025C2 move.l (a0, d1.w * 4), -$2408(a5) */
        wr32(m, a5 - 0x2412u, 0x00405BE4u);         /* 0x0025C8 move.l #$405be4, -$2412(a5) */
    }

    d3b = (uint8_t)(rd8(m, 0x004A0002u) & 0x0Eu);   /* 0x0025D0..0x0025D6 move.b $4a0002.l, d3 ; andi.b #$e, d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->d[1] = d1;
    r->a[0] = a0;

    if (d3b != 0x0Eu) {                             /* 0x0025DA..0x0025DE cmpi.b #$e, d3 ; beq.w $25ec (no capture reaches it yet, not counted) */
        r->a[0] = 0x0000278Cu;                      /* 0x0025E2 lea.l $278c(pc), a0 */
        return -1;                                  /* 0x0025E6 jmp $55c.l */
    }

    r->a[7] += 4u;                                  /* 0x0025EC rts */
    return 0;
}
