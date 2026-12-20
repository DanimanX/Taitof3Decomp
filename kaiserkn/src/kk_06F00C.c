/* ROM 0x06F00C: draw 3-digit score/time HUD sprite sequence from (A0+3..+1) using table 0x06F094/0x06F09C. */
#include "kk_auto.h"

int Kk_06F00C(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t save_all_regs[13] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
    };
    uint32_t regs[13];
    uint32_t loop_regs[10];
    uint32_t a2, a3;
    uint16_t d0w, d1w, d2w, d6w;
    uint8_t flag;
    int i, rc;

    /* 0x06F00C movem.l d0-d7/a0-a4,-(a7) */
    for (i = 12; i >= 0; i--) {
        uint32_t idx = save_all_regs[i];
        uint32_t v = (idx < 8u) ? r->d[idx] : r->a[idx - 8u];
        push_long(m, r, v);
    }

    /* 0x06F010..0x06F012 tst.b (a1) ; bmi.w $6f08e */
    if ((int8_t)rd8(m, r->a[1]) < 0) {
        goto done;
    }

    /* 0x06F016 movem.l d0,-(a7) */
    push_long(m, r, r->d[0]);

    /* 0x06F01A..0x06F024 lea.l $6f094(pc)/$6f09c(pc),a2 based on $6a7c(a5) */
    flag = rd8(m, r->a[5] + 0x6A7Cu);
    a2 = (flag == 0u) ? 0x0006F094u : 0x0006F09Cu;

    /* 0x06F028..0x06F034 index table $6f29c(pc) by (a1).b * 2, adda.w to a2 */
    d0w = (uint16_t)((uint16_t)rd8(m, r->a[1]) << 1);
    r->d[0] = set_word(r->d[0], d0w);
    a3 = 0x0006F29Cu;
    r->a[3] = a3;
    a2 = (uint32_t)((int32_t)a2 + (int32_t)(int16_t)rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d0w));
    r->a[2] = a2;

    /* 0x06F038 movem.l (a7)+,d1 */
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x06F03C..0x06F04A set d4 = ($6a7c == 0) ? 0x008000FF : 0x000000FF */
    r->d[4] = (rd8(m, r->a[5] + 0x6A7Cu) == 0u) ? 0x008000FFu : 0x000000FFu;

    /* 0x06F04E..0x06F05A setup d2, d3, d5, d6 */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d2w = (uint16_t)(rd16(m, a2) - d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 2u));
    r->d[5] = set_word(r->d[5], 0x035Eu);
    d6w = 2u;
    r->d[6] = set_word(r->d[6], d6w);

    /* 0x06F05E..0x06F08A loop 3 digits */
    for (;;) {
        uint8_t b = rd8(m, r->a[0] + 3u);
        if ((int8_t)b >= 0) {                                      /* 0x06F05E..0x06F062 tst.b $3(a0) ; bmi.b $6f07e */
            d0w = (uint16_t)((uint16_t)b + 0x133Bu);               /* 0x06F064..0x06F06C move.b, andi.w #$ff, addi.w #$133b */
            r->d[0] = set_word(r->d[0], d0w);

            /* 0x06F070 movem.l d0-d6/a0-a2,-(a7) */
            for (i = 2; i >= 0; i--) push_long(m, r, r->a[i]);
            for (i = 6; i >= 0; i--) push_long(m, r, r->d[i]);

            push_long(m, r, 0x0006F07Au);                          /* 0x06F074 jsr $3e3c.l */
            rc = Kk_003E3C(m, r);
            if (rc < 0) return rc;

            /* 0x06F07A movem.l (a7)+,d0-d6/a0-a2 */
            for (i = 0; i < 10; i++) {
                loop_regs[i] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            for (i = 0; i < 7; i++) r->d[i] = loop_regs[i];
            for (i = 0; i < 3; i++) r->a[i] = loop_regs[7 + i];
        }

        r->a[0] -= 1u;                                             /* 0x06F07E subq.w #1,a0 */
        d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 8u);                /* 0x06F080 addq.w #8,d2 */
        if (rd8(m, r->a[5] + 0x6A7Cu) != 0u) {                     /* 0x06F082..0x06F086 tst.b $6a7c(a5) ; beq */
            d2w = (uint16_t)(d2w + 8u);                            /* 0x06F088 addq.w #8,d2 */
        }
        r->d[2] = set_word(r->d[2], d2w);

        d6w = (uint16_t)((r->d[6] & 0xFFFFu) - 1u);                /* 0x06F08A dbra d6,$6f05e */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0xFFFFu) {
            break;
        }
    }

done:
    /* 0x06F08E movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 13; i++) {
        regs[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (i = 0; i < 8; i++) r->d[i] = regs[i];
    for (i = 0; i < 5; i++) r->a[i] = regs[8 + i];

    r->a[7] += 4u;                                                 /* 0x06F092 rts */
    return 0;
}
