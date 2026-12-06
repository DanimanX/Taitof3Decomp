#include "bb_auto.h"

/* Fixed: the inlined 0x2160 map-cell call now writes its stack args,
 * return address and movem.l {D0,A0} save. */

/* ROM 0x002160: read a cell from the 36-column collision map.
 * Fixed: pushes the jsr argument words and the movem.l {D0,A0} stack save. */
static uint16_t map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a0 = r->a[0];
    push_long(m, r, saved_a0);                       /* 0x002160 movem.l {D0,A0},-(a7) */
    push_long(m, r, saved_d0);
    uint32_t a0 = rd32(m, sp + 4u);                  /* 0x002164 movea.l 0xC(a7),a0 */
    uint16_t index = (uint16_t)((uint32_t)rd16(m, sp + 0xAu) * 0x24u + rd16(m, sp + 0xCu)); /* 0x002168-0x002170 */
    uint16_t tile = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)index); /* 0x002174 */
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(tile & 0xFFu); /* 0x002178 andi.w #0xFF,d0 */
    wr16(m, sp + 8u, (uint16_t)(tile & 0xFFu));      /* 0x00217C move.w d0,0x10(a7) */
    r->d[0] = saved_d0;                              /* 0x002180 movem.l (a7)+,{D0,A0} */
    r->a[0] = saved_a0;
    r->a[7] += 8u;
    r->a[7] += 4u;                                   /* 0x002184 rts */
    return tile;
}

/* ROM 0x0D9B30: turn at a wall or schedule a hop when the floor test permits. */
static int h_0D9B30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t direction = rd8(m, a6 + 0x66u);          /* 0x0D9B30-0x0D9B34 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {   /* 0x0D9B38-0x0D9B3E, 0x0D9B9A-0x0D9BA0 */
        wr8(m, a6 + 0x66u, direction ^ 1u);          /* 0x0D9B40, 0x0D9BA2 */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9B46, 0x0D9BA8 */
    } else {
        uint8_t delay = rd8(m, a6 + 0x6Bu);           /* 0x0D9B4C-0x0D9B50, 0x0D9BAE-0x0D9BB2 */
        if (delay != 0u) {
            wr8(m, a6 + 0x6Bu, (uint8_t)(delay - 1u)); /* 0x0D9BFA */
        } else {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);   /* 0x0D9B54-0x0D9B5C, 0x0D9BB4-0x0D9BBC */
            uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D9B5E-0x0D9B66, 0x0D9BBE-0x0D9BC6 */
            push_word(m, r, col);                    /* 0x0D9B5C, 0x0D9BBC move.w dN,-(a7) */
            push_word(m, r, row);                    /* 0x0D9B66, 0x0D9BC6 move.w dN,-(a7) */
            push_word(m, r, 0u);                     /* 0x0D9B68, 0x0D9BC8 move.w #0,-(a7) */
            push_long(m, r, r->a[5] - 0xAD8u);       /* 0x0D9B6C, 0x0D9BCC pea -0xAD8(a5) */
            push_long(m, r, 0x0D9C6Cu);                  /* 0x0D9B70, 0x0D9BD0 jsr 0x2160 */
            uint16_t tile = map_cell(m, r);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 4u); /* 0x0D9C6Cu move.w 4(a7),d0 */
            r->a[7] += 0xAu;                         /* 0x0D9B7A, 0x0D9BDA lea 0xA(a7),a7 */
            if (tile != 0u || (rd8(m, a6 + 2u) & 2u) == 0u) { /* 0x0D9B7E-0x0D9B8A, 0x0D9BDE-0x0D9BEA */
                wr8(m, a6 + 0x6Cu, 1u);              /* 0x0D9B8C, 0x0D9BEC */
                wr8(m, a6 + 0x6Bu, 0xAu);            /* 0x0D9B92, 0x0D9BF2 */
            }
        }
    }
    r->a[7] += 4u;                                   /* 0x0D9B4A-0x0D9BFE: branch RTS */
    return 0;
}

/* ROM 0x0D9B28: select the floor or overhead collision behavior. */
int Bb_0D9B28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x67u) == 0u)                    /* 0x0D9B28-0x0D9B2C */
        return h_0D9B30(m, r);                       /* 0x0D9B30 fallthrough */

    uint16_t y = rd16(m, a6 + 0xAu);
    if (rd8(m, a6 + 0x64u) == 1u) {                  /* 0x0D9C00-0x0D9C06 */
        uint16_t previous_y = rd16(m, a6 + 0x62u);   /* 0x0D9C08 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | previous_y;
        if ((int16_t)previous_y <= (int16_t)y) {     /* 0x0D9C0C-0x0D9C10 */
            wr8(m, a6 + 0x64u, 2u);                  /* 0x0D9C12 */
            r->a[7] += 4u;                           /* 0x0D9C18 */
            return 0;
        }
        wr8(m, a6 + 0x64u, 0u);                      /* 0x0D9C1A */
    }
    uint8_t direction = rd8(m, a6 + 0x66u);          /* 0x0D9C1E-0x0D9C22 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {   /* 0x0D9C24-0x0D9C2A, 0x0D9C80-0x0D9C86 */
        uint32_t x = rd32(m, a6 + 6u);
        wr32(m, a6 + 6u, direction ? x + r->d[5] : x - r->d[5]); /* 0x0D9C2C, 0x0D9C88 */
        wr8(m, a6 + 0x66u, direction ^ 1u);          /* 0x0D9C30, 0x0D9C8C */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9C36, 0x0D9C92 */
    } else if ((int16_t)y > 0x38) {                  /* 0x0D9C3C-0x0D9C42, 0x0D9C98-0x0D9C9E */
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0D9C44-0x0D9C4A, 0x0D9CA0-0x0D9CA6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | col;
        uint16_t step = 4u;                          /* 0x0D9C4C, 0x0D9CA8 */
        do {
            uint16_t row = (uint16_t)((y >> 3) - step - 2u); /* 0x0D9C50-0x0D9C5C, 0x0D9CAC-0x0D9CB8 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | row;
            push_word(m, r, col);                    /* 0x0D9C50, 0x0D9CAC move.w d1,-(a7) */
            push_word(m, r, row);                    /* 0x0D9C5C, 0x0D9CB8 move.w d0,-(a7) */
            push_word(m, r, 0u);                     /* 0x0D9C5E, 0x0D9CBA move.w #0,-(a7) */
            push_long(m, r, r->a[5] - 0xAD8u);       /* 0x0D9C62, 0x0D9CBE pea -0xAD8(a5) */
            push_long(m, r, direction ? 0x0D9CC8u : 0x0D9C6Cu); /* 0x0D9C66, 0x0D9CC2 jsr 0x2160 */
            uint16_t tile = map_cell(m, r);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 4u); /* 0x0D9C6C, 0x0D9CC8 move.w 4(a7),d0 */
            r->a[7] += 0xAu;                         /* 0x0D9C70 lea 0xA(a7),a7 */
            if (tile == 0u) {                        /* 0x0D9C74-0x0D9C76, 0x0D9CD0-0x0D9CD2 */
                wr8(m, a6 + 0x64u, 1u);              /* 0x0D9CDA */
                break;
            }
        } while (step-- != 0u);                      /* 0x0D9C7A, 0x0D9CD4 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | step;
    }
    r->a[7] += 4u;                                   /* 0x0D9C3A, 0x0D9C7E, 0x0D9C96, 0x0D9CD8, 0x0D9CE0 */
    return 0;
}
