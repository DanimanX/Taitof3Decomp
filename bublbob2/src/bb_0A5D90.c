/* ROM 0x0A5D90: write the overlay text and load its object records. */
#include "bb_auto.h"

/* ROM 0x0A5ED0: load word records from A1 into 0x20-byte slots at A2. */
static int load_records(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = r->a[1], dst = r->a[2];
    uint16_t attribute_index;

    r->a[3] = 0x0040E990u;                         /* 0x0A5EE0 */
    for (;;) {
        wr8(m, dst, 0x84u);                       /* 0x0A5ED0 */
        wr16(m, dst + 4u, rd16(m, src));           /* 0x0A5ED4 */
        wr16(m, dst + 6u, rd16(m, src + 2u));      /* 0x0A5ED8 */
        wr16(m, dst + 0xAu, rd16(m, src + 4u));    /* 0x0A5EDC */
        attribute_index = rd16(m, src + 6u);       /* 0x0A5EE6 */
        src += 8u;
        wr8(m, dst + 0xEu, rd8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)attribute_index)); /* 0x0A5EE8 */
        if (rd16(m, src) == 0xFFFFu)                /* 0x0A5EEE-0x0A5EF2 */
            break;
        dst += 0x20u;                              /* 0x0A5EF4-0x0A5EF8 */
    }
    r->d[0] = set_word(r->d[0], attribute_index);   /* 0x0A5EE6 */
    r->a[1] = src;                                 /* 0x0A5ED4-0x0A5EE6 */
    r->a[2] = dst;                                 /* 0x0A5EF4 */
    r->a[7] += 4u;                                 /* 0x0A5EFA */
    return 0;
}

int Bb_0A5D90(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x7FFFu);                      /* 0x0A5D90 */
    push_long(m, r, 0x000A5F28u);                 /* 0x0A5D94 */
    push_long(m, r, 0x000A5D9Eu);                 /* 0x0A5D98 */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A5D9E */

    /* 0x0A5DA2 movem.l (a7)+,d0-d7/a0-a6 */
    for (unsigned i = 0; i < 8; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
    for (unsigned i = 0; i < 7; ++i, r->a[7] += 4u)
        r->a[i] = rd32(m, r->a[7]);

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5DA6 */
    r->a[1] = 0x000A6280u;                         /* 0x0A5DAA-0x0A5DAE */
    push_long(m, r, 0x000A5DB4u);                 /* 0x0A5DB0 */
    load_records(m, r);
    r->a[7] += 4u;                                 /* 0x0A5DB4 */
    return 0;
}
