/* ROM 0x0B00E2: reset the object at A4 — clear the word at +0x52 and bit 13 of
 * the word at +0x5E, ask the selector at 0x0045B2 (verdict in D0) and pick the
 * next task routine: 0x0B0FF4 when it returns 1, otherwise 0x0B0DE0.  Both
 * paths point A0 and the +0x20 field at A4+0x34 and clear the word at +0x44. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* CMP2.W Rn,(ea): C (bcs) when Rn is outside the signed inclusive bounds
 * {lo, hi} stored at (ea) and (ea)+2 — same model as ea_003C8C.c. */
static int cmp2_out_w(uint16_t v, uint16_t lo, uint16_t hi)
{
    int16_t s = (int16_t)v;
    return s < (int16_t)lo || s > (int16_t)hi;
}

/* ROM 0x0045B2 transcribed, returning the exact 32-bit D0 it leaves
 * (0, 1, 2 or 0x0000FFFF).  The shared Ea_0045B2 (src/ea_0045B2.c) decodes
 * 0x0BD534 `adda.w (a0,d1.w*2),a0` as "a0 += d1*2" instead of adding the WORD
 * at a0 + d1.w*2, so it probes the wrong map byte; this copy follows the ROM. */
static uint32_t s_sel45b2(const f3mem_t *m, uint32_t a4, uint32_t a5)
{
    uint16_t d0w = rd16(m, a4 + 0x0046u);                  /* 0x0045B2 */
    uint16_t d1w = (uint16_t)(rd16(m, a4 + 0x004Au) + 1u); /* 0x0045B6/0x0045BA */
    uint16_t i0, i1;
    uint32_t a0, a1;
    int16_t n;

    /* 0x0BD516: map probe against the bounds at A5+0x998..0x99E */
    i0 = (uint16_t)((int16_t)(uint16_t)(d0w - rd16(m, a5 + 0x0998u)) >> 2);
    if ((uint16_t)i0 < rd16(m, a5 + 0x099Cu)) {            /* 0x0BD51C cmp.w ; bcc */
        i1 = (uint16_t)((int16_t)(uint16_t)(d1w - rd16(m, a5 + 0x099Au)) >> 1);
        if ((uint16_t)i1 < rd16(m, a5 + 0x099Eu)) {        /* 0x0BD528 cmp.w ; bcc */
            a0 = rd32(m, a5 + 0x0994u);                    /* 0x0BD530 movea.l */
            /* 0x0BD534 adda.w (a0,d1.w*2),a0: add the word at a0 + sext(i1)*2 */
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 +
                  (uint32_t)((int32_t)(int16_t)i1 * 2));
            if (EA_MAP_BIT(m, a0, i0))                        /* 0x0BD538 bftst (a0){0:1} */
                return 0x0000FFFFu;                        /* 0x0BD550 bne -> 0x0045D6 */
        }
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0)                   /* 0x0BD552 tst.w ; bmi */
        return 0u;                                         /* 0x0BD59A moveq #0,d0 */

    n = (int16_t)rd16(m, 0x41B818u);                       /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                      /* 0x0BD564 lea.l */
    for (;;) {
        a0 = rd32(m, a1);                                  /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!cmp2_out_w(d0w, rd16(m, a0 + 0x0034u), rd16(m, a0 + 0x0036u)))
            if (!cmp2_out_w(d1w, rd16(m, a0 + 0x003Cu), rd16(m, a0 + 0x003Eu)))
                return 1u;                                 /* 0x0BD5A6 ret1 */
        if (rd32(m, a0 + 0x0024u) != 0u) {                 /* 0x0BD57C tst.l ; beq */
            if (!cmp2_out_w(d0w, rd16(m, a0 + 0x0024u), rd16(m, a0 + 0x0026u)))
                if (!cmp2_out_w(d1w, rd16(m, a0 + 0x002Cu), rd16(m, a0 + 0x002Eu)))
                    return 2u;                             /* 0x0BD59E ret2 */
        }
        n = (int16_t)(uint16_t)((uint16_t)n - 1u);         /* 0x0BD592 dbra d2 */
        if ((uint16_t)n == 0xFFFFu)
            break;
    }
    return 0u;                                             /* 0x0BD59A moveq #0,d0 */
}

int Ea_0B00E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0;

    /* 0x0B00E2 clr.w $52(a4) */
    wr16(m, a4 + 0x0052u, 0u);

    /* 0x0B00E6 bfclr $5e(a4){13:1}: bit 13 counts from the MSB of the byte at
     * a4+0x5E, i.e. bit 5 (mask 0x04) of the byte at a4+0x5F. */
    wr8(m, a4 + 0x005Fu, (uint8_t)(rd8(m, a4 + 0x005Fu) & ~0x04u));

    /* 0x0B00EC jsr $45B2.w */
    push_long(m, r, 0x0B00F0u);
    if (Ea_0045B2(m, r) != 0) return -1;
    d0 = s_sel45b2(m, a4, a5);     /* ROM-exact verdict; see s_sel45b2 */
    r->d[0] = d0;

    /* 0x0B00F0 cmpi.w #$1,d0 ; 0x0B00F4 bne.b $0B010C */
    if ((d0 & 0xFFFFu) == 1u) {
        /* 0x0B00F6 move.l #$B0FF4,$1C(a4) */
        wr32(m, a4 + 0x001Cu, 0x000B0FF4u);
        /* 0x0B00FE lea.l $34(a4),a0 */
        a0 = a4 + 0x0034u;
        r->a[0] = a0;
        /* 0x0B0102 move.l a0,$20(a4) */
        wr32(m, a4 + 0x0020u, a0);
        /* 0x0B0106 clr.w $44(a4) */
        wr16(m, a4 + 0x0044u, 0u);
        r->a[7] = sp + 4u;         /* 0x0B010A rts */
        return 0;
    }

    /* 0x0B010C bfclr $5e(a4){5:1}: bit 5 from the MSB of the byte at a4+0x5E,
     * i.e. mask 0x04 of that byte (word mask 0x0400 at +0x5E). */
    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & ~0x04u));

    /* 0x0B0112 move.l #$B0DE0,$1C(a4) */
    wr32(m, a4 + 0x001Cu, 0x000B0DE0u);
    /* 0x0B011A lea.l $34(a4),a0 */
    a0 = a4 + 0x0034u;
    r->a[0] = a0;
    /* 0x0B011E move.l a0,$20(a4) */
    wr32(m, a4 + 0x0020u, a0);
    /* 0x0B0122 clr.w $44(a4) */
    wr16(m, a4 + 0x0044u, 0u);
    r->a[7] = sp + 4u;             /* 0x0B0126 rts */
    return 0;
}
