/* ROM 0x0CD502: count active players into A6+0x76 flags (bits 2/3) and update boss difficulty/timer state at A5+0x6EE8 and A5+0x6EF6. */
#include "bb_auto.h"

int Bb_0CD502(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0, a1, a2;
    uint16_t count = 0u;
    int16_t d0;
    uint32_t d1;
    uint8_t flags;

    flags = (uint8_t)(rd8(m, a6 + 0x76u) & ~0x0Cu); /* 0x0CD502-0x0CD508 */
    wr8(m, a6 + 0x76u, flags);
    a0 = a5 - 0x3280u;                         /* 0x0CD50E */
    for (d0 = 3; d0 >= 0; --d0) {              /* 0x0CD514-0x0CD520 */
        if (rd8(m, a0 + (uint32_t)d0) == 2u)
            count++;
    }
    d1 = (uint32_t)count;
    if (count == 1u) {                         /* 0x0CD524-0x0CD528 */
        flags |= 0x04u;                        /* 0x0CD52A */
        wr8(m, a6 + 0x76u, flags);
    } else if (count == 2u) {                  /* 0x0CD532-0x0CD536 */
        flags |= 0x08u;                        /* 0x0CD538 */
        wr8(m, a6 + 0x76u, flags);
    }
    if ((flags & 0x10u) == 0u) {               /* 0x0CD53E-0x0CD544 */
        wr16(m, a5 + 0x6EE8u, (uint16_t)(rd16(m, a5 + 0x6EE8u) + 1u)); /* 0x0CD546 */
    }
    if ((flags & 0x10u) == 0u) {               /* 0x0CD54A-0x0CD550 */
        r->a[0] = a0;
        r->d[0] = 0x0000FFFFu;
        r->d[1] = d1;
        r->a[7] += 4u;                         /* 0x0CD5FA rts */
        return 0;
    }

    flags &= ~0x20u;                           /* 0x0CD554 bclr #5,$76(a6) */
    wr8(m, a6 + 0x76u, flags);
    a0 = a5 + 0x24Au;                          /* 0x0CD55A */
    d1 = 0u;                                   /* 0x0CD55E */
    for (d0 = 3; d0 >= 0; --d0) {              /* 0x0CD560-0x0CD572 */
        if (rd8(m, a0 + (uint32_t)d0) == 1u) {
            flags |= 0x20u;                    /* 0x0CD56A */
            wr8(m, a6 + 0x76u, flags);
            break;
        }
    }
    wr8(m, a5 + 0x6EF6u, 0u);                  /* 0x0CD576 */
    if ((flags & 0x20u) != 0u)                 /* 0x0CD57A-0x0CD580 */
        wr8(m, a5 + 0x6EF6u, 4u);              /* 0x0CD582 */

    {
        uint16_t t = (uint16_t)(rd16(m, a5 + 0x6EE8u) >> 4); /* 0x0CD588-0x0CD58C */
        uint8_t diff;

        if ((int16_t)t >= 0x20)                /* 0x0CD58E-0x0CD592 blt */
            t = 0x1Fu;                         /* 0x0CD594 */
        d1 = 0x1Fu;                            /* 0x0CD598 */
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(0x1Fu - (uint8_t)t); /* 0x0CD59C sub.b d0,d1 */
        diff = (uint8_t)(rd8(m, a5 + 0x6EF6u) + (uint8_t)d1); /* 0x0CD59E */
        wr8(m, a5 + 0x6EF6u, diff);
        if ((int8_t)diff > 0x1F)               /* 0x0CD5A2-0x0CD5A8 ble */
            wr8(m, a5 + 0x6EF6u, 0x1Fu);       /* 0x0CD5AA */
    }

    a0 = a5 - 0x3280u;                         /* 0x0CD5B0 */
    a1 = a5 + 0x272u;                          /* 0x0CD5B4 */
    a2 = a5 + 0x6EEAu;                         /* 0x0CD5B8 */
    for (int i = 3; i >= 0; --i) {             /* 0x0CD5BC-0x0CD5DE */
        if (rd8(m, a0) == 2u) {                /* 0x0CD5BE-0x0CD5C2 */
            uint8_t prev = rd8(m, a2);         /* 0x0CD5C4 */
            uint8_t cur = rd8(m, a1);

            d1 = (d1 & 0xFFFFFF00u) | prev;
            if ((int8_t)prev > (int8_t)cur)    /* 0x0CD5C6-0x0CD5C8 cmp.b (a1),d1 ; ble */
                wr16(m, a5 + 0x6EE8u, (uint16_t)(rd16(m, a5 + 0x6EE8u) + 0x80u)); /* 0x0CD5CA */
            wr8(m, a2, cur);                   /* 0x0CD5D0 */
        }
        a0 += 1u;                              /* 0x0CD5D2 */
        a1 += 1u;                              /* 0x0CD5D6 */
        a2 += 1u;                              /* 0x0CD5DA */
    }
    if ((int16_t)rd16(m, a5 + 0x6EE8u) > 0x7000) /* 0x0CD5E2-0x0CD5E8 ble */
        wr16(m, a5 + 0x6EE8u, 0x7000u);        /* 0x0CD5EA */
    if ((int8_t)rd8(m, a5 + 0x6EF6u) < 0)      /* 0x0CD5F0-0x0CD5F4 bpl */
        wr8(m, a5 + 0x6EF6u, 0u);              /* 0x0CD5F6 */

    r->d[0] = 0x0000FFFFu;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                             /* 0x0CD5FA rts */
    return 0;
}
