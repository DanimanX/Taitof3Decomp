/* ROM 0x03D68E: area-title display task; if A5-0x5D1C is non-negative, exit
 * immediately via 0x0016D0; otherwise step through the stage table at
 * 0x03D4FA, pulsing palettes via 0x03D752 and spawning banner objects. */
#include "gl_auto.h"

/* 0x0016D0 (no capture reaches it yet, not counted): release the current task. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                                      /* 0x0016D0 movea.l $413000.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                        /* 0x0016D6 clr.w -$2(a6) */
    for (;;) {                                                         /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                                             /* 0x001512 lea $1fe(a6), a6 */
        if (r->a[6] >= 0x413000u) {                                    /* 0x001516..0x00151C */
            r->a[7] = rd32(m, 0x413004u);                              /* 0x001520 movea.l $413004.l, a7 */
            break;
        }
        /* 0x0014B6..0x0014F0 (no capture reaches another runnable TCB yet, not counted) */
        {
            uint16_t status = rd16(m, r->a[6]);
            r->a[6] += 2u;
            r->d[1] = set_word(r->d[1], status);
            if ((status & 0x8000u) == 0u)
                continue;
            r->a[7] = rd32(m, r->a[6]);
            r->d[1] = set_word(r->d[1], status + 1u);
            if (status == 0xFFFFu) {
                uint32_t timer = r->a[7] + 0x40u;
                uint16_t remaining = (uint16_t)(rd16(m, timer) - 1u);
                wr16(m, timer, remaining);
                if (remaining != 0u)
                    continue;
                wr32(m, 0x413000u, r->a[6]);
            } else {
                wr32(m, 0x413000u, r->a[6]);
                wr16(m, r->a[6] + 6u, 0u);
                r->a[6] -= 2u;
                wr16(m, r->a[6], 0xFFFFu);
            }
            for (unsigned i = 0; i < 8u; ++i) {
                r->d[i] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            for (unsigned i = 0; i < 7u; ++i) {
                r->a[i] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            break;
        }
    }

    r->sr &= 0xF0FFu;                                                  /* 0x001526 andi.w #$f0ff, sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                              /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03D752: pulse/cycle the stage-title palettes via 0x002C50 and yield
 * via 0x0014F2. */
static int sub_3D752(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)r->d[7];

    d7w = (uint16_t)(d7w - 1u);                                        /* 0x03D752 */
    r->d[7] = set_word(r->d[7], d7w);

    for (;;) {
        r->d[1] = 0x0000000Du;                                         /* 0x03D754 */
        r->d[0] = set_word(r->d[0], 0x5108u);                          /* 0x03D756 */
        r->a[0] = 0x0003D48Au;                                         /* 0x03D75A */
        push_long(m, r, 0x03D764u);                                    /* 0x03D75E */
        if (Gl_002C50(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], 0x5208u);                          /* 0x03D764 */
        r->a[0] = 0x0003D4C2u;                                         /* 0x03D768 */
        push_long(m, r, 0x03D772u);                                    /* 0x03D76C */
        if (Gl_002C50(m, r) < 0)
            return -1;

        push_word(m, r, 1u);                                           /* 0x03D772 */
        push_long(m, r, 0x03D77Cu);                                    /* 0x03D776 */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x03D77Cu)
            return 0;

        /* 0x03D77C..0x03D7AC (no capture resumes past the first yield yet, not counted) */
        r->a[7] += 2u;
        r->d[1] = 0x0000000Du;
        r->d[0] = set_word(r->d[0], 0x5108u);
        r->a[0] = 0x0003D4A6u;
        push_long(m, r, 0x03D78Eu);
        if (Gl_002C50(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], 0x5208u);
        r->a[0] = 0x0003D4DEu;
        push_long(m, r, 0x03D79Cu);
        if (Gl_002C50(m, r) < 0)
            return -1;

        push_word(m, r, 1u);
        push_long(m, r, 0x03D7A6u);
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x03D7A6u)
            return 0;
        r->a[7] += 2u;

        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w < 0)
            break;
    }

    r->a[7] += 4u;
    return 0;
}

int Gl_03D68E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d7w;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {                           /* 0x03D68E tst.b -$5d1c(a5) ; 0x03D692 bpl.w $3d74c */
        push_long(m, r, 0x03D752u);                                    /* 0x03D74C jsr $16d0.l */
        return finish_task(m, r);
    }

    wr8(m, a5 + 0x68E0u, 0u);                                          /* 0x03D696 sf.b $68e0(a5) */
    d0w = rd16(m, a5 - 0x5CEEu) & 7u;                                  /* 0x03D69A..0x03D69E */
    d0w = rd16(m, 0x0003D4FAu + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x03D6A2 move.w $fe56(a16,d0.w*2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[3] = 0x0003D4FAu + (uint32_t)(int32_t)(int16_t)d0w;           /* 0x03D6A8 lea.l $fe50(a16,d0.w), a3 */

    for (;;) {
        d7w = rd16(m, r->a[3]);                                        /* 0x03D6AE move.w (a3)+, d7 */
        r->a[3] += 2u;
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w < 0)                                          /* 0x03D6B0 bmi.b $3d6cc */
            break;
        if (d7w != 0u) {                                               /* 0x03D6B2 beq.b $3d6ba */
            d7w >>= 1;                                                 /* 0x03D6B4 lsr.w #1, d7 */
            r->d[7] = set_word(r->d[7], d7w);
            push_long(m, r, 0x03D6BAu);                                /* 0x03D6B6 jsr $3d752(pc) */
            if (sub_3D752(m, r) < 0)
                return -1;
            if (r->pc != 0x03D6BAu)
                return 0;
        }
        /* 0x03D6BA..0x03D6CA (no capture resumes past 0x03D752 yet, not counted) */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]) << 8;
        r->a[3] += 2u;
        r->d[4] = rd32(m, r->a[3]);
        r->a[3] += 4u;
        r->d[3] = 0x0000000Bu;
        push_long(m, r, 0x03D6CAu);
        if (Gl_03A4A4(m, r) < 0)
            return -1;
    }

    /* 0x03D6CC..0x03D74C (no capture reaches past loop end yet, not counted) */
    r->d[7] = set_word(r->d[7], 0x004Bu);
    push_long(m, r, 0x03D6D4u);
    if (sub_3D752(m, r) < 0)
        return -1;
    if (r->pc != 0x03D6D4u)
        return 0;
    wr8(m, a5 + 0x68E0u, 0xFFu);
    r->d[7] = 3u;
    r->d[1] = 0x0Du;
    r->d[2] = set_word(r->d[2], 0x0010u);
    do {
        r->d[0] = set_word(r->d[0], 0x5108u);
        r->a[0] = 0x0003D48Au;
        push_long(m, r, 0x03D6ECu);
        if (Gl_002D74(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], 0x5208u);
        r->a[0] = 0x0003D4C2u;
        push_long(m, r, 0x03D6F8u);
        if (Gl_002D74(m, r) < 0)
            return -1;
        push_word(m, r, 1u);
        push_long(m, r, 0x03D702u);
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x03D702u)
            return 0;
        r->a[7] += 2u;
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x0010u);
        r->d[0] = set_word(r->d[0], 0x5108u);
        r->a[0] = 0x0003D4A6u;
        push_long(m, r, 0x03D714u);
        if (Gl_002D74(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], 0x5208u);
        r->a[0] = 0x0003D4DEu;
        push_long(m, r, 0x03D720u);
        if (Gl_002D74(m, r) < 0)
            return -1;
        push_word(m, r, 1u);
        push_long(m, r, 0x03D72Au);
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x03D72Au)
            return 0;
        r->a[7] += 2u;
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x0010u);
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[1] = 0x0Du;
    r->a[0] = 0x0001370Cu;
    r->d[0] = set_word(r->d[0], 0x5108u);
    push_long(m, r, 0x03D744u);
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x5208u);
    push_long(m, r, 0x03D74Cu);
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_long(m, r, 0x03D752u);
    return finish_task(m, r);
}
