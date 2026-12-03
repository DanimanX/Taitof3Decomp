/* ROM 0x0A5E8C: step the ending sprite-slot timer and load the next sprite table entry when it expires. */
#include "bb_auto.h"

/* ROM 0x0A5ED0: populate 0x20-byte sprite-slot records from A1 until 0xFFFF. */
static void load_ending_slots(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2], a3;
    uint16_t d0;

    for (;;) {
        wr8(m, a2, 0x84u);                         /* 0x0A5ED0 */
        wr16(m, a2 + 4u, rd16(m, a1));             /* 0x0A5ED4 */
        a1 += 2u;
        wr16(m, a2 + 6u, rd16(m, a1));             /* 0x0A5ED8 */
        a1 += 2u;
        wr16(m, a2 + 0xAu, rd16(m, a1));           /* 0x0A5EDC */
        a1 += 2u;
        a3 = 0x0040E990u;                          /* 0x0A5EE0 */
        d0 = rd16(m, a1);                          /* 0x0A5EE6 */
        a1 += 2u;
        wr8(m, a2 + 0xEu, rd8(m, a3 + (uint32_t)(int32_t)(int16_t)d0)); /* 0x0A5EE8 */
        if (rd16(m, a1) == 0xFFFFu)                /* 0x0A5EEE-0x0A5EF2 */
            break;
        a2 += 0x20u;                               /* 0x0A5EF4 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                 /* 0x0A5EFA rts */
}

int Bb_0A5E8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1, a4;
    uint8_t timer = rd8(m, a5 + 0x699Au);
    uint16_t idx;

    if (timer == 0xFFu) {                          /* 0x0A5E8C-0x0A5E92 (0xFF check; no capture reaches it yet, not counted) */
        r->a[7] += 4u;                             /* 0x0A5ECE */
        return 0;
    }
    if (timer != 0u) {                             /* 0x0A5E94-0x0A5E9A */
        wr8(m, a5 + 0x699Au, (uint8_t)(timer - 1u)); /* 0x0A5E9C */
        r->a[7] += 4u;                             /* 0x0A5EA0 */
        return 0;
    }
    idx = rd16(m, a5 + 0x69A0u);                   /* 0x0A5EA8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    a1 = rd32(m, 0x000A6178u + (uint32_t)(int32_t)(int16_t)idx); /* 0x0A5EA2-0x0A5EAC */
    r->a[1] = a1;
    r->a[2] = a5 - 0x6B78u;                        /* 0x0A5EB0 */
    push_long(m, r, 0x000A5EB8u);                  /* 0x0A5EB4 bsr.w $a5ed0 */
    load_ending_slots(m, r);
    wr16(m, a5 + 0x69A0u, (uint16_t)((rd16(m, a5 + 0x69A0u) + 4u) & 7u)); /* 0x0A5EB8-0x0A5EBC */
    a4 = rd32(m, a5 + 0x699Cu);                    /* 0x0A5EC2 */
    wr8(m, a5 + 0x699Au, rd8(m, a4++));            /* 0x0A5EC6 */
    wr32(m, a5 + 0x699Cu, a4);                     /* 0x0A5ECA */
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x0A5ECE rts */
    return 0;
}
