/* ROM 0x0ACDC6: store A0+0x1A to 0x41F7B4 and update/draw 0x41F7B2 bubble/effect objects at A3 via Pb_0ACEB6 and Pb_0AC7EC. */
#include "pb_auto.h"

int Pb_0ACDC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w;
    int rc;

    r->a[7] = save_sp;                              /* 0x0ACDC6 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ACDCA move.w $1a(a0), $41f7b4.l */
    r->a[0] = r->a[3];                              /* 0x0ACDD2 movea.l a3, a0 */
    d0w = rd16(m, 0x0041F7B2u);                     /* 0x0ACDD4 move.w $41f7b2.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w != 0u) {                                /* 0x0ACDDA beq.w $ace4a */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0ACDDE subi.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        do {
            uint32_t loop_sp = r->a[7] - 8u;
            uint32_t cur_a0 = r->a[0];

            r->a[7] = loop_sp;                      /* 0x0ACDE2 movem.l d0/a0, -(a7) */
            wr32(m, loop_sp + 0u, r->d[0]);
            wr32(m, loop_sp + 4u, cur_a0);

            if ((rd8(m, cur_a0) & 0x80u) != 0u) {   /* 0x0ACDE6..0x0ACDEA btst.b #$7, (a0) ; beq.w $ace3c */
                if (rd8(m, cur_a0 + 2u) != 0x20u) { /* 0x0ACDEE..0x0ACDF4 cmpi.b #$20, $2(a0) ; bne.b $ace38 */
                    push_long(m, r, 0x000ACE3Cu);   /* 0x0ACE38 bsr.w $ac7ec */
                    if ((rc = Pb_0AC7EC(m, r)) < 0) return rc;
                } else {
                    uint16_t gm = rd16(m, 0x0041F76Eu);
                    if (gm != 0u && gm != 1u && rd8(m, cur_a0 + 5u) == 0u) { /* 0x0ACDF6..0x0ACE0E */
                        wr8(m, cur_a0 + 0u, 0u);    /* 0x0ACE10 clr.b (a0) */
                        wr8(m, cur_a0 + 1u, 0u);    /* 0x0ACE12 clr.b $1(a0) */
                        wr8(m, cur_a0 + 2u, 0u);    /* 0x0ACE16 move.b #$0, $2(a0) */
                        wr8(m, cur_a0 + 6u, 0u);    /* 0x0ACE1C clr.b $6(a0) */
                        wr8(m, cur_a0 + 7u, 0u);    /* 0x0ACE20 clr.b $7(a0) */
                    } else {
                        r->d[2] = set_word(r->d[2], 1u); /* 0x0ACE26 move.w #$1, d2 */
                        push_long(m, r, 0x000ACE2Eu);    /* 0x0ACE2A bsr.w $aceb6 */
                        if ((rc = Pb_0ACEB6(m, r)) < 0) return rc;
                        r->d[2] = set_word(r->d[2], 0u); /* 0x0ACE2E move.w #$0, d2 */
                        push_long(m, r, 0x000ACE36u);    /* 0x0ACE32 bsr.w $aceb6 */
                        if ((rc = Pb_0ACEB6(m, r)) < 0) return rc;
                    }
                }
            }

            r->d[0] = rd32(m, loop_sp + 0u);        /* 0x0ACE3C movem.l (a7)+, d0/a0 */
            r->a[0] = rd32(m, loop_sp + 4u);
            r->a[7] = loop_sp + 8u;
            r->a[0] += 0x10u;                       /* 0x0ACE40 adda.l #$10, a0 */
            d0w = (uint16_t)(r->d[0] - 1u);         /* 0x0ACE46 dbra d0, $acde2 */
            r->d[0] = set_word(r->d[0], d0w);
        } while (d0w != 0xFFFFu);
    }

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0ACE4A movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0ACE4E rts */
    return 0;
}
