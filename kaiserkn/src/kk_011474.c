/* ROM 0x011474: start fighter move 0x58 (sound 0x34/0x93, init velocities and X-history, face target via Kk_0076F0), animate via Kk_0066DE until A2+0x5E != 0, then clear state and exit to 0x0103D4. */
#include "kk_auto.h"

int Kk_011474(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint16_t d0w, d5w;

    wr16(m, a2 + 0x5Au, 0x0058u);                                  /* 0x011474 move.w #$58, $5a(a2) */
    push_long(m, r, 0x0001147Eu);                                  /* 0x01147A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01147E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0034u);                          /* 0x011482 move.w #$34, d0 */
    push_long(m, r, 0x0001148Cu);                                  /* 0x011486 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01148C movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x011490 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0093u);                          /* 0x011494 move.w #$93, d0 */
    push_long(m, r, 0x0001149Eu);                                  /* 0x011498 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01149E movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x0114A2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0x0000A000u);                              /* 0x0114A6 move.l #$a000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x0114AE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x0114B2 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x0114B6 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x0114BA clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x0114BE move.w #$a, $10(a2) */

    d0w = rd16(m, a2 + 4u);                                        /* 0x0114C4 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0xC4u, d0w);                                      /* 0x0114C8 move.w d0, $c4(a2) */
    wr16(m, a2 + 0xC6u, d0w);                                      /* 0x0114CC move.w d0, $c6(a2) */
    wr16(m, a2 + 0xC8u, d0w);                                      /* 0x0114D0 move.w d0, $c8(a2) */
    wr16(m, a2 + 0xCAu, d0w);                                      /* 0x0114D4 move.w d0, $ca(a2) */
    wr16(m, a2 + 0xCCu, d0w);                                      /* 0x0114D8 move.w d0, $cc(a2) */
    wr16(m, a2 + 0xCEu, d0w);                                      /* 0x0114DC move.w d0, $ce(a2) */

    push_long(m, r, 0x000114E4u);                                  /* 0x0114E0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    r->d[6] = 0u;                                                  /* 0x0114E4 moveq #$0, d6 */
    r->d[7] = 0u;                                                  /* 0x0114E6 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x0114E8..0x0114EE btst.b #$0, $c(a2) ; bne.b $114f4 */
        wr32(m, a2 + 0x38u, (uint32_t)(0u - rd32(m, a2 + 0x38u))); /* 0x0114F0 neg.l $38(a2) */
    }

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x0114F4..0x0114F8 tst.w $5e(a2) ; bne.w $115c8 */
            break;
        }
        if ((r->d[7] & 0xFFFFu) == 0u) {                           /* 0x0114FC..0x0114FE tst.w d7 ; bne.b $11516 */
            uint32_t d0 = rd32(m, a2 + 0x34u);                     /* 0x011500 move.l $34(a2), d0 */
            if ((int32_t)d0 < 0) {                                 /* 0x011504 bpl.b $11508 */
                /* 0x011506 (not counted: impossible, D6 = D7 = 0 in the first frame, and a wait that comes back leaves the loop) */
                return -1;
            }
            r->d[0] = d0;
            if ((int32_t)d0 >= 0x00080000) {                       /* 0x011508..0x01150E cmpi.l #$80000, d0 ; blt.b $11528 */
                /* 0x011510..0x011524 (not counted: impossible, D6 = D7 = 0 in the first frame, and a wait that comes back leaves the loop) */
                return -1;
            }
        } else {
            /* 0x011516..0x011524 (not counted: impossible, D6 = D7 = 0 in the first frame, and a wait that comes back leaves the loop) */
            return -1;
        }

        a0 = rd32(m, a2 + 0xAAu);                                  /* 0x011528 movea.l $aa(a2), a0 */
        a0 += 0x0Au;                                               /* 0x01152C adda.w #$a, a0 */
        if ((r->d[6] & 1u) == 0u) {                                /* 0x011530..0x011534 btst.b #$0, d6 ; bne.b $11562 */
            d0w = (uint16_t)(rd16(m, r->a[4] + 2u) + rd16(m, a2 + 0x16u)); /* 0x011536..0x01153A */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a0, d0w);                                      /* 0x01153E move.w d0, (a0)+ */
            a0 += 2u;
            d0w = (uint16_t)(rd16(m, a2 + 0xC8u) - rd16(m, a2 + 4u) - rd16(m, a2 + 0x34u)); /* 0x011540..0x011548 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a0, d0w);                                      /* 0x01154C move.w d0, (a0)+ */
            a0 += 2u;
            wr16(m, a0, 0u);                                       /* 0x01154E move.w #$0, (a0)+ */
            a0 += 2u;
            wr16(m, a0, 9u);                                       /* 0x011552 move.w #$9, (a0)+ */
            a0 += 2u;
            d5w = (uint16_t)(rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)); /* 0x011556..0x01155A */
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, a0, d5w);                                      /* 0x01155E move.w d5, (a0)+ */
            a0 += 2u;
            r->a[0] = a0;
        } else {                                                   /* 0x011560 bra.b $1158c */
            /* 0x011562..0x01158A (not counted: impossible, D6 = D7 = 0 in the first frame, and a wait that comes back leaves the loop) */
            return -1;
        }

        wr8(m, a2 + 0x67u, 0xFFu);                                 /* 0x01158C move.b #$ff, $67(a2) */
        push_long(m, r, r->d[6]);                                  /* 0x011592 movem.l d6, -(a7) */
        push_long(m, r, 0x0001159Au);                              /* 0x011596 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x01159A */
        r->d[6] = rd32(m, r->a[7]);                                /* 0x01159A movem.l (a7)+, d6 */
        r->a[7] += 4u;

        wr16(m, a2 + 0xCEu, rd16(m, a2 + 0xCCu));                  /* 0x01159E move.w $cc(a2), $ce(a2) */
        wr16(m, a2 + 0xCCu, rd16(m, a2 + 0xCAu));                  /* 0x0115A4 move.w $ca(a2), $cc(a2) */
        wr16(m, a2 + 0xCAu, rd16(m, a2 + 0xC8u));                  /* 0x0115AA move.w $c8(a2), $ca(a2) */
        wr16(m, a2 + 0xC8u, rd16(m, a2 + 0xC6u));                  /* 0x0115B0 move.w $c6(a2), $c8(a2) */
        wr16(m, a2 + 0xC6u, rd16(m, a2 + 0xC4u));                  /* 0x0115B6 move.w $c4(a2), $c6(a2) */
        wr16(m, a2 + 0xC4u, rd16(m, a2 + 4u));                     /* 0x0115BC move.w $4(a2), $c4(a2) */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));     /* 0x0115C2 addq.w #$1, d6 */
    }                                                              /* 0x0115C4 bra.w $114f4 */

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x0115C8 clr.w $5e(a2) */
    wr16(m, a2 + 0xC4u, 0u);                                       /* 0x0115CC clr.w $c4(a2) */
    wr16(m, a2 + 0xC6u, 0u);                                       /* 0x0115D0 clr.w $c6(a2) */
    wr16(m, a2 + 0xC8u, 0u);                                       /* 0x0115D4 clr.w $c8(a2) */
    wr16(m, a2 + 0xCAu, 0u);                                       /* 0x0115D8 clr.w $ca(a2) */
    wr16(m, a2 + 0xCCu, 0u);                                       /* 0x0115DC clr.w $cc(a2) */
    wr16(m, a2 + 0xCEu, 0u);                                       /* 0x0115E0 clr.w $ce(a2) */
    a0 = rd32(m, a2 + 0xAAu);                                      /* 0x0115E4 movea.l $aa(a2), a0 */
    r->a[0] = a0;
    wr16(m, a0 + 0x0Au, 0u);                                       /* 0x0115E8 clr.w $a(a0) */
    { r->pc = 0x0103D4u; return 0; }                                                      /* 0x0115EC bra.w $103d4 (dispatcher, stack untouched) */
}
