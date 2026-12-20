/* ROM 0x054928: task that runs the curtain transition, then raises A5+0x6316 bit 7 every 61 frames. */
#include "kk_auto.h"

/* 0x05C3F8 / 0x05C360 (no capture reaches it yet, not counted): curtain animation
 * for the ROM region; returns non-zero once it has finished. */
static int update_curtain(const f3mem_t *m, f3regs_t *r)
{
    /* 0x05C3F8, 0x05C400 */
    const int japanese = rd16(m, 0x1FFFFEu) == 1u;
    const uint32_t curtain = r->a[5] + 0x672Au;
    const unsigned address_regs = japanese ? 4u : 3u;
    const unsigned last_row = japanese ? 10u : 5u;
    const unsigned columns = japanese ? 20u : 40u;
    const unsigned column_step = japanese ? 4u : 2u;
    const uint16_t draw_frame = japanese ? 2u : 4u;
    uint32_t tilemap = 0x61C442u;

    /* 0x05C360 / 0x05C404 */
    for (unsigned i = address_regs; i > 0; --i)
        push_long(m, r, r->a[i - 1]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    /* 0x05C364, 0x05C366, 0x05C36A / 0x05C408, 0x05C40A, 0x05C40E */
    if ((int16_t)r->d[0] < 0) {
        /* 0x05C374..0x05C384 / 0x05C418..0x05C428 */
        wr16(m, curtain, 0u);
        wr32(m, curtain + 4u, japanese ? 0x05C66Bu : 0x05C67Fu);
    }
    if (japanese) {
        /* 0x05C42C, 0x05C430, 0x05C432, 0x05C434 */
        uint16_t offset = (r->d[0] & 0xFFu) * 4u;
        r->d[0] = set_word(r->d[0], offset);
        tilemap = rd32(m, 0x05C3E8u + offset) + 1u;
    }
    /* 0x05C388, 0x05C38C, 0x05C38E / 0x05C438, 0x05C43C, 0x05C43E */
    int negative = (int32_t)rd32(m, curtain) < 0;
    if (!negative) {
        /* 0x05C390, 0x05C392, 0x05C396 / 0x05C440, 0x05C442, 0x05C446 */
        uint16_t frame = rd16(m, curtain);
        if (frame == draw_frame) {
            /* 0x05C39A..0x05C3BC / 0x05C44A..0x05C46A */
            uint32_t pattern = rd32(m, curtain + 4u);
            for (unsigned row = 0; row <= last_row; ++row) {
                const uint32_t first = tilemap - row * 0x80u;
                for (unsigned col = 0; col < columns; ++col)
                    wr8(m, first - col * column_step, rd8(m, pattern));
            }
            /* 0x05C3C0..0x05C3C8 / 0x05C46E..0x05C476 */
            frame = 0;
            negative = rd8(m, ++pattern) == 0;
            if (!negative) {
                /* 0x05C3CC / 0x05C47A */
                wr32(m, curtain + 4u, pattern);
            }
        }
        if (negative) {
            /* 0x05C3DA..0x05C3E4 / 0x05C488..0x05C492 */
            wr32(m, curtain, 0xFFFFFFFFu);
            r->d[0] = set_word(r->d[0], 0xFFFFu);
        } else {
            /* 0x05C3D0..0x05C3D6 / 0x05C47E..0x05C484 */
            wr16(m, curtain, frame + 1u);
            r->d[0] = set_word(r->d[0], 0u);
        }
    }

    /* 0x05C36E, 0x05C372 / 0x05C412, 0x05C416 */
    r->a[7] += (address_regs + 3u) * 4u;
    return negative;
}

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_054928(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x054928u: goto L_054928;
    case 0x054948u: goto L_054948;
    case 0x054974u: goto L_054974;
    case 0x05499Cu: goto L_05499C;
    default: return -1;
    }

L_054928:
    push_long(m, r, 0x05492Cu);                                 /* 0x054928 */
    r->pc = 0x0559F8u;                                          /* callee is itself segmented */
    if (Kk_0559F8(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                           /* it yields inside */
    /* From here to the 0x054990 loop: no capture reaches it yet. */
    if (rd16(m, a5 + 0x13A6u) != 0x000Du)                       /* 0x05492C, 0x054932 */
        goto L_054990;
    r->d[0] = set_word(r->d[0], 0xFF03u);                       /* 0x054936 */
    push_long(m, r, 0x054940u);                                 /* 0x05493A */
    update_curtain(m, r);
    return yield_frame(m, r, 1u, 0x054948u);                    /* 0x054940, 0x054944 */

L_054948:
    r->a[7] += 2u;                                              /* 0x054948 */
    r->d[0] = set_word(r->d[0], 3u);                            /* 0x05494A */
    push_long(m, r, 0x054954u);                                 /* 0x05494E */
    if (!update_curtain(m, r))                                  /* 0x054954, 0x054956 */
        return yield_frame(m, r, 1u, 0x054948u);
    push_long(m, r, 0x054960u);                                 /* 0x05495A */
    if (Kk_05539E(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EB4u, rd32(m, a5 - 0x7EE4u));               /* 0x054960 */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EECu));               /* 0x054966 */
    return yield_frame(m, r, 0x000Au, 0x054974u);               /* 0x05496C, 0x054970 */

L_054974:
    r->a[7] += 2u;                                              /* 0x054974 */
    push_long(m, r, 0x05497Cu);                                 /* 0x054976 */
    if (Kk_05FD52(m, r) < 0) return -1;
    push_long(m, r, 0x054982u);                                 /* 0x05497C */
    if (Kk_055C0A(m, r) < 0) return -1;
    push_long(m, r, 0x054988u);                                 /* 0x054982 */
    if (Kk_05C738(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, 0u);                                  /* 0x054988 */
    wr32(m, a5 - 0x7EECu, 0u);                                  /* 0x05498C */
L_054990:
    r->d[5] = set_word(r->d[5], 0x003Cu);                       /* 0x054990 */
    return yield_frame(m, r, 1u, 0x05499Cu);                    /* 0x054994, 0x054998 */

L_05499C:
    r->a[7] += 2u;                                              /* 0x05499C */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));      /* 0x05499E */
    if ((uint16_t)r->d[5] != 0xFFFFu)
        return yield_frame(m, r, 1u, 0x05499Cu);
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x80u)); /* 0x0549A2 */
    goto L_054990;                                              /* 0x0549A8 */
}
