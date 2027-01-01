/* ROM 0x0922FE: advance sprite animation frame for object at A4, draw via Pb_002A70, spawn 0x092378 at step 8, and exit to successor state. */
#include "pb_auto.h"

/* partial 0x08A49C (not counted): allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_092378 (missing from Pb_08A49C switch). */
static int sub_08A49C_92378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);

    if (fn != 0x00092378u) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            wr32(m, r->a[6], fn);
            push_long(m, r, 0x0008A4C4u);
            if (Pb_092378(m, r) != 0) {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0922FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0u);                  /* 0x0922FE movem.l (a4), d0-d4/a0 */
    uint32_t d1 = rd32(m, a4 + 4u);
    uint32_t d2 = rd32(m, a4 + 8u);
    uint32_t d3 = rd32(m, a4 + 12u);
    uint32_t d4 = rd32(m, a4 + 16u);
    uint32_t a0 = rd32(m, a4 + 20u);
    uint16_t d4w, d5w;
    uint32_t d5, d6;

    d4w = (uint16_t)((uint16_t)d4 + 1u);            /* 0x092302 addq.w #$1, d4 */
    d4 = set_word(d4, d4w);
    d5w = d4w;                                      /* 0x092304 move.w d4, d5 */
    d5w >>= 2;                                      /* 0x092306 lsr.w #$2, d5 */
    d5 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d5w * 4)); /* 0x092308 move.l (a0, d5.w * 4), d5 */
    if ((int32_t)d5 < 0) {                          /* 0x09230C bpl.w $92314 */
        d4 = 0u;                                    /* 0x092310 moveq #$0, d4 */
        d5 = rd32(m, a0);                           /* 0x092312 move.l (a0), d5 */
    }

    d6 = 0u;                                        /* 0x092314 moveq #$0, d6 */
    if ((int32_t)d2 >= 0) {                         /* 0x092316..0x092318 tst.l d2 ; bmi.w $9231e */
        d6 = 1u;                                    /* 0x09231C moveq #$1, d6 */
    }

    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x09231E swap d0 */
    d1 = (d1 << 16) | (d1 >> 16);                   /* 0x092320 swap d1 */
    push_word(m, r, (uint16_t)d6);                  /* 0x092322 move.w d6, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x092324 move.w #$1ac, -(a7) */
    push_word(m, r, (uint16_t)d1);                  /* 0x092328 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x09232A move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* 0x09232C move.w #$0, -(a7) */
    push_long(m, r, d5);                            /* 0x092330 move.l d5, -(a7) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[0] = a0;

    push_long(m, r, 0x00092338u);                   /* 0x092332 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 0x0Eu;                               /* 0x092338 lea.l $e(a7), a7 */

    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x09233C swap d1 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x09233E swap d0 */

    if (rd8(m, a5 + 0x3026u) != 0u) {               /* 0x092340..0x092344 tst.b $3026(a5) ; bne.b $922c8 */
        r->pc = 0x000922C8u;
        return 0;
    }

    if ((uint16_t)r->d[4] == 8u) {                  /* 0x092346..0x09234A cmpi.w #$8, d4 ; bne.w $9235c */
        push_long(m, r, 0x00092378u);               /* 0x09234E move.l #$92378, -(a7) */
        push_long(m, r, 0x0009235Au);               /* 0x092354 jsr $8a49c.l */
        if (sub_08A49C_92378(m, r) != 0) {
            return -1;
        }
        r->a[7] += 4u;                              /* 0x09235A addq.w #$4, a7 */
    }

    if ((uint16_t)r->d[4] != 0u) {                  /* 0x09235C..0x09235E tst.w d4 ; bne.b $922f2 */
        r->pc = 0x000922F2u;
        return 0;
    }

    r->pc = 0x00092234u;                            /* 0x092360 bra.w $92234 */
    return 0;
}
