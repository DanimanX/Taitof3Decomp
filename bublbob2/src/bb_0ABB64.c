/* ROM 0x0ABB64: initialize item state 6, update the playfield for the active
 * special item, and set the sprite or animation. */
#include "bb_auto.h"

/* ROM 0x01B416: clear the playfield RAM starting at 0x616000. */
static void clear_playfield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, sp - 8u, r->d[0]);                /* 0x01B416 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, r->a[0]);
    for (uint32_t addr = 0x00616000u; addr < 0x00618000u; addr += 4u) /* 0x01B41A lea ; 0x01B420 move.w ; 0x01B42A dbra */
        wr32(m, addr, 0u);                    /* 0x01B424 move.l */
    r->a[7] = sp + 4u;                        /* 0x01B42E movem.l ; 0x01B432 rts */
}

/* ROM 0x0AFB0E: clear the playfield and copy the special item's text block. */
static void draw_special_item_text(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6D68u, 0u);                /* 0x0AFB0E clr.w */
    push_long(m, r, 0x000AFB18u);             /* 0x0AFB12 jsr 0x01B416 */
    clear_playfield(m, r);
    wr32(m, a5 - 0x7D78u, 0u);                /* 0x0AFB18 clr.l */
    wr32(m, a5 - 0x7D64u, 0u);                /* 0x0AFB1C clr.l */
    push_long(m, r, 0x000843EAu);             /* 0x0AFB20 pea */
    r->a[7] -= 2u;                            /* 0x0AFB26 move.w */
    wr16(m, r->a[7], 0x0078u);
    push_long(m, r, 0x00617100u);             /* 0x0AFB2A move.l */
    push_long(m, r, 0x000AFB36u);             /* 0x0AFB30 jsr 0x01B434 */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                           /* 0x0AFB36 lea */
    r->a[7] += 4u;                            /* 0x0AFB3A rts */
}

/* ROM 0x0AFB3C: clear the playfield and set the blank display state. */
static void blank_special_item_display(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000AFB42u);             /* 0x0AFB3C jsr 0x01B416 */
    clear_playfield(m, r);
    wr32(m, r->a[5] - 0x7D78u, 0u);          /* 0x0AFB42 clr.l */
    wr32(m, r->a[5] - 0x7D64u, 0xFF000000u); /* 0x0AFB46 move.l */
    r->a[7] += 4u;                            /* 0x0AFB4E rts */
}

/* ROM 0x0AF998: look up the display handler for the active special item. */
static int update_special_item_display(const f3mem_t *m, f3regs_t *r)
{
    uint16_t kind = rd16(m, r->a[5] + 0x6A50u); /* 0x0AF998 move.w */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | kind;
    if (kind != 0u) {                         /* 0x0AF99C beq.b */
        uint32_t entry = 0x000AAA66u + (uint32_t)((int16_t)kind * 8);
        uint16_t index = (uint16_t)(rd16(m, entry) - 8u); /* 0x0AF99E move.w ; 0x0AF9A4 subq.w */
        uint32_t target = rd32(m, 0x000AF9AEu + (uint32_t)((int16_t)index * 4)); /* 0x0AF9A6 jmp */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | index;
        switch (target) {
        case 0x000AFB0Eu:
            draw_special_item_text(m, r);
            return 0;
        case 0x000AFB3Cu:
            blank_special_item_display(m, r);
            return 0;
        case 0x000AF9ACu:
            break;
        default:
            return -1;
        }
    }
    r->a[7] += 4u;                            /* 0x0AF9AC rts */
    return 0;
}

int Bb_0ABB64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];

    wr8(m, item + 0x24u, 6u);                 /* 0x0ABB64 move.b */
    wr16(m, item + 0x26u, 0x0384u);           /* 0x0ABB6A move.w */
    wr16(m, item + 0x0Au, (uint16_t)(rd16(m, item + 0x0Au) + 5u)); /* 0x0ABB70 addq.w */
    push_long(m, r, 0x000ABB78u);             /* 0x0ABB74 bsr.w 0x0AF998 */
    if (update_special_item_display(m, r) < 0)
        return -1;
    /* 0x0ABB78 bra.b 0x0ABBA6 */
    if (rd16(m, r->a[3] + (uint32_t)((int16_t)r->d[0] * 8)) != 0u) { /* 0x0ABBA6 tst.w ; 0x0ABBAA beq.b */
        push_long(m, r, 0x000ABBB0u);         /* 0x0ABBAC bsr.w 0x0ABE70 */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
        /* 0x0ABBB0 bra.b 0x0ABBB6 */
    } else {
        wr16(m, item + 4u, (uint16_t)r->d[2]); /* 0x0ABBB2 move.w */
    }
    r->a[7] += 4u;                            /* 0x0ABBB6 rts */
    return 0;
}
