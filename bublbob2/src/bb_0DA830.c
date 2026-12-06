/* ROM 0x0DA830: initialize the enemy with its palette, movement counters and starting mode.
 * Fixed: the inlined 0x01BC70 helper now writes its 16-byte movem.l {D0,D1,D2,A0} save. */
#include "bb_auto.h"

/* ROM 0x01BC70: reuse a cached palette or report a full palette pool. */
static int palette_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];              /* 0x01BC70 */
    push_movem(m, r, 0x0107u);                        /* 0x01BC70 movem.l {D0,D1,D2,A0},-(a7) */
    uint16_t id = rd16(m, sp + 4u);                   /* 0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)id); /* 0x01BC78 */

    if (slot == 0u) {                                 /* 0x01BC7E */
        uint8_t used = rd8(m, a5 + 0x32Au);           /* 0x01BC80-0x01BC82 */

        if ((uint8_t)(used - 8u) & 0x80u)            /* 0x01BC86-0x01BC8A */
            return -1;                               /* 0x01BC8C-0x01BCC8: new palette requires Line-A 0xA01F */
    }
    wr16(m, sp + 4u, slot);                          /* 0x01BCCA / 0x01BCD0 */
    r->d[0] = rd32(m, r->a[7]);                      /* 0x01BCD6 movem.l (a7)+,{D0,D1,D2,A0} */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                    /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: take the next timer values from the two stage sequences. */
static void load_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], obj = r->a[6];             /* 0x0C95AA-0x0C95B0 */

    if ((int8_t)rd8(m, a5 + 0x6EC8u) > 0x14)         /* 0x0C95B2-0x0C95B8 */
        wr8(m, a5 + 0x6EC8u, 0u);                   /* 0x0C95BA */
    if ((int8_t)rd8(m, a5 + 0x6EC9u) > 0x14)         /* 0x0C95BE-0x0C95C4 */
        wr8(m, a5 + 0x6EC9u, 0u);                   /* 0x0C95C6 */

    uint16_t timer = rd16(m, 0x0C94F4u + 2u * rd8(m, a5 + 0x6EC8u)); /* 0x0C95CA-0x0C95CE */
    if (timer & 0x80u) {                              /* 0x0C95D4-0x0C95D6 */
        timer = rd16(m, 0x0C94F4u);                  /* 0x0C95D8 */
        wr8(m, a5 + 0x6EC8u, 0u);                   /* 0x0C95DC */
    }
    wr16(m, obj + 0x7Au, timer);                      /* 0x0C95E0 */
    uint16_t index = (uint16_t)((timer & 0xFF00u) | rd8(m, a5 + 0x6EC9u)); /* 0x0C95E4 */
    timer = rd16(m, 0x0C951Eu + (uint32_t)(int32_t)(int16_t)index * 2u); /* 0x0C95E8 */
    if (timer & 0x80u) {                              /* 0x0C95EE-0x0C95F0 */
        timer = rd16(m, 0x0C951Eu);                  /* 0x0C95F2 */
        wr8(m, a5 + 0x6EC9u, 0u);                   /* 0x0C95F6 */
    }
    wr16(m, obj + 0x78u, timer);                      /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, rd8(m, a5 + 0x6EC8u) + 1u); /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, rd8(m, a5 + 0x6EC9u) + 1u); /* 0x0C9602 */
    r->a[7] += 4u;                                    /* 0x0C9606-0x0C960A */
}

int Bb_0DA830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], obj = r->a[6], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    push_movem(m, r, 0x0003u);                        /* 0x0DA830 */
    push_long(m, r, 0x0DA932u);                       /* 0x0DA834 */
    push_word(m, r, 6u);                              /* 0x0DA838 */
    push_long(m, r, 0x0DA842u);                       /* 0x0DA83C */
    if (palette_slot(m, r) < 0)
        return -1;
    uint16_t palette = rd16(m, r->a[7]);             /* 0x0DA842 */
    r->d[0] = set_word(d0, palette);
    r->a[7] += 6u;                                    /* 0x0DA844 */
    if (palette == 0u) {                              /* 0x0DA848-0x0DA84A */
        wr32(m, obj, 0u);                             /* 0x0DA84E */
    } else {
        wr8(m, obj + 0xEu, palette);                 /* 0x0DA854 */
        wr8(m, obj + 0x5Eu, palette);                /* 0x0DA858 */
        wr16(m, obj + 4u, 0x14u);                    /* 0x0DA85C */
        wr16(m, obj + 0x10u, 0u);                    /* 0x0DA862 */
        wr16(m, obj + 0x12u, 0x100u);                /* 0x0DA868 */
        uint16_t phase = rd16(m, a5 + 0x6E7Au);       /* 0x0DA86E */
        r->d[0] = set_word(d0, phase & 0x3Fu);        /* 0x0DA872 */
        wr16(m, obj + 0x12u, 0x100u + (phase & 0x3Fu)); /* 0x0DA876 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(phase + 2u)); /* 0x0DA87A */
        wr8(m, obj + 0xEu, 0u);                      /* 0x0DA87E */
        wr16(m, obj + 0x18u, 0x7F81u);              /* 0x0DA884 */
        push_long(m, r, 0x0DA890u);                  /* 0x0DA88A */
        load_timers(m, r);
        wr16(m, obj + 0x76u, 0u);                    /* 0x0DA890 */
        wr8(m, a5 + 0x6F2Au, 0u);                   /* 0x0DA894 */
        for (unsigned offset = 0x60u; offset < 0x70u; offset += 2u)
            wr16(m, obj + offset, 0u);               /* 0x0DA898-0x0DA8CC */
        wr32(m, obj + 0x70u, 0u);                    /* 0x0DA8D0 */
        wr8(m, obj + 0x65u, 0x40u);                  /* 0x0DA8D4-0x0DA8E2 */
        wr8(m, obj + 0x68u, 0x10u);                  /* 0x0DA8E8-0x0DA8F2 */

        uint16_t base_timer = rd16(m, obj + 0x7Au);   /* 0x0DA8F6 */
        uint16_t timer = (uint16_t)(base_timer << 2); /* 0x0DA8FA */
        wr16(m, obj + 0x60u, timer);                 /* 0x0DA8FC */
        wr16(m, obj + 0x74u, base_timer);            /* 0x0DA900 */
        r->d[0] = set_word(d0, timer >> 3);           /* 0x0DA906 */
        wr16(m, obj + 0x76u, (uint16_t)r->d[0]);      /* 0x0DA908 */
        wr8(m, obj + 0x66u, (rd8(m, obj) >> 1) & 1u); /* 0x0DA90C-0x0DA916 */
        push_long(m, r, obj);                        /* 0x0DA91C */
        push_word(m, r, 1u);                         /* 0x0DA91E */
        push_long(m, r, 0x0DA928u);                  /* 0x0DA922 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0DA928 */
    }
    r->d[0] = d0; r->d[1] = d1;                       /* 0x0DA92C */
    r->a[7] = sp + 4u;                                /* 0x0DA930 */
    return 0;
}
