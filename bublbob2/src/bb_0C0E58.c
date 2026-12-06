/* ROM 0x0C0E58: scan the nearby block-map row and choose the next state */
/* Fixed: added the movem.l d0-d5/a0-a1 frame and the 0x2160 push/movem call frames. */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ROM 0x002160: read one cell from the 36-column block map. Entry A7 points
 * at the jsr return address; the routine saves d0/a0 with movem.l, takes the
 * row/col/map-base arguments the caller pushed above that, and stores the
 * cell back over the pushed zero word. */
static uint8_t map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t row, col, index;
    uint8_t cell;
    uint32_t a0;

    wr32(m, sp - 8u, r->d[0]);                       /* 0x002160 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, r->a[0]);
    r->a[7] = sp - 8u;
    a0 = rd32(m, r->a[7] + 0x0Cu);                   /* 0x002164 movea.l $c(a7),a0 */
    row = rd16(m, r->a[7] + 0x12u);                  /* 0x002168 move.w $12(a7),d0 */
    col = rd16(m, r->a[7] + 0x14u);                  /* 0x002170 add.w $14(a7),d0 */
    /* 0x00216C-0x002174: word index, sign-extended for the byte load. */
    index = (uint16_t)(row * 36u + col);
    cell = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)index);
    wr16(m, r->a[7] + 0x10u, (uint16_t)cell);        /* 0x00217C move.w d0,$10(a7) */
    r->d[0] = rd32(m, r->a[7]);                      /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                               /* 0x002184 rts */
    return cell;
}

int Bb_0C0E58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t sp = r->a[7];
    /* 0x0C0E58 movem.l d0-d5/a0-a1,-(a7) */
    wr32(m, sp - 32u, r->d[0]); wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]); wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]); wr32(m, sp - 12u, r->d[5]);
    wr32(m, sp - 8u, r->a[0]);  wr32(m, sp - 4u, r->a[1]);
    r->a[7] = sp - 32u;
    if (rd8(m, enemy + 0x68u) & 2u) {                  /* 0x0C0E5C-0x0C0E62 */
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) & ~2u); /* 0x0C0E66 */
        uint16_t col = (rd16(m, enemy + 6u) >> 3) - 2u;    /* 0x0C0E6E-0x0C0E74 */
        uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - 1u;  /* 0x0C0E78-0x0C0E7E */
        uint16_t count = 0;                            /* 0x0C0E6C */
        uint16_t scan = col;
        do {                                          /* 0x0C0E76-0x0C0E98 */
            uint8_t cell;
            r->d[1] = low_word(r->d[1], scan);        /* 0x0C0E6E-0x0C0E74 */
            r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[1]); /* 0x0C0E76 move.w d1,-(a7) */
            r->d[0] = low_word(r->d[0], row);         /* 0x0C0E78-0x0C0E7E */
            r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0C0E80 move.w d0,-(a7) */
            r->a[7] -= 2u; wr16(m, r->a[7], 0u);      /* 0x0C0E82 move.w #$0,-(a7) */
            r->a[7] -= 4u; wr32(m, r->a[7], r->a[5] - 0xAD8u); /* 0x0C0E86 pea.l -$ad8(a5) */
            push_long(m, r, 0x000C0E90u);             /* 0x0C0E8A jsr $2160 */
            cell = map_cell(m, r);
            r->d[0] = low_word(r->d[0], cell);        /* 0x0C0E90 move.w $4(a7),d0 */
            r->a[7] += 0x0Au;                         /* 0x0C0E94 lea $a(a7),a7 */
            if (cell)
                break;
            ++scan;
            ++count;                                  /* 0x0C0E9C-0x0C0EA6 */
        } while ((int16_t)scan <= 0x24);
        scan = col;                                   /* 0x0C0EA8-0x0C0EAE */
        do {                                          /* 0x0C0EB0-0x0C0ED2 */
            uint8_t cell;
            r->d[1] = low_word(r->d[1], scan);        /* 0x0C0EA8-0x0C0EAE */
            r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[1]); /* 0x0C0EB0 move.w d1,-(a7) */
            r->d[0] = low_word(r->d[0], row);         /* 0x0C0EB2-0x0C0EB8 */
            r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0C0EBA move.w d0,-(a7) */
            r->a[7] -= 2u; wr16(m, r->a[7], 0u);      /* 0x0C0EBC move.w #$0,-(a7) */
            r->a[7] -= 4u; wr32(m, r->a[7], r->a[5] - 0xAD8u); /* 0x0C0EC0 pea.l -$ad8(a5) */
            push_long(m, r, 0x000C0ECAu);             /* 0x0C0EC4 jsr $2160 */
            cell = map_cell(m, r);
            r->d[0] = low_word(r->d[0], cell);        /* 0x0C0ECA move.w $4(a7),d0 */
            r->a[7] += 0x0Au;                         /* 0x0C0ECE lea $a(a7),a7 */
            if (cell)
                break;
            --scan;
            ++count;                                  /* 0x0C0ED6-0x0C0EDE */
        } while ((int16_t)scan >= 0);
        if ((int16_t)count < 5)                       /* 0x0C0EE0-0x0C0EE6 */
            wr8(m, enemy + 0x61u, 1);
    }
    r->d[0] = rd32(m, r->a[7]);                       /* 0x0C0EEC movem.l (a7)+,d0-d5/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                /* 0x0C0EF0 rts */
    return 0;
}
