/* ROM 0x0DE02A: initialize a child enemy 40 pixels above its parent. */
#include "bb_auto.h"

/* ROM 0x0C95AA: cycle the two timer tables into enemy offsets 0x7A and 0x78. */
static void select_timers(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned i = 0; i < 2u; ++i) {
        uint32_t counter = r->a[5] + 0x6EC8u + i;
        uint32_t table = 0x0C94F4u + 0x2Au * i;
        uint8_t index = rd8(m, counter);
        if ((int8_t)index > 0x14)                     /* 0x0C95AE-0x0C95C6 */
            index = 0u;
        uint16_t timer = rd16(m, table + index * 2u); /* 0x0C95CA-0x0C95CE, 0x0C95E4-0x0C95E8 */
        if (timer & 0x80u) {                          /* 0x0C95D4-0x0C95DC, 0x0C95EE-0x0C95F6 */
            index = 0u;
            timer = rd16(m, table);
        }
        wr16(m, r->a[6] + 0x7Au - 2u * i, timer);   /* 0x0C95E0, 0x0C95FA */
        wr8(m, counter, index + 1u);                 /* 0x0C95FE, 0x0C9602 */
    }
    r->a[7] += 4u;                                    /* 0x0C95AA, 0x0C9606: balanced movem; 0x0C960A: rts */
}

/* ROM 0x0DBEFC: initialize the child using its spawn index and set mode 4. */
static int init_child(const f3mem_t *m, f3regs_t *r)
{
    uint32_t child = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], a0 = r->a[0];
    push_movem(m, r, 0x0101u);                    /* 0x0DBEFC */
    wr16(m, child + 4u, 0x14u);                   /* 0x0DBF00 */
    wr16(m, child + 0x10u, 0u);                   /* 0x0DBF06 */
    wr8(m, child + 0xEu, 0xD0u);                  /* 0x0DBF12 */
    wr16(m, child + 0x18u, 0x1C17u);              /* 0x0DBF18 */
    wr16(m, child + 0x16u, 6u);                   /* 0x0DBF1E */
    uint16_t sequence = rd16(m, a5 + 0x6E7Au);    /* 0x0DBF24 */
    wr16(m, child + 0x12u, 0x80u + (sequence & 0x3Fu)); /* 0x0DBF0C, 0x0DBF28-0x0DBF2C */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);         /* 0x0DBF30 */
    wr8(m, child + 3u, rd8(m, child + 3u) | 0x80u);  /* 0x0DBF34 */
    wr32(m, child + 0x66u, 0u);                   /* 0x0DBF3A */
    wr32(m, child + 0x6Au, 0u);                   /* 0x0DBF3E */
    wr16(m, child + 0x60u, 8u);                   /* 0x0DBF42 */
    r->d[0] = rd8(m, child + 0x72u);              /* 0x0DBF48-0x0DBF4A */
    uint32_t table = 0x0DC3D0u + r->d[0] * 2u;
    wr8(m, child + 0x64u, rd8(m, table));         /* 0x0DBF4E-0x0DBF56 */
    wr8(m, child + 0x65u, rd8(m, table + 1u));    /* 0x0DBF58-0x0DBF60 */
    wr8(m, a5 + 0x6E97u, rd8(m, a5 + 0x6E97u) + 1u); /* 0x0DBF62 */
    push_long(m, r, 0x0DBF6Cu);                   /* 0x0DBF66 */
    select_timers(m, r);
    push_long(m, r, child);                      /* 0x0DBF6C */
    push_word(m, r, 4u);                          /* 0x0DBF6E */
    push_long(m, r, 0x0DBF78u);                   /* 0x0DBF72 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                            /* 0x0DBF78-0x0DBF80 */
    return 0;
}

int Bb_0DE02A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t child = r->a[0], parent = r->a[6], sp = r->a[7];
    uint32_t d0 = r->d[0];
    push_movem(m, r, 0x0101u);                    /* 0x0DE02A */
    wr32(m, child + 0x6Eu, parent);               /* 0x0DE02E */
    wr32(m, child, 0u);                           /* 0x0DE032 */
    wr8(m, child, 0x8Cu);                         /* 0x0DE038 */
    wr16(m, child + 4u, 0x14u);                   /* 0x0DE03C */
    wr16(m, child + 0x10u, 0u);                   /* 0x0DE042 */
    wr8(m, child + 0xEu, 0u);                     /* 0x0DE048 */
    wr16(m, child + 0x12u, 0x100u);               /* 0x0DE04E */
    wr32(m, child + 6u, rd32(m, parent + 6u));    /* 0x0DE054 */
    wr32(m, child + 0x1Au, rd32(m, parent + 6u)); /* 0x0DE05A */
    wr32(m, child + 0xAu, rd32(m, parent + 0xAu)); /* 0x0DE060 */
    wr32(m, child + 0xAu, rd32(m, child + 0xAu) - 0x280000u); /* 0x0DE066 */
    wr32(m, child + 0x1Eu, rd32(m, parent + 0xAu)); /* 0x0DE06E */
    wr16(m, child + 0x5Au, rd16(m, parent + 0xAu)); /* 0x0DE074 */
    wr32(m, child + 0x22u, 0x0DBC7Cu);            /* 0x0DE07A */
    r->a[2] = 0x0DBC64u;                          /* 0x0DE082 */
    r->a[3] = rd32(m, r->a[2]);                   /* 0x0DE088 */
    r->a[2] += 4u;
    wr32(m, child + 0x32u, r->a[2]);              /* 0x0DE08A */
    push_movem(m, r, 0x4100u);                    /* 0x0DE08E */
    r->a[6] = child;                              /* 0x0DE092 */
    push_long(m, r, 0x0DE096u);                   /* 0x0DE094 */
    if (r->a[3] != 0x0DBEFCu || init_child(m, r) < 0)
        return -1;
    r->a[0] = child;                              /* 0x0DE096 */
    r->a[6] = parent;
    r->a[7] += 8u;
    wr16(m, child + 0x54u, rd16(m, child + 0x3Eu)); /* 0x0DE09A */
    wr16(m, child + 0x58u, 0u);                   /* 0x0DE0A0 */
    wr32(m, child + 0x40u, 0u);                   /* 0x0DE0A6 */
    r->d[0] = d0;                                 /* 0x0DE0AE */
    r->a[7] = sp + 4u;                            /* 0x0DE0B2 */
    return 0;
}
