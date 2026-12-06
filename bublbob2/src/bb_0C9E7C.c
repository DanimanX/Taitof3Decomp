/* ROM 0x0C9E7C: main AI state for enemy A6: clear +2 bits 3-4; if +0x6B is
 * active run 0x0CA1E0/0x0CA256 only, else compare Y with target (0x0C9F04),
 * load speed D5 (0x0C9ED0), dispatch vertical state +0x71 (0x0C9F80/0x0C9F50/
 * 0x0C9F88), move horizontally (0x0C9EDE), check turn limit (0x0CA2D2), and
 * tail-call 0x0CA14C. Stack: 0x0F42E6's D0 (velocity) / D1 (Y+dx) save slots
 * are written as 0x0C7116 computes them. */
#include "bb_auto.h"

/* ROM 0x002160: return map[row * 36 + col] in the caller's stack word. */
static uint16_t h_002160(const f3mem_t *m, f3regs_t *r, uint16_t col,
                         uint16_t row, uint32_t ret)
{
    uint32_t sp = r->a[7];
    uint16_t off, cell;

    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0x0AD8u);
    push_long(m, r, ret);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[0]);
    off = (uint16_t)(row * 36u + col);
    cell = rd8(m, (r->a[5] - 0x0AD8u) + (uint32_t)(int32_t)(int16_t)off);
    wr16(m, r->a[7] + 0x10u, cell);
    r->a[7] = sp;
    return cell;
}

/* ROM 0x0C9F50: wall rebound when +0x71 == 1: push off wall by D5 and toggle +0x66. */
static int h_0C9F50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 0x04u) {                     /* 0x0C9F50-0x0C9F56 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]);  /* 0x0C9F58 */
        wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0C9F5C */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0C9F62 */
    } else if (rd8(m, a6 + 1u) & 0x08u) {              /* 0x0C9F68-0x0C9F6E */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]);  /* 0x0C9F70 */
        wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0C9F74 */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0C9F7A */
    }
    r->a[7] += 4u;                                     /* 0x0C9F66 / 0x0C9F7E rts */
    return 0;
}

static void probe_feet(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) != 0u) {
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) - 1u));
        return;
    }
    uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
    uint16_t row = (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - 1u);
    uint16_t tile = h_002160(m, r, col, row, ret);
    r->d[0] = set_word(r->d[0], tile);
    if (tile != 0u) {
        wr8(m, a6 + 0x72u, 1u);
        wr8(m, a6 + 0x6Cu, 0x0Au);
    }
}

/* ROM 0x0C9F88: ground-level wall turn and foot-gap jump trigger (+0x71 == 2). */
static int h_0C9F88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) == 0u) {                    /* 0x0C9F88-0x0C9F8C */
        if (rd8(m, a6 + 1u) & 0x04u) {                 /* 0x0C9F90 */
            wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0C9F98 */
            wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0C9F9E */
        } else {
            probe_feet(m, r, 0x000C9FCEu);
        }
    } else {
        if (rd8(m, a6 + 1u) & 0x08u) {                 /* 0x0C9FEA */
            wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0C9FF2 */
            wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0C9FF8 */
        } else {
            probe_feet(m, r, 0x000CA026u);
        }
    }
    r->a[7] += 4u;                                     /* rts */
    return 0;
}

/* ROM 0x0F42E6 (reached through 0x0CA256 -> 0x042694 -> 0x0C7116) saves the
 * effect velocity in D0 and Y+dx in D1 at SP-0x80/SP-0x7C of the entry SP;
 * its translation leaves the command word and the bare Y in those slots. */
static void fix_sound_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t parent = r->a[6], velocity, dx;
    int32_t index;

    if (rd32(m, r->a[7] - 0x84u) != 0x000F4342u)    /* 0x0F42E6 jsr return word */
        return;
    index = (int16_t)rd16(m, parent + 0x4Cu);
    velocity = rd32(m, 0x0001BCE0u + (uint32_t)(index * 4)) + 0x18000u;
    dx = 0x20000u;
    if (rd8(m, parent + 3u) & 1u) {
        velocity = 0u - velocity;
        dx = 0u - dx;
    }
    wr32(m, r->a[7] - 0x80u, velocity);
    wr32(m, r->a[7] - 0x7Cu, rd32(m, parent + 6u) + dx);
}

int Bb_0C9E7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t idx;
    uint32_t d0;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x10u)); /* 0x0C9E7C */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x08u)); /* 0x0C9E82 */
    if (rd8(m, a6 + 0x6Bu) != 0u) {                    /* 0x0C9E88-0x0C9E8C */
        push_long(m, r, 0x000C9EBEu);                  /* 0x0C9EBA bsr.w 0x0CA1E0 */
        if (Bb_0CA1E0(m, r) < 0)
            return -1;
        push_long(m, r, 0x000C9EC2u);                  /* 0x0C9EBE bsr.w 0x0CA256 */
        if (Bb_0CA256(m, r) < 0)
            return -1;
        /* 0x0F42E6's D0/D1 save slots, as 0x0C7116 computes them. */
        fix_sound_frame(m, r);
        r->a[7] += 4u;                                 /* 0x0C9EC2 rts */
        return 0;
    }

    push_long(m, r, 0x000C9E92u);                      /* 0x0C9E8E bsr.w 0x0C9F04 */
    if (Bb_0C9F04(m, r) < 0)
        return -1;

    /* 0x0C9E92 bsr.w 0x0C9ED0 */
    idx = rd16(m, a6 + 0x4Cu);                         /* 0x0C9ED0 */
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x0C9ED4 */

    d0 = rd8(m, a6 + 0x71u);                           /* 0x0C9E96-0x0C9E98 */
    r->d[0] = d0;
    push_long(m, r, 0x000C9EA4u);                      /* 0x0C9E9C jsr ([$c9ec4,pc,d0.w*4]) */
    switch (d0) {
    case 0:
        if (Bb_0C9F80(m, r) < 0)
            return -1;
        break;
    case 1:
        if (h_0C9F50(m, r) < 0)
            return -1;
        break;
    case 2:
        if (h_0C9F88(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x000C9EA8u);                      /* 0x0C9EA4 bsr.w 0x0C9EDE */
    if (Bb_0C9EDE(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x000C9E7Cu);                     /* 0x0C9EA8 */
    push_long(m, r, 0x000C9EB2u);                      /* 0x0C9EAE bsr.w 0x0CA2D2 */
    if (Bb_0CA2D2(m, r) < 0)
        return -1;

    /* 0x0C9EB2 bra.w 0x0CA14C */
    if (rd8(m, a6 + 0x64u) != 0u) {                    /* 0x0CA14C-0x0CA150 */
        wr16(m, a6 + 0x62u, rd16(m, a6 + 0x0Au));      /* 0x0CA152 */
        wr32(m, r->a[4], 0x000CA19Eu);                 /* 0x0CA196 */
        r->a[7] += 4u;                                 /* 0x0CA19C rts */
        return 0;
    }
    push_long(m, r, 0x000C9EBAu);                      /* 0x0C9EB6 bsr.w 0x0CA2AA */
    if (Bb_0CA2AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EBEu);                      /* 0x0C9EBA bsr.w 0x0CA1E0 */
    if (Bb_0CA1E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EC2u);                      /* 0x0C9EBE bsr.w 0x0CA256 */
    if (Bb_0CA256(m, r) < 0)
        return -1;
    fix_sound_frame(m, r);                             /* 0x0F42E6's D0/D1 save slots */
    r->a[7] += 4u;                                     /* 0x0C9EC2 rts */
    return 0;
}
