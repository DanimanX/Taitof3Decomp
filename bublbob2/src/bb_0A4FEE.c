/* ROM 0x0A4FEE: schedule a scrolling credit glyph or finish the credit list. */
#include "bb_auto.h"

/* ROM 0x0A587A: update the credit marker in the text tilemap. */
static int draw_marker(const f3mem_t *m, f3regs_t *r)
{
    int visible = (rd8(m, r->a[5] + 0x698Du) & 4u) != 0u; /* 0x0A587A */
    uint32_t sp = r->a[7];

    push_long(m, r, visible ? 0x0A5A22u : 0x0A5A18u); /* 0x0A5882 / 0x0A58A0 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x88u);                  /* 0x0A5888 / 0x0A58A6 */
    push_long(m, r, 0x612728u);                /* 0x0A588C / 0x0A58AA */
    push_long(m, r, visible ? 0x0A5898u : 0x0A58B6u); /* 0x0A5892 / 0x0A58B0 */
    Bb_01B434_copy(m, r);
    r->a[7] = sp + 4u;                        /* 0x0A5898–0x0A589E / 0x0A58B6–0x0A58BC */
    return 0;
}

int Bb_0A4FEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t delay = rd16(m, a5 + 0x68F4u);    /* 0x0A4FEE */
    int first = rd16(m, 0x0FFFFEu) == 1u;      /* 0x0A4FFE / 0x0A509C / 0x0A50FC */
    uint16_t slot, entry, glyph;
    uint32_t a2, a4;
    uint8_t marker;

    if (delay != 0u) {                         /* 0x0A4FF4 */
        uint16_t hide = (uint16_t)(rd16(m, a5 + 0x68F6u) - 1u);

        wr16(m, a5 + 0x68F4u, (uint16_t)(delay - 1u)); /* 0x0A50F0 */
        wr16(m, a5 + 0x68F6u, hide);           /* 0x0A50F4 */
        if (hide == 0u && first) {             /* 0x0A50F8–0x0A5106 */
            wr8(m, a5 + 0x698Du, (uint8_t)(rd8(m, a5 + 0x698Du) & ~4u)); /* 0x0A5108 */
            push_long(m, r, 0x0A5112u);        /* 0x0A510E */
            draw_marker(m, r);
        }
        goto out;
    }

    slot = rd16(m, a5 + 0x68F0u);              /* 0x0A5016 */
    entry = rd16(m, a5 + 0x68F2u);             /* 0x0A501A */
    a4 = (first ? 0x0A517Cu : 0x0A522Au) +
         (uint32_t)(int32_t)(int16_t)(uint16_t)(entry << 2); /* 0x0A4FF8–0x0A500C / 0x0A501E–0x0A5020 */
    a2 = a5 - 0x6AB8u;                        /* 0x0A500E */
    r->a[2] = a2;
    r->a[3] = a5 - 0x6B98u;                   /* 0x0A5012 */
    glyph = rd16(m, a4);                      /* 0x0A5022 */
    a4 += 2u;
    r->a[4] = a4;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | slot;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | glyph;

    if (glyph == 0xFFFFu) {                    /* 0x0A5024 / 0x0A5028 */
        if (rd8(m, a5 + 0x698Bu) == 0u) {      /* 0x0A50D4 / 0x0A50DA */
            wr8(m, a5 + 0x698Bu, 1u);          /* 0x0A50DC */
            wr8(m, a5 + 0x698Du, (uint8_t)(rd8(m, a5 + 0x698Du) & ~4u)); /* 0x0A50E2 */
            push_long(m, r, 0x0A50ECu);        /* 0x0A50E8 */
            draw_marker(m, r);
        }
        goto out;
    }
    if (glyph == 0u) {                         /* 0x0A502C / 0x0A5030 */
        wr8(m, a5 + 0x698Au, 1u);             /* 0x0A5032 */
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u) {     /* 0x0A5038–0x0A5058: $76 never equals $8B */
            wr16(m, a5 - 0x32B4u, 0x76u);     /* 0x0A505A */
            r->a[7] -= 2u;
            wr16(m, r->a[7], 0x76u);          /* 0x0A5060 */
            push_long(m, r, 0x0A506Au);        /* 0x0A5064 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0A506A */
        }
    }

    uint16_t offset = (uint16_t)(r->d[4] << 5); /* 0x0A506C */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | offset;
    a2 = r->a[2] + (uint32_t)(int32_t)(int16_t)offset; /* 0x0A506E */
    r->a[2] = a2;
    wr16(m, a2 + 4u, glyph);                   /* 0x0A5070 */
    wr8(m, a2, 0x84u);                         /* 0x0A5074 */
    wr16(m, a2 + 6u, 0x140u);                  /* 0x0A5078 */
    wr16(m, a2 + 0xAu, 0xE0u);                /* 0x0A507E */
    wr8(m, a2 + 0xEu, rd8(m, a5 + 0x697Bu));  /* 0x0A5084 */
    wr16(m, a2 + 0x12u, 0xFFFBu);             /* 0x0A508A */
    delay = rd16(m, a4);
    wr16(m, a5 + 0x68F4u, delay);             /* 0x0A5090 */
    wr16(m, a5 + 0x68F6u, (uint16_t)(delay - 2u)); /* 0x0A5094 / 0x0A5098 */
    marker = rd8(m, a5 + 0x698Du);
    wr8(m, a5 + 0x698Du, (uint8_t)(first ? marker | 4u : marker ^ 4u)); /* 0x0A50A6 / 0x0A50B2 */
    push_long(m, r, first ? 0x0A50BCu : 0x0A50B0u); /* 0x0A50B8 / 0x0A50AC */
    draw_marker(m, r);
    wr16(m, a5 + 0x68F2u, (uint16_t)(entry + 1u)); /* 0x0A50BE */
    slot = (uint16_t)(slot + 1u);               /* 0x0A50C2 */
    wr16(m, a5 + 0x68F0u, slot == 0x1Eu ? 0u : slot); /* 0x0A50C6–0x0A50CE */

out:
    r->a[7] += 4u;                             /* 0x0A50D2 / 0x0A50EE / 0x0A50FA / 0x0A5106 / 0x0A5114 */
    return 0;
}
