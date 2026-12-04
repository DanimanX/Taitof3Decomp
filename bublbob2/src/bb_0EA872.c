/* ROM 0x0EA872: queue the eight channel levels for the selected sound
 * when its command type is below 2. */
#include "bb_auto.h"

/* ROM 0x0F4942: queue a channel-level change if its sound channel is active. */
static int queue_channel_level(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    const uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    const uint32_t saved_a0 = r->a[0], saved_a1 = r->a[1], saved_a2 = r->a[2];
    const uint32_t dpram = 0x00C00000u;
    uint32_t channel_address;
    uint8_t channel;

    push_movem(m, r, 0x0703u);                 /* 0x0F4942 movem.l d0-d1/a0-a2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x18u)); /* 0x0F4946 */
    r->a[0] = rd32(m, a5 - 0x7348u);           /* 0x0F494A */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x0F494E */
    channel_address = ++r->a[0];               /* 0x0F4952 */
    channel = rd8(m, channel_address);         /* 0x0F4956-0x0F495A */
    r->d[0] = channel & 0x7Fu;
    r->a[1] = a5 - 0x7340u;                   /* 0x0F495E */
    if (rd8(m, r->a[1] + r->d[0]) != 0u) {   /* 0x0F4962-0x0F4966 */
        const uint32_t command = a5 - 0x72C0u;

        r->a[1] = dpram;                      /* 0x0F4968 */
        r->d[1] = set_word(r->d[1], rd16(m, dpram + 0x480u) >> 1); /* 0x0F496E-0x0F4972 */
        wr16(m, command, 0x068Cu);             /* 0x0F4974-0x0F4978 */
        wr8(m, command + 2u, rd8(m, channel_address)); /* 0x0F497C */
        wr8(m, command + 3u, rd8(m, r->a[7] + 0x1Bu)); /* 0x0F497E */
        wr8(m, command + 4u, 4u);              /* 0x0F4982 */
        wr8(m, command + 5u, rd8(m, r->a[7] + 0x1Du)); /* 0x0F4986 */
        r->a[2] = command + 6u;
        push_long(m, r, 0x000F498Eu);          /* 0x0F498A bsr.w */
        if (Bb_0F4238(m, r) < 0)
            return -1;
        wr16(m, dpram + 0x480u, (uint16_t)(r->d[1] << 1)); /* 0x0F498E-0x0F4990 */
    }
    r->d[0] = saved_d0;                        /* 0x0F4994 movem.l (a7)+ */
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;
    r->a[1] = saved_a1;
    r->a[2] = saved_a2;
    r->a[7] = sp + 4u;                         /* 0x0F4998 rts */
    return 0;
}

int Bb_0EA872(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint16_t sound = rd16(m, a5 - 0x7E82u);

    r->d[0] = set_word(r->d[0], sound);         /* 0x0EA872 */
    r->a[0] = rd32(m, a5 - 0x7348u);           /* 0x0EA876 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)sound * 4)); /* 0x0EA87A */
    if ((int8_t)rd8(m, r->a[0]) < 2) {         /* 0x0EA87E-0x0EA882 */
        r->d[0] = 7u;                         /* 0x0EA884 */
        do {
            const uint16_t channel = (uint16_t)(r->d[0] + 1u);

            r->d[6] = set_word(r->d[6], channel); /* 0x0EA886-0x0EA888 */
            push_word(m, r, rd16(m, a5 - 0x7E80u + 2u * channel)); /* 0x0EA88A */
            push_word(m, r, channel);          /* 0x0EA890 */
            push_word(m, r, rd16(m, a5 - 0x7E82u)); /* 0x0EA892 */
            push_long(m, r, 0x000EA89Cu);      /* 0x0EA896 jsr */
            if (queue_channel_level(m, r) < 0)
                return -1;
            r->a[7] += 6u;                     /* 0x0EA89C */
            r->d[6] = set_word(r->d[6], 0xFFFFu); /* 0x0EA89E-0x0EA8A4 delay loop */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x0EA8A8 dbra */
        } while ((uint16_t)r->d[0] != 0xFFFFu);
    }
    r->a[7] += 4u;                             /* 0x0EA8AC rts */
    return 0;
}
