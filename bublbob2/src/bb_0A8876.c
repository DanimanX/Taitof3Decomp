/* ROM 0x0A8876: enemy dash/charge behavior: roll RNG (Line-A 0xA014 ->
 * 0x0E9B1E) to enter dash mode (A6+0x62 bit 4), move horizontally at slow or
 * dash speed, handle wall-turn countdown A6+0x63, and clear dash state outside
 * vertical bounds [0x29..0xD8].
 * Fixed (Codewhale, stack check): the 0xA014 trap frame stores SR with the
 * interrupt mask raised to 7 (0x2700). */
#include "bb_auto.h"

int Bb_0A8876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((rd8(m, a6 + 0x62u) & 0x40u) == 0u) {           /* 0x0A8876-0x0A887C */
        uint32_t sv_a6 = a6;
        uint32_t sp0 = r->a[7];
        uint32_t frame_a6;
        uint8_t rnd;

        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x40u)); /* 0x0A887E */
        /* 0x0A8884 dc.w $a014 -> 0x0EA2BC Line-A handler -> Bb_0E9B1E */
        r->a[7] -= 8u;
        /* Line-A trap frame: the CPU pushes SR with S set and the interrupt
         * mask raised to 7, then the return PC and the vector word. */
        wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & 0x00FFu) | 0x2700u));
        wr32(m, r->a[7] + 2u, 0x000A8888u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, sv_a6);
        frame_a6 = r->a[7];
        r->a[6] = frame_a6;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->d[0] = 0x00000014u;
        push_long(m, r, 0x000EA2DAu);
        if (Bb_0E9B1E(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, frame_a6 - 8u);
        r->a[0] = rd32(m, frame_a6 - 4u);
        r->a[6] = rd32(m, frame_a6);
        r->a[7] = sp0;

        rnd = (uint8_t)(r->d[0] & 0x3Fu);               /* 0x0A8888 andi.b #$3f,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rnd;
        if ((int8_t)rnd >= 0x18) {                      /* 0x0A888C-0x0A8890 */
            r->a[7] += 4u;                              /* 0x0A898C rts */
            return 0;
        }
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x10u)); /* 0x0A8894 */
    }

    if ((rd8(m, a6 + 0x62u) & 0x10u) == 0u) {           /* 0x0A889A-0x0A88A0 */
        r->a[7] += 4u;                                  /* 0x0A898C rts */
        return 0;
    }

    if ((int16_t)rd16(m, a6 + 0x0Au) > 0x00D8 ||        /* 0x0A88A4-0x0A88AA */
        (int16_t)rd16(m, a6 + 0x0Au) <= 0x0028)         /* 0x0A88AE-0x0A88B4 */
        goto clear_b5;

    if (rd8(m, a6 + 0x03u) & 0x01u) {                   /* 0x0A88B8-0x0A88BE */
        if ((rd8(m, a6 + 0x01u) & 0x08u) == 0u)         /* 0x0A88C0-0x0A88C6 */
            goto move_left;
        if (rd8(m, a6 + 0x62u) & 0x20u)                 /* 0x0A88CA-0x0A88D0 */
            goto clear_all;
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x20u)); /* 0x0A88D4 */
        wr8(m, a6 + 0x63u, 5u);                         /* 0x0A88DA */
        goto move_right;                                /* 0x0A88E0 */
    } else {
        if ((rd8(m, a6 + 0x01u) & 0x04u) == 0u)         /* 0x0A88E2-0x0A88E8 */
            goto move_right;
        if (rd8(m, a6 + 0x62u) & 0x20u)                 /* 0x0A88EA-0x0A88F0 */
            goto clear_all;
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) | 0x20u)); /* 0x0A88F2 */
        wr8(m, a6 + 0x63u, 5u);                         /* 0x0A88F8 */
    }

move_left:
    if ((rd8(m, a6 + 0x62u) & 0x20u) == 0u) {           /* 0x0A88FE-0x0A8904 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) - 0x00006000u); /* 0x0A8906 */
        r->a[7] += 4u;                                  /* 0x0A890E rts */
        return 0;
    }
    if (rd8(m, a6 + 0x63u) == 0u) {                     /* 0x0A8910-0x0A8914 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) - 0x00034444u); /* 0x0A8916 */
        r->a[7] += 4u;                                  /* 0x0A891E rts */
        return 0;
    }
    goto tick_turn;

move_right:
    if ((rd8(m, a6 + 0x62u) & 0x20u) == 0u) {           /* 0x0A8920-0x0A8926 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + 0x00006000u); /* 0x0A8928 */
        r->a[7] += 4u;                                  /* 0x0A8930 rts */
        return 0;
    }
    if (rd8(m, a6 + 0x63u) == 0u) {                     /* 0x0A8932-0x0A8936 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + 0x00034444u); /* 0x0A8938 */
        r->a[7] += 4u;                                  /* 0x0A8940 rts */
        return 0;
    }

tick_turn:
    {
        uint8_t c = (uint8_t)(rd8(m, a6 + 0x63u) - 1u); /* 0x0A8942 */
        wr8(m, a6 + 0x63u, c);
        wr8(m, a6 + 0x0Fu, (uint8_t)(rd8(m, a6 + 0x0Fu) | 0x04u)); /* 0x0A8946 */
        if (c == 0u) {                                  /* 0x0A894C-0x0A8950 */
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8952 */
            wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) | 0x10u)); /* 0x0A8958 */
            wr16(m, a6 + 0x04u, 0x07EFu);               /* 0x0A895E */
        }
        r->a[7] += 4u;                                  /* 0x0A8964/0x0A898C rts */
        return 0;
    }

clear_all:
    wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x10u)); /* 0x0A8966 */
    wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x20u)); /* 0x0A896C */
    wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u)); /* 0x0A8972 */

clear_b5:
    if (rd8(m, a6 + 0x62u) & 0x20u) {                   /* 0x0A8978-0x0A897E */
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x20u)); /* 0x0A8980 */
        wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u)); /* 0x0A8986 */
    }
    r->a[7] += 4u;                                      /* 0x0A898C rts */
    return 0;
}
