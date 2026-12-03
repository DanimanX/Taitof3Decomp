/* ROM 0x0A5D74: select and load the region-specific overlay. */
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

/* ROM 0x0A5E4E: write the alternate overlay text and load its object records. */
static int show_alternate_overlay(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x7FFFu);                      /* 0x0A5E4E */
    push_long(m, r, 0x000A60AEu);                 /* 0x0A5E52 */
    push_long(m, r, 0x000A5E5Cu);                 /* 0x0A5E56 */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A5E5C */

    /* 0x0A5E60 movem.l (a7)+,d0-d7/a0-a6 */
    for (unsigned i = 0; i < 8; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
    for (unsigned i = 0; i < 7; ++i, r->a[7] += 4u)
        r->a[i] = rd32(m, r->a[7]);

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5E64 */
    r->a[1] = 0x000A6848u;                         /* 0x0A5E68-0x0A5E6C */
    push_long(m, r, 0x000A5E72u);                 /* 0x0A5E6E */
    load_records(m, r);
    r->a[7] += 4u;                                 /* 0x0A5E72 */
    return 0;
}

int Bb_0A5D74(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x000FFFFEu) != 1u)                  /* 0x0A5D74-0x0A5D7C */
        return show_alternate_overlay(m, r);

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5D80 */
    r->a[1] = 0x000A672Eu;                         /* 0x0A5D84-0x0A5D88 */
    push_long(m, r, 0x000A5D8Eu);                 /* 0x0A5D8A */
    load_records(m, r);
    r->a[7] += 4u;                                 /* 0x0A5D8E */
    return 0;
}
