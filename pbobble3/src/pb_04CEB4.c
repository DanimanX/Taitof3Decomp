/* ROM 0x04CEB4: select entry pointer in A0 (via 0x04CEDA or 0x04CEEC -> Pb_04CEFE) gated by bit D0 of 0x41F84F/0x41F84E, or 0 if bit in 0x41F84F is set. */
#include "pb_auto.h"

/* ROM 0x00280E: add (A2, D6.w*8) to A5, subtract A5-0x241E from D0.w, and clear D0 if signed <= 0 or A5-0x2420 != 0. */
static int sub_00280E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t dst, src, diff;

    r->a[5] += rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)r->d[6] * 8)); /* 0x00280E adda.l (a2, d6.w * 8), a5 */

    dst = (uint16_t)r->d[0];
    src = rd16(m, r->a[5] - 0x241Eu);
    diff = (uint16_t)(dst - src);
    r->d[0] = set_word(r->d[0], diff);             /* 0x002812 sub.w -$241e(a5), d0 */

    if ((int16_t)dst <= (int16_t)src ||             /* 0x002816 ble.b $281e */
        rd16(m, r->a[5] - 0x2420u) != 0u) {         /* 0x002818..0x00281C tst.w -$2420(a5) ; beq.b $2820 */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    }

    r->a[7] += 4u;                                  /* 0x002820..0x002828 bra.b $2828 ; rts */
    return 0;
}

/* ROM 0x04CEDA: adjust D0 via 0x00280E, load D1.w from A5-0x240C, and select entry pointer A0 via Pb_04CEFE. */
static int sub_04CEDA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0004CEE0u);                   /* 0x04CEDA jsr $280e.l */
    if (sub_00280E(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x04CEE0 ext.w d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x240Cu)); /* 0x04CEE2 move.w -$240c(a5), d1 */
    push_long(m, r, 0x0004CEEAu);                   /* 0x04CEE6 bsr.w $4cefe */
    if (Pb_04CEFE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x04CEEA rts */
    return 0;
}

/* ROM 0x04CEEC: adjust D0 via Pb_002838, load D1.w from A5-0x2408, and select entry pointer A0 via Pb_04CEFE. */
static int sub_04CEEC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0004CEF2u);                   /* 0x04CEEC jsr $2838.l */
    if (Pb_002838(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x04CEF2 ext.w d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x2408u)); /* 0x04CEF4 move.w -$2408(a5), d1 */
    push_long(m, r, 0x0004CEFCu);                   /* 0x04CEF8 bsr.w $4cefe */
    if (Pb_04CEFE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x04CEFC rts */
    return 0;
}

int Pb_04CEB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint8_t bit = (uint8_t)(1u << (r->d[0] & 7u));

    r->a[7] = save_sp;                              /* 0x04CEB4 movem.l d0-d2/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[0] = 0u;                                   /* 0x04CEB8 suba.l a0, a0 */
    if ((rd8(m, 0x0041F84Fu) & bit) == 0u) {        /* 0x04CEBA..0x04CEC0 btst.l d0, $41f84f.l ; bne.b $4ced4 */
        if ((rd8(m, 0x0041F84Eu) & bit) != 0u) {    /* 0x04CEC2..0x04CEC8 btst.l d0, $41f84e.l ; bne.b $4ced0 */
            push_long(m, r, 0x0004CED4u);           /* 0x04CED0 bsr.w $4ceec */
            if (sub_04CEEC(m, r) < 0) {
                return -1;
            }
        } else {
            push_long(m, r, 0x0004CECEu);           /* 0x04CECA bsr.w $4ceda */
            if (sub_04CEDA(m, r) < 0) {
                return -1;
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CED4 movem.l (a7)+, d0-d2/a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x04CED8 rts */
    return 0;
}
