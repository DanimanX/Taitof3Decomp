/* ROM 0x03D752: pulse/cycle the stage-title palettes (0x5108/0x5208 via
 * 0x002C50) while yielding one frame per half-step via 0x0014F2, repeated
 * D7.w times. */
#include "gl_auto.h"

int Gl_03D752(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)r->d[7];

    d7w = (uint16_t)(d7w - 1u);                                        /* 0x03D752 subq.w #1, d7 */
    r->d[7] = set_word(r->d[7], d7w);

    for (;;) {
        r->d[1] = 0x0000000Du;                                         /* 0x03D754 moveq #$d, d1 */
        r->d[0] = set_word(r->d[0], 0x5108u);                          /* 0x03D756 move.w #$5108, d0 */
        r->a[0] = 0x0003D48Au;                                         /* 0x03D75A lea.l $3d48a(pc), a0 */
        push_long(m, r, 0x03D764u);                                    /* 0x03D75E jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], 0x5208u);                          /* 0x03D764 move.w #$5208, d0 */
        r->a[0] = 0x0003D4C2u;                                         /* 0x03D768 lea.l $3d4c2(pc), a0 */
        push_long(m, r, 0x03D772u);                                    /* 0x03D76C jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;

        push_word(m, r, 1u);                                           /* 0x03D772 move.w #1, -(a7) */
        push_long(m, r, 0x03D77Cu);                                    /* 0x03D776 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x03D77Cu)                                        /* yielded to another task */
            return 0;

        /* 0x03D77C..0x03D7AC (no capture resumes past the first yield yet, not counted) */
        r->a[7] += 2u;                                                 /* 0x03D77C addq.l #2, a7 */
        r->d[1] = 0x0000000Du;                                         /* 0x03D77E */
        r->d[0] = set_word(r->d[0], 0x5108u);                          /* 0x03D780 */
        r->a[0] = 0x0003D4A6u;                                         /* 0x03D784 */
        push_long(m, r, 0x03D78Eu);                                    /* 0x03D788 jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], 0x5208u);                          /* 0x03D78E */
        r->a[0] = 0x0003D4DEu;                                         /* 0x03D792 */
        push_long(m, r, 0x03D79Cu);                                    /* 0x03D796 jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;

        push_word(m, r, 1u);                                           /* 0x03D79C */
        push_long(m, r, 0x03D7A6u);                                    /* 0x03D7A0 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x03D7A6u)
            return 0;
        r->a[7] += 2u;                                                 /* 0x03D7A6 */

        d7w = (uint16_t)(d7w - 1u);                                    /* 0x03D7A8 subq.w #1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w < 0)                                          /* 0x03D7AA bpl.b $3d754 */
            break;
    }

    r->a[7] += 4u;                                                     /* 0x03D7AC rts */
    return 0;
}
