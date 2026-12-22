/* ROM 0x010FEE: fighter special-move task (action 0x11): 29 frames of a shaking two-part sprite, then hold the next animation forever. */
#include "kk_auto.h"

/* Reuse the static yielding animation helper (0x0066DE, resume 0x00690A) of kk_00CF62.c. */
#define Kk_00CF62 sKk_010FEE_unused_00CF62
static int sKk_010FEE_unused_00CF62(const f3mem_t *m, f3regs_t *r);
#include "kk_00CF62.c"
#undef Kk_00CF62

static int sound_010FEE(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret)
{
    push_long(m, r, r->d[0]);                                  /* movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], id);
    push_long(m, r, ret);                                      /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                /* movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return 0;
}

static void swap_010FEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 2u));             /* 0x011080 / 0x0110AA */
    wr16(m, a3 + 2u, rd16(m, a3 + 0x0Cu));                     /* 0x011084 / 0x0110AE */
    wr16(m, a3 + 0x0Cu, (uint16_t)r->d[0]);                    /* 0x01108A / 0x0110B4 */
}

int Kk_010FEE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint32_t a3, ret;
    uint16_t w;
    int res, guard = 0;

    switch (r->pc) {
    case 0x010FEEu: goto L_10FEE;
    case 0x00690Au: goto L_690A;
    case 0x0110A0u: goto L_110A0;
    case 0x0110EAu: goto L_110EA;
    default: return -1;
    }

L_10FEE:
    wr32(m, a2 + 0xB8u, 0u);                                   /* 0x010FEE */
    wr16(m, a2 + 0x5Au, 0x11u);                                /* 0x010FF2 */
    push_long(m, r, 0x00010FFCu);                              /* 0x010FF8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (sound_010FEE(m, r, 0x93u, 0x0001100Au) < 0) return -1; /* 0x010FFC..0x01100A */
    wr32(m, a2 + 0x34u, 0u);                                   /* 0x01100E */
    wr32(m, a2 + 0x38u, 0u);                                   /* 0x011012 */
    wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x011016 */
    wr32(m, a2 + 0x40u, 0u);                                   /* 0x01101A */
    wr16(m, a2 + 0x62u, 0u);                                   /* 0x01101E */
    wr16(m, a2 + 0x10u, 0x0Cu);                                /* 0x011022 */
    push_long(m, r, 0x0001102Cu);                              /* 0x011028 jsr $76f6.w */
    if (Kk_0076F6(m, r) < 0) return -1;
    a3 = rd32(m, a2 + 0xAAu) + 0x0Au;                          /* 0x01102C..0x011030 */
    r->a[3] = a3;
    wr16(m, a3 + 0x0Au, 0u);                                   /* 0x011034 */
    wr16(m, a3 + 2u, 0u);                                      /* 0x011038 */
    wr16(m, a3 + 0x0Cu, 0u);                                   /* 0x01103C */
    wr16(m, a3 + 4u, 0u);                                      /* 0x011040 */
    wr16(m, a3 + 0x0Eu, 0u);                                   /* 0x011044 */
    wr16(m, a3 + 6u, rd16(m, a2 + 0x10u));                     /* 0x011048 */
    wr16(m, a3 + 0x10u, rd16(m, a2 + 0x10u));                  /* 0x01104E */
    w = (uint16_t)(rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)); /* 0x011054..0x011058 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a3 + 8u, w);                                       /* 0x01105C */
    wr16(m, a3 + 0x12u, w);                                    /* 0x011060 */
    r->d[7] = 0u;                                              /* 0x011064 */

L_11066:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));     /* 0x011066 */
    if ((uint16_t)r->d[7] == 0x1Eu)                            /* 0x011068..0x01106C cmpi.w #$1e, d7 ; beq.b $110ba */
        goto L_110BA;
    a3 = r->a[3];
    wr16(m, a3 + 2u, (uint16_t)(rd16(m, a3 + 2u) - 2u));       /* 0x01106E */
    wr16(m, a3 + 0x0Cu, (uint16_t)(rd16(m, a3 + 0x0Cu) + 2u)); /* 0x011072 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x16u));          /* 0x011076 */
    if (r->d[7] & 1u)                                          /* 0x01107A..0x01107E btst.b #$0, d7 ; beq.b $1108e */
        swap_010FEE(m, r);
    w = (uint16_t)(rd16(m, r->a[4] + 2u) + rd16(m, a2 + 0x16u)); /* 0x01108E..0x011092 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a3, w);                                            /* 0x011096 */
    push_long(m, r, a3);                                       /* 0x011098 */
    push_long(m, r, 0x000110A0u);                              /* 0x01109C jsr $66de.w */
    res = advance_animation(m, r, 0);
    if (res != 0)
        return res < 0 ? -1 : 0;

L_110A0:
    r->a[3] = rd32(m, r->a[7]);                                /* 0x0110A0 */
    r->a[7] += 4u;
    if (r->d[7] & 1u)                                          /* 0x0110A4..0x0110A8 btst.b #$0, d7 ; beq.b $11066 */
        swap_010FEE(m, r);
    goto L_11066;                                              /* 0x0110B8 bra.b $11066 */

L_110BA:
    if (sound_010FEE(m, r, 0x38u, 0x000110C8u) < 0) return -1; /* 0x0110BA..0x0110C8 */
    r->a[4] += 0x10u;                                          /* 0x0110CC */
    wr16(m, a2 + 0x62u, 0u);                                   /* 0x0110D0 */
    guard = 0;

L_110D4:
    if (++guard > 1000)
        return -1;
    a3 = r->a[3];
    w = (uint16_t)(rd16(m, a2 + 0x16u) + rd16(m, r->a[4] + 2u)); /* 0x0110D4..0x0110D8 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a3, w);                                            /* 0x0110DC */
    wr16(m, a3 + 0x0Au, w);                                    /* 0x0110DE */
    push_long(m, r, a3);                                       /* 0x0110E2 */
    push_long(m, r, 0x000110EAu);                              /* 0x0110E6 jsr $66de.w */
    res = advance_animation(m, r, 0);
    if (res != 0)
        return res < 0 ? -1 : 0;

L_110EA:
    r->a[3] = rd32(m, r->a[7]);                                /* 0x0110EA */
    r->a[7] += 4u;
    goto L_110D4;                                              /* 0x0110EE bra.b $110d4 */

L_690A: /* resume inside 0x0066DE (no capture reaches it yet) */
    ret = rd32(m, r->a[7] + 2u);
    guard = 0;
    res = advance_animation(m, r, 1);
    if (res != 0)
        return res < 0 ? -1 : 0;
    if (ret == 0x000110A0u)
        goto L_110A0;
    if (ret == 0x000110EAu)
        goto L_110EA;
    return -1;
}
