/* ROM 0x0ED406: process a coin input, queue its notification, and award
 * credits when the running coin count reaches the configured threshold. */
#include "bb_auto.h"

/* ROM 0x0ED4D6: count consecutive inactive samples for this input. */
static int sample_input(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t mask = 1u << (r->d[2] & 31u);

    if ((r->d[1] & mask) || rd8(m, r->a[5] - 0x7E62u)) { /* 0x0ED4D6-0x0ED4DE */
        wr8(m, a0, 0u);                               /* 0x0ED4EC */
    } else {
        uint8_t count = (uint8_t)(rd8(m, a0) + 1u);    /* 0x0ED4E0 */

        wr8(m, a0, count);
        /* 0x0ED516 enters the nonreturning Line-A error handler. */
        if (count > 0x1Eu)                            /* 0x0ED4E2-0x0ED4E6 */
            return -1;
    }
    r->a[7] += 4u;                                    /* 0x0ED4EA / 0x0ED4EE */
    return 0;
}

/* ROM 0x0F4E76: append the E4/FF notification to the console ring. */
static void notify_coin(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                    /* 0x0F4E76 */
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x000F4E7Eu);                     /* 0x0F4E7A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                                    /* 0x0F4E7E */
    r->a[7] -= 2u;                                    /* 0x0F4E80 */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4E88u);                     /* 0x0F4E84 */
    Bb_0F4F8A(m, r);
    r->a[7] += 6u;                                    /* 0x0F4E88-0x0F4E8A */
}

int Bb_0ED406(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], credits = a5 - 0x7DE0u;
    uint32_t a2 = r->a[2], a4 = r->a[4];
    uint32_t mask = 1u << (r->d[2] & 31u);

    push_long(m, r, 0x000ED40Au);                     /* 0x0ED406 */
    if (sample_input(m, r) < 0)
        return -1;

    if (r->d[3] & mask) {                             /* 0x0ED40A-0x0ED40C */
        uint32_t pending = r->a[0] + 1u;
        uint16_t count, threshold;

        wr8(m, pending, (uint8_t)(rd8(m, pending) + 1u)); /* 0x0ED410 */
        wr8(m, a5 - 0x7D8Eu, (uint8_t)(rd8(m, a5 - 0x7D8Eu) + 1u)); /* 0x0ED414 */
        push_long(m, r, 0x000ED41Eu);                 /* 0x0ED418 */
        notify_coin(m, r);
        wr16(m, a5 - 0x7D90u, (uint16_t)(rd16(m, a5 - 0x7D90u) + 1u)); /* 0x0ED41E */
        wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u));    /* 0x0ED422 */
        threshold = rd16(m, a2);                      /* 0x0ED424 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | threshold;
        if (threshold == rd16(m, a4)) {               /* 0x0ED426-0x0ED428 */
            wr16(m, a4, 0u);                          /* 0x0ED42C */
            count = (uint16_t)(rd16(m, credits) + rd16(m, a2 + 2u)); /* 0x0ED42E-0x0ED432 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | count;
            if ((int16_t)count > 9)                   /* 0x0ED436-0x0ED43C */
                r->d[0] = 9u;
            wr16(m, credits, (uint16_t)r->d[0]);      /* 0x0ED43E */
            wr16(m, r->a[3], 0xF0u);                 /* 0x0ED442 */
            /* 0x0ED446-0x0ED44A calls the RTS at 0x0ED460. */
            push_long(m, r, 0x000ED44Au);
            r->a[7] += 4u;
            goto out;
        }
    }
    if (rd8(m, a5 - 0x7D86u)) {                     /* 0x0ED44C-0x0ED450 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, credits); /* 0x0ED452 */
        push_long(m, r, 0x000ED45Au);                 /* 0x0ED456: RTS at 0x0ED460 */
        r->a[7] += 4u;
    }

out:
    r->d[4] &= 0xFFFF0000u;                           /* 0x0ED45A */
    r->a[7] += 4u;                                    /* 0x0ED45E */
    return 0;
}
