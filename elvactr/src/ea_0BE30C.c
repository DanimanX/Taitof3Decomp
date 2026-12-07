/* ROM 0x0BE30C: "continue?" prompt step. Marks the object live (w[A4] = 1),
 * and depending on bit (w[A4+4]+2) of the countdown bit mask at A5-0x6108 it
 * either resets the score field (+0x5E, +0x6) and re-seeds +0x3C from
 * A5-0x6104, or BCD-rescales the score in +0x5E by 100 with the +1 remainder
 * clamped to 0x63. Then +0x4C = 0x258, waits until A5-0x6104 == +0x3C
 * (re-seeding both on every change), runs the input/menu step 0xBE906 and
 * finally stores the next handler 0xBE380 at +0x8 (or falls into the
 * continue-screen state at 0xBE3BC when W[A4] went negative):
 *
 *   0BE30C  w[A4] = 1 ; d0 = w[A4+4] ; d1 = l[A5-0x6108] ; d0 += 2 ;
 *           btst.l d0,d1 -> 0BE334
 *   0BE31E  w[A4+6] = 0 ; l[A4+0x5E] = 0 ; w[A4+0x3C] = w[A5-0x6104] ;
 *           jsr 0xC3904
 *   0BE334  w[A4+6] += 1 ; BCD rescale of l[A4+0x5E]
 *   0BE366  w[A4+0x4C] = 0x258 ; until w[A5-0x6104] == w[A4+0x3C]:
 *           w[A4+0x3C] = w[A5-0x6104] ; w[A4+0x4C] = 0x258 ; jsr 0xC3904
 *   0BE38A  bsr 0xBE906 ; a0 = 0xBE3BC ; b[A4+0x8DA] = 0 ;
 *           if w[A4] < 0 -> jmp 0xBE3BC ; b[A4+0x8DA] = 0xFF ;
 *           l[A4+0x8] = 0xBE380 ; rts
 */
#include "ea_auto.h"

int Ea_0BE30C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4, 1u);                              /* 0x0BE30C move.w #$1,(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 4u));        /* 0x0BE310 */
    r->d[1] = rd32(m, a5 - 0x6108u);                      /* 0x0BE314 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 2u)); /* 0x0BE318 */
    /* 0x0BE31A btst.l d0,d1 ; 0x0BE31C bne.b $be334 */
    if ((r->d[1] & (1u << ((uint16_t)r->d[0] & 31u))) == 0u) {
        wr16(m, a4 + 6u, 0u);                             /* 0x0BE31E */
        wr32(m, a4 + 0x5Eu, 0u);                          /* 0x0BE322 */
        wr16(m, a4 + 0x3Cu, rd16(m, a5 - 0x6104u));       /* 0x0BE326 */
        push_long(m, r, 0x000BE332u);                     /* 0x0BE32C jsr $c3904.l */
        (void)Ea_0C3904(m, r);
    } else {
        /* 0x0BE334 addq.w #1,$6(a4) ; 0x0BE338 move.l $5e(a4),d0 ;
         * 0x0BE33C move.l d0,d1 */
        uint32_t q, r32;

        wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + 1u));
        r->d[0] = rd32(m, a4 + 0x5Eu);
        r->d[1] = r->d[0];
        /* 0x0BE33E divu.l #$64,d0 (32/32) ; 0x0BE346 divu.w #$64,d1 */
        q = r->d[0] / 0x64u;
        r->d[0] = q;
        r32 = r->d[1];
        if (r32 / 0x64u <= 0xFFFFu)
            r->d[1] = ((r32 % 0x64u) << 16) | (r32 / 0x64u);
        /* 0x0BE34A swap d1 ; 0x0BE34C ext.l d1 ; 0x0BE34E addq.w #1,d1 */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u));
        /* 0x0BE350 cmpi.w #$63,d1 ; 0x0BE354 bls.b $be358 ;
         * 0x0BE356 moveq #$63,d1 */
        if ((uint16_t)r->d[1] > 0x0063u)
            r->d[1] = 0x63u;
        /* 0x0BE358 mulu.l #$64,d0 ; 0x0BE360 add.l d1,d0 ;
         * 0x0BE362 move.l d0,$5e(a4) */
        r->d[0] = r->d[0] * 0x64u;
        r->d[0] = r->d[0] + r->d[1];
        wr32(m, a4 + 0x5Eu, r->d[0]);
    }

    wr16(m, a4 + 0x4Cu, 0x0258u);                 /* 0x0BE366 */
    for (;;) {
        /* 0x0BE380 move.w -$6104(a5),d0 ; 0x0BE384 cmp.w $3c(a4),d0 ;
         * 0x0BE388 bne.b $be36e */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6104u));
        if (rd16(m, a4 + 0x3Cu) == (uint16_t)r->d[0])
            break;
        /* 0x0BE36E move.w -$6104(a5),$3c(a4) ; 0x0BE374 move.w #$258,$4c(a4) ;
         * 0x0BE37A jsr $c3904.l */
        wr16(m, a4 + 0x3Cu, rd16(m, a5 - 0x6104u));
        wr16(m, a4 + 0x4Cu, 0x0258u);
        push_long(m, r, 0x000BE380u);
        (void)Ea_0C3904(m, r);
    }

    push_long(m, r, 0x000BE38Eu);                 /* 0x0BE38A bsr.w $be906 */
    (void)Ea_0BE906(m, r);

    r->a[0] = 0x000BE3BCu;                        /* 0x0BE38E lea.l $be3bc(pc),a0 */
    wr8(m, a4 + 0x8DAu, 0u);                      /* 0x0BE392 sf.b $8da(a4) */
    if ((int16_t)rd16(m, a4) < 0)                 /* 0x0BE396/0x0BE398 bmi */
        return -1;                                /* 0x0BE3BC continue-screen state */
    wr8(m, a4 + 0x8DAu, 0xFFu);                   /* 0x0BE39A st.b $8da(a4) */
    wr32(m, a4 + 0x08u, 0x000BE380u);             /* 0x0BE39E move.l #$be380 */
    r->a[7] += 4u;                                /* 0x0BE3A6 rts */
    return 0;
}
