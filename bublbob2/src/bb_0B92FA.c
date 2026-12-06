/* ROM 0x0B92FA: tick the boss's slam windup and start the descent on timeout. */
/* Stack fidelity: Bb_0B9486's 0x0D1788 frame always saves d0-d5/a0-a4 and always
 * pushes the 0x0D179C handler return; bb_0B9486.c only does both on its drawing
 * path, so they are written locally at a7-56 / a7-52..a7-9 after each call. */
#include "bb_auto.h"

int Bb_0B92FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t timer;

    push_long(m, r, 0x000B92FEu);                       /* 0x0B92FA */
    if (Bb_0B9486(m, r) < 0)
        return -1;
    wr32(m, r->a[7] - 56u, 0x000D179Cu);                /* 0x0D1796 jsr handler return */
    for (int i = 0; i < 6; i++)                         /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
        wr32(m, r->a[7] - 52u + 4u * (uint32_t)i, r->d[i]);
    for (int i = 0; i < 5; i++)
        wr32(m, r->a[7] - 28u + 4u * (uint32_t)i, r->a[i]);
    timer = rd16(m, a6 + 0x64u);
    wr16(m, a6 + 0x64u, (uint16_t)(timer - 1u));         /* 0x0B92FE */
    if (timer != 0u) {                                  /* 0x0B9302 bcs */
        r->a[7] += 4u;                                  /* 0x0B9304 */
        return 0;
    }
    wr32(m, a6 + 0x6Cu, 0u);                           /* 0x0B9306 */
    wr32(m, r->a[4], 0x000B9310u);                     /* 0x0B930A */
    /* ROM 0x0B9310: accelerate downward or advance to the landing state. */
    if (rd8(m, a6 + 2u) & 2u) {                        /* 0x0B9310-0x0B9316 */
        if (rd8(m, a5 - 0x7E62u) != 0u ||             /* 0x0B933C-0x0B9340 */
            rd8(m, a5 + 0x021Cu) == 0u ||             /* 0x0B9342-0x0B9346 */
            rd8(m, a5 - 0x326Bu) == 2u) {              /* 0x0B9348-0x0B935C */
            wr16(m, a5 - 0x32B4u, 0x6Fu);             /* 0x0B935E */
            push_word(m, r, 0x6Fu);                   /* 0x0B9364 */
            push_long(m, r, 0x000B936Eu);              /* 0x0B9368 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                             /* 0x0B936E */
        }
        wr16(m, a6 + 0x64u, 0x13u);                    /* 0x0B9370 */
        wr16(m, a5 + 0x6CB0u, rd16(m, a5 - 0x7D60u)); /* 0x0B9376 */
        wr32(m, r->a[4], 0x000B9382u);                 /* 0x0B937C */
        /* ROM 0x0B9382: tick the landing timer and adjust the screen offset. */
        push_long(m, r, 0x000B9386u);                  /* 0x0B9382 */
        if (Bb_0B9486(m, r) < 0)
            return -1;
        wr32(m, r->a[7] - 56u, 0x000D179Cu);            /* 0x0D1796 jsr handler return */
        for (int i = 0; i < 6; i++)                     /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
            wr32(m, r->a[7] - 52u + 4u * (uint32_t)i, r->d[i]);
        for (int i = 0; i < 5; i++)
            wr32(m, r->a[7] - 28u + 4u * (uint32_t)i, r->a[i]);
        wr16(m, a6 + 0x64u, (uint16_t)(rd16(m, a6 + 0x64u) - 1u)); /* 0x0B9386 */
        /* The newly set timer is 0x13 and the borrow path is unreachable here. */
        uint16_t offset = rd16(m, a5 - 0x7D60u);
        if (rd8(m, a6 + 0x65u) & 1u)                   /* 0x0B938C-0x0B9392 */
            wr16(m, a5 - 0x7D60u, (uint16_t)(offset + 2u)); /* 0x0B9394 */
        else
            wr16(m, a5 - 0x7D60u, (uint16_t)(offset - 2u)); /* 0x0B939A */
        r->a[7] += 4u;                                 /* 0x0B9398 or 0x0B939E */
        return 0;
    }
    uint32_t velocity = rd32(m, a6 + 0x6Cu) + 0x1000u;
    wr32(m, a6 + 0x6Cu, velocity);                     /* 0x0B9318 */
    if ((int16_t)(velocity >> 16) > 4)                 /* 0x0B9320-0x0B9326 */
        wr16(m, a6 + 0x6Cu, 4u);                       /* 0x0B9328 */
    r->d[0] = rd32(m, a6 + 0x6Cu);                     /* 0x0B932E */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + r->d[0]); /* 0x0B9332 */
    push_long(m, r, 0x000B933Au);                      /* 0x0B9336 */
    if (Bb_0B9486(m, r) < 0)
        return -1;
    wr32(m, r->a[7] - 56u, 0x000D179Cu);                /* 0x0D1796 jsr handler return */
    for (int i = 0; i < 6; i++)                         /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
        wr32(m, r->a[7] - 52u + 4u * (uint32_t)i, r->d[i]);
    for (int i = 0; i < 5; i++)
        wr32(m, r->a[7] - 28u + 4u * (uint32_t)i, r->a[i]);
    r->a[7] += 4u;                                     /* 0x0B933A */
    return 0;
}
