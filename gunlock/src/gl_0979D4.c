/* ROM 0x0979D4: score award (0x10000 via 0x001F24), kill-count bump at
 * A5-0x4732, phase reset (A4+0xCA = -1), and tail jump into 0x097522 to
 * queue the 10 boss sprite parts via 0x02DD84 / 0x02DE44 and clip off-screen. */
#include "gl_auto.h"

typedef struct {
    uint8_t off_x;
    uint8_t off_y;
    uint8_t field_d5;
    uint8_t add_d5;
    uint32_t a0_addr;
    uint8_t sub_x;
} part_desc_t;

static int emit_part_097522(const f3mem_t *m, f3regs_t *r, uint32_t a4, const part_desc_t *p)
{
    uint32_t sp = r->a[7];
    uint32_t dx = rd32(m, a4 + p->off_x);
    uint32_t dy = rd32(m, a4 + p->off_y);

    r->d[0] = rd32(m, sp + 0u);                  /* movem.l (a7), d0-d5 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);

    r->d[0] = p->sub_x ? (r->d[0] - dx) : (r->d[0] + dx);
    r->d[1] = r->d[1] + dy - 0x00000E00u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + p->field_d5);
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + p->add_d5));
    r->a[0] = p->a0_addr;
    push_long(m, r, p->a0_addr);                /* placeholder overwritten below */
    /* overwrite return PC to the instruction right after jsr $2de44.l */
    wr32(m, r->a[7], 0x0009757Cu);              /* exact value per call set by caller if needed */
    return 0;
}

int Gl_0979D4(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        part_desc_t desc;
        uint32_t ret_pc;
    } parts[8] = {
        { { 0x9Cu, 0xA0u, 0xC4u, 4u, 0x000C1338u, 0u }, 0x0009757Cu }, /* 0x097558 */
        { { 0x9Cu, 0xA0u, 0xC4u, 4u, 0x000C12D8u, 1u }, 0x000975A0u }, /* 0x09757C */
        { { 0x94u, 0x98u, 0xC4u, 2u, 0x000C1338u, 0u }, 0x000975C4u }, /* 0x0975A0 */
        { { 0x94u, 0x98u, 0xC4u, 2u, 0x000C12D8u, 1u }, 0x000975E8u }, /* 0x0975C4 */
        { { 0x8Cu, 0x90u, 0xC4u, 0u, 0x000C1338u, 0u }, 0x0009760Au }, /* 0x0975E8 */
        { { 0x8Cu, 0x90u, 0xC4u, 0u, 0x000C12D8u, 1u }, 0x0009762Cu }, /* 0x09760A */
        { { 0x84u, 0x88u, 0xC2u, 0u, 0x000C12AEu, 0u }, 0x0009764Eu }, /* 0x09762C */
        { { 0x84u, 0x88u, 0xC2u, 0u, 0x000C1284u, 1u }, 0x00097670u }, /* 0x09764E */
    };
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int i;

    r->d[0] = 0x00010000u;                      /* 0x0979D4 move.l #$10000, d0 */
    push_long(m, r, 0x000979E0u);               /* 0x0979DA jsr $1f24.l */
    if (Gl_001F24(m, r) < 0) return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 0x000Fu)); /* 0x0979E0 */
    wr16(m, a4 + 0xCAu, 0xFFFFu);               /* 0x0979E6 */

    /* 0x0979EC bra.w $97522 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x097522 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {    /* 0x097526..0x09752A */
        uint16_t fl = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u); /* 0x09752C */
        wr16(m, a4 + 0x3Au, fl);
        if ((int16_t)fl >= 0) {                 /* 0x097530 */
            r->d[3] = 2u;                       /* 0x097532 moveq #$2, d3 */
        }
    }

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x097534 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = 0u;                               /* 0x09753A moveq #$0, d5 */

    r->a[7] -= 24u;                             /* 0x09753C movem.l d0-d5, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0xC6u); /* 0x097540 */
    r->a[0] = 0x000C1398u;                      /* 0x097544 */
    push_long(m, r, 0x00097550u);               /* 0x09754A jsr $2dd84.l */
    if (Gl_02DD84(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x097550 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);     /* 0x097554 */

    for (i = 0; i < 8; i++) {
        emit_part_097522(m, r, a4, &parts[i].desc);
        wr32(m, r->a[7], parts[i].ret_pc);
        if (Gl_02DE44(m, r) < 0) return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097670 movem.l (a7)+, d0-d5 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0xC0u); /* 0x097674 */
    r->a[0] = 0x000C126Au;                      /* 0x097678 */
    push_long(m, r, 0x00097684u);               /* 0x09767E jsr $2dd84.l */
    if (Gl_02DD84(m, r) < 0) return -1;

    d0w = rd16(m, a4 + 0x24u);                  /* 0x097684 */
    d1w = rd16(m, a4 + 0x26u);                  /* 0x097688 */
    d0w = (uint16_t)(d0w + 0x00D8u);            /* 0x09768C */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01B0u) {                        /* 0x097690..0x097694 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a4, 0u);                        /* 0x0979F0 clr.w (a4) */
        r->a[7] += 4u;                          /* 0x0979F2 rts */
        return 0;
    }
    d1w = (uint16_t)(d1w + 0x0120u);            /* 0x097698 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w > 0x0240u) {                        /* 0x09769C..0x0976A0 */
        /* 0x0979F0 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
    }
    r->a[7] += 4u;                              /* 0x0976A4 / 0x0979F2 rts */
    return 0;
}
