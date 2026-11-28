/* ROM 0x0C69FE: update and draw the stage guidance indicators. */
#include "ea_auto.h"

/* 0x003706: derive the "volume" byte A5-0x7E18 (0x4001E8) from the master
 * volume A5-0x7F2A and the ramp value A5-0x7E1A, ramping down while
 * A5-0x7E1C is non-zero and up otherwise. Saves D0. */
static void Sub_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved = r->d[0];
    uint16_t d0;

    push_long(m, r, saved);                              /* 0x003706 movem.l d0,-(a7) */
    d0 = 0u;                                             /* 0x00370A moveq #0,d0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F2Au));            /* 0x00370C move.w -$7f2a(a5),d0 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                   /* 0x003710 tst.w -$7e1c(a5) */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0020u)); /* 0x003716 subi.w #$20 */
        if ((int16_t)(uint16_t)d0 < 0) {                 /* 0x00371A bge 0x373c */
            int16_t t = (int16_t)((int16_t)(uint16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((uint16_t)(t >> 8) + rd16(m, a5 - 0x7E1Au)));
        } else {
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au));    /* 0x00373C move.w -$7e1a(a5),d0 */
        }
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0020u)); /* 0x003728 subi.w #$20 */
        if ((int16_t)(uint16_t)d0 > 0) {                 /* 0x00372C ble 0x373c */
            int16_t t = (int16_t)((int16_t)(uint16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((uint16_t)(0u - (uint16_t)(t >> 8))
                                         + rd16(m, a5 - 0x7E1Au)));
        } else {
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au));    /* 0x00373C */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu));       /* 0x003740 andi.b #$7f / 0x003744 */
    r->d[0] = saved;                                     /* 0x003748 movem.l (a7)+,d0 */
    r->a[7] += 8u;                                       /* 0x003748 restore, 0x00374C rts */
}

/* One 0x002E8C command block: the block lives at A5-0x7E2C, whose first byte is
 * the total byte count and whose remaining COUNT-1 bytes are the payload; the
 * block is copied into the DPRAM ring at A1+D1 by Ea_002E8C. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                    uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                                   /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* 0x002F3A: queue sound id (the word pushed at 4(SP)) into the DPRAM ring at
 * 0xC00000. The record table pointer at A5-0x7EB4 (0x40014C) gives a record
 * per id; the record's first byte selects one of the five handlers in the word
 * table at 0x2F84 (0x0A voice on, 0xA0 voice on + 0x88, 0xF6 note on, 0x19A raw
 * byte stream, 0x1B0 nothing). The ring index at 0xC00480 holds the byte
 * index doubled; A1 is left at 0xC00000. Returns -1 for a table entry this
 * file does not translate (only reachable with a corrupt record byte). */
static int Sub_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    push_movem(m, r, 0x0707u);                           /* 0x002F3A movem.l d0-d2/a0-a2 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                      /* 0x002F3E tst.b -$7eb0(a5) */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                       /* 0x002F44 move.w $1c(a7),d0 */
    if ((int16_t)id < 0)                                 /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u))     /* 0x002F4A cmp.w $8334.l / bgt */
        goto restore;
    {
        uint32_t a0;
        uint16_t d0;

        r->a[1] = 0x00C00000u;                           /* 0x002F54 lea.l $c00000.l,a1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x00C00480u) >> 1)); /* 0x002F5A/5E */
        a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x002F60 movea.l -$7eb4(a5),a0 */
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F64 (a0,d0.w*4) */
        d0 = (uint16_t)rd8(m, a0);                       /* 0x002F68/6A moveq #0/move.b (a0)+ */
        a0 += 1u;
        r->a[0] = a0;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u);  /* 0x002F6C move.w $2f84(pc,d0.w),d0 */
        r->d[0] = set_word(r->d[0], off);

        push_long(m, r, 0x002F78u);
        switch (off) {
        case 0x000Au:                                    /* 0x002F8E: voice on */
        {
            uint8_t b[8];
            uint8_t snd = (uint8_t)rd8(m, a0);

            if ((snd & 0x80u) == 0u) {                   /* 0x002F92 bmi 0x2fd0 */
                wr8(m, a5 - 0x7EACu + (uint32_t)snd, snd); /* 0x002F98 move.b (a0),(a2,d0.w) */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0002FAAu, 3u, b);        /* 0x002FA6 bsr $2e8c */
                wr16(m, a5 - 0x7E1Cu, 0u);               /* 0x002FAA clr.w */
                wr16(m, a5 - 0x7E1Au, 0u);               /* 0x002FAE clr.w */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));   /* 0x002FB2 move.b $1(a0),-$7e19(a5) */
                push_long(m, r, 0x002FBCu);
                Sub_3706(m, r);                          /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0002FCEu, 4u, b);        /* 0x002FCA bsr $2e8c */
            } else {                                     /* 0x002FD0: voice off */
                uint8_t v = (uint8_t)(snd & 0x7Fu);

                wr8(m, a5 - 0x7EACu + (uint32_t)v, snd); /* 0x002FD8 move.b (a0),(a2,d0.w) */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0002FE8u, 3u, b);        /* 0x002FE8 */
                wr16(m, a5 - 0x7E1Cu, 0u);               /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);               /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));   /* 0x002FF4 */
                push_long(m, r, 0x002FFEu);
                Sub_3706(m, r);                          /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x000300Cu, 4u, b);        /* 0x00300C */
                b[1] = v;                                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x000301Eu, 4u, b);        /* 0x00301E */
            }
            break;
        }
        case 0x00A0u:                                    /* 0x003024: voice on + 0x88 */
        {
            uint8_t b[8];
            uint8_t snd = (uint8_t)rd8(m, a0);
            uint16_t v = (uint16_t)(snd & 0x7Fu);        /* 0x003028 andi.w #$7f,d0 */

            wr8(m, a5 - 0x7EACu + (uint32_t)v, snd);     /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x000303Eu, 3u, b);            /* 0x00303E */
            wr16(m, a5 - 0x7E1Cu, 0u);                   /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);                   /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));       /* 0x00304A */
            push_long(m, r, 0x003054u);
            Sub_3706(m, r);                              /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x0003062u, 4u, b);            /* 0x003062 */
            b[0] = 0x88u; b[1] = snd;                    /* 0x00306A move.w #$488 */
            b[2] = rd8(m, a0 + 2u);                      /* 0x003070 move.b $2(a0),(a2)+ */
            snd_blk(m, r, 0x0003074u, 4u, b);            /* 0x003074 */
            break;
        }
        case 0x00F6u:                                    /* 0x00307A: note on */
        {
            uint8_t b[8];
            uint16_t d0 = (uint16_t)(rd8(m, a0) - 1u); /* 0x00307C/7E subi.w #1 */
            uint32_t tbl1, tbl2;

            d0 = (uint16_t)(d0 << 3);           /* 0x003082 asl.w #3,d0 */
            d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u))); /* 0x003084 add.b $2(a0),d0 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2); /* 0x003088 pea */
            tbl1 = a5 - 0x6171u + (uint32_t)((int32_t)(int16_t)d0);     /* 0x00308E pea */
            if (rd16(m, tbl2) != 0u) {                   /* 0x003094 tst.w / beq 0x30b8 */
                uint8_t v = rd8(m, tbl1);                /* 0x00309C move.b (a2),d0 */

                if (v != 0u) {                           /* 0x0030A2 beq 0x30b8 */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x00030B4u, 5u, b);    /* 0x0030B4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x00030CEu, 6u, b);            /* 0x0030CE */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);              /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);                   /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));       /* 0x0030DC */
            push_long(m, r, 0x0030E6u);
            Sub_3706(m, r);                              /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x00030FCu, 6u, b);            /* 0x0030FC */
            wr8(m, tbl1, rd8(m, a0 + 5u));               /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t sv = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A/0E ext.w */

                if (sv == 0)                             /* 0x003112 bne / 0x003114 */
                    sv = 1;
                if (sv > 0)                              /* 0x003110 bmi */
                    sv = (int16_t)(sv * 0x003Cu);        /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)sv);             /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                                    /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);           /* 0x003120 move.b (a0)+,d0 */
            uint16_t idx = (uint16_t)r->d[1];

            a0 += 1u;
            while (n != 0u) {                            /* 0x00312E dbra d0,$3124 */
                wr8(m, 0x00C00000u + (uint32_t)(idx & 0x03FFu), rd8(m, a0));
                a0 += 1u;                                /* 0x003124 move.b (a0)+,(a1,d1.w) */
                idx = (uint16_t)((idx + 1u) & 0x03FFu);  /* 0x003128/0x00312A */
                n = (uint16_t)(n - 1u);
            }
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], idx);
            break;
        }
        case 0x01B0u:                                    /* 0x003134: bare rts */
            break;
        default:
            rc = -1;                                     /* table entry not translated */
            break;
        }

        r->a[7] += 4u;
        /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1). A1 is not saved,
         * so it leaks to the caller as 0xC00000. */
        d0 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, 0x00C00480u, d0);
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);                     /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                      /* 24 saved + the ret; the arg stays */
    return rc;
}

/* 0x0C6ADE: insert a record into the backwards-growing sprite queue. */
static void queue_sprite(const f3mem_t *m, f3regs_t *r, uint32_t sprite,
                         uint16_t x, uint16_t y, uint16_t color,
                         uint16_t flip_x, uint16_t flip_y)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x1D00u);
    wr16(m, a0 -= 2u, flip_x);
    wr16(m, a0 -= 2u, flip_y);
    wr16(m, a0 -= 2u, color);
    wr16(m, a0 -= 2u, y);
    wr16(m, a0 -= 2u, x);
    wr16(m, a0 -= 2u, 0);
    wr16(m, a0 -= 2u, 0);
    wr32(m, a0 -= 4u, sprite);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);
    r->a[0] = a0;
}

/* 0x0C6B0A: select and position a directional marker. */
static void draw_marker(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((int16_t)rd16(m, a5 + 0x1C1Au) >= 0)
        goto done;

    /* 0x0C6B12: stagger the last ten frames. */
    uint16_t step = (uint16_t)(rd16(m, a5 + 0x1C18u) - 10u);
    r->d[1] = set_word(r->d[1], step);
    if ((int16_t)step < 0) {
        if (step & 1u)
            goto done;
        step = 0;
    }
    r->d[1] = (uint32_t)((int16_t)step * 17);

    /* 0x0C6B2A: test the direction bits in the same order as the byte shifts. */
    uint16_t direction = rd16(m, a5 + 0x1C20u);
    uint8_t bits = (uint8_t)(direction << 4);
    uint16_t x, y;
    uint32_t sprite;
    int16_t distance = (int16_t)r->d[1];
    if (bits & 0x80u) {                              /* 0x0C6BD2 */
        x = (uint16_t)(0x90 - distance);
        y = 0x80;
        sprite = 0x34276u;
        r->d[1] = set_word(r->d[1], x);
    } else if ((bits <<= 1) & 0x80u) {               /* 0x0C6BA2 */
        x = (uint16_t)(0x90 + distance);
        y = 0x80;
        sprite = 0x34262u;
        r->d[1] = set_word(r->d[1], x);
    } else {
        bits <<= 1;
        x = 0x90;
        y = (uint16_t)(0x80 + ((bits & 0x80u) ? -distance : distance));
        sprite = (bits & 0x80u) ? 0x3423Au : 0x3424Eu; /* 0x0C6B70 / 0x0C6B40 */
        r->d[1] = set_word(r->d[1], y);
    }
    r->d[6] = set_word(r->d[6], (uint16_t)((direction & 0xFF00u) | bits));
    if (rd16(m, a5 + 0x1CF0u) != 0)
        queue_sprite(m, r, sprite, x, y, rd16(m, a5 + 0x1C28u), 0, 0);

done:
    r->a[7] += 4u;                                  /* 0x0C6C02 */
}

/* 0x00380C: return the ROM sound record after its type byte. */
static void sound_record(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);
    uint16_t index = (uint16_t)(rd16(m, r->a[7] + 8u) - 1u);
    r->a[0] = index < rd16(m, 0x8334u) ? rd32(m, 0x7BC0u + 4u * index) + 1u : 0;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* 0x00342E: adjust a matching active sound note. */
static void adjust_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_movem(m, r, 0x0703u);
    uint32_t sp = r->a[7];
    int16_t id = (int16_t)rd16(m, sp + 24u);
    uint32_t a0 = rd32(m, rd32(m, a5 - 0x7EB4u) + (uint32_t)(id * 4)) + 1u;
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) << 3);
    index = (uint16_t)((index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u)));
    uint8_t note = rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)index);
    if (note != 0 && note == rd8(m, a0 + 5u)) {       /* 0x00345E */
        r->a[0] = a0;
        r->a[1] = 0xC00000u;
        r->d[0] = set_word(r->d[0], (uint16_t)((index & 0xFF00u) | note));
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);
        wr16(m, a5 - 0x7E1Au, 0);
        wr8(m, a5 - 0x7E19u, rd8(m, sp + 27u));
        push_long(m, r, 0x00347Eu);
        Sub_3706(m, r);
        uint8_t payload[] = {0x8Au, rd8(m, a0), rd8(m, a0 + 2u),
                             rd8(m, a5 - 0x7E18u)};
        snd_blk(m, r, 0x003494u, 5, payload);
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] << 1));
    }
    /* 0x00349A: restore the saved registers. */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[1] = rd32(m, sp + 12u);
    r->a[2] = rd32(m, sp + 16u);
    r->a[7] = sp + 24u;
}

/* 0x0C6C44: CMP2.W tests the signed screen bounds. */
static int in_bounds(const f3mem_t *m, uint32_t table, int16_t value)
{
    return value >= (int16_t)rd16(m, table) && value <= (int16_t)rd16(m, table + 2u);
}

/* 0x0C6C18: animate the four quadrants around the guidance target. */
static void draw_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t time = rd16(m, a5 + 0x1C1Au);
    if ((int16_t)time < 0)
        goto done;
    wr16(m, a5 + 0x1C1Au, --time);
    if (time != 0) {
        /* 0x0C6C28, 0x0C6C84, 0x0C6CE6, 0x0C6D48. */
        for (unsigned quadrant = 0; quadrant < 4; ++quadrant) {
            uint16_t distance = (uint16_t)(rd16(m, a5 + 0x1C1Au) - 1u);
            uint16_t x = (uint16_t)((quadrant & 2u ? -8 : 8) * distance
                            + rd16(m, a5 + 0x1C24u) - rd16(m, a5 + 0x1BC4u));
            uint16_t y = (uint16_t)((quadrant & 1u ? -4 : 4) * distance
                            + rd16(m, a5 + 0x1C26u) - rd16(m, a5 + 0x1BC6u));
            r->d[0] = set_word(r->d[0], x);
            r->d[1] = set_word(r->d[1], y);
            if (!in_bounds(m, 0x0C6C10u, (int16_t)x) ||
                !in_bounds(m, 0x0C6C14u, (int16_t)y))
                continue;
            if (quadrant & 2u) {
                /* 0x0C6D14 and 0x0C6D78 adjust X before the capacity test. */
                x = (uint16_t)(x - 15u);
                r->d[0] = set_word(r->d[0], x);
            }
            if ((quadrant & 1u)) {
                /* 0x0C6CB2 and 0x0C6D7C. */
                y = (uint16_t)(y - 15u);
                r->d[1] = set_word(r->d[1], y);
            }
            if (rd16(m, a5 + 0x1CF0u))
                queue_sprite(m, r, 0x3FE0Au, x, y, 10, quadrant & 1u, quadrant >> 1);
        }
        goto done;
    }

    /* 0x0C6DB2: advance the target sprite script. */
    wr16(m, a5 + 0x1C1Au, 1);
    r->a[1] = rd32(m, a5 + 0x1C1Cu);
    r->d[0] = rd32(m, r->a[1]);
    r->a[1] += 4u;
    if ((int32_t)r->d[0] <= 0) {                    /* 0x0C6E2C */
        wr16(m, a5 + 0x1C1Au, 0xFFFFu);
        wr32(m, a5 + 0x1C1Cu, 0);
        goto done;
    }
    r->d[1] = rd32(m, r->a[1]);
    r->a[1] += 4u;
    if ((int32_t)r->d[1] > 0) {                     /* 0x0C6DC4 */
        push_movem(m, r, 0x0201u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_long(m, r, 0x0C6DD0u);
        Sub_2F3A(m, r);
        r->a[7] += 2u;
        r->d[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
    /* 0x0C6DD6: center the sprite and queue it. */
    wr32(m, a5 + 0x1C1Cu, r->a[1]);
    r->a[1] = r->d[0];
    uint16_t width = (uint16_t)((rd16(m, r->a[1] + 2u) + 1u) << 3);
    uint16_t height = (uint16_t)((rd16(m, r->a[1]) + 1u) << 3);
    r->d[2] = set_word(r->d[2], width);
    r->d[3] = set_word(r->d[3], height);
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a5 + 0x1C24u) - rd16(m, a5 + 0x1BC4u) - width));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x1C26u) - rd16(m, a5 + 0x1BC6u) - height));
    if (rd16(m, a5 + 0x1CF0u))
        queue_sprite(m, r, r->a[1], (uint16_t)r->d[0], (uint16_t)r->d[1], 10, 0, 0);

done:
    r->a[7] += 4u;                                  /* 0x0C6DB0 / 0x0C6E36 */
}

int Ea_0C69FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0C69FE: restart the wait timer when level progress increases. */
    if (rd16(m, a5 + 0x1C2Cu)) {
        if ((int16_t)rd16(m, a5 + 0x1C16u) > 0x3B)   /* 0x0C69EE */
            wr16(m, a5 + 0x1C16u, 0x3B);
    } else {
        uint16_t progress = rd16(m, a5 + 0x1BACu);
        r->d[0] = set_word(r->d[0], progress);
        if ((int16_t)progress > (int16_t)rd16(m, a5 + 0x1C14u)) {
            wr16(m, a5 + 0x1C14u, progress);
            wr16(m, a5 + 0x1C16u, 0x707);
            wr8(m, a5 + 0x1BF4u, 0);
            goto draw;
        }
    }

    /* 0x0C6A1E: arm guidance on expiry. */
    uint16_t time = (uint16_t)(rd16(m, a5 + 0x1C16u) - 1u);
    wr16(m, a5 + 0x1C16u, time);
    if ((int16_t)time < 0) {
        wr8(m, a5 + 0x1BF4u, 0xFFu);
        wr16(m, a5 + 0x1C16u, 0x3B);
        wr16(m, a5 + 0x1C18u, 0x13);
        wr16(m, a5 + 0x1C20u, rd16(m, a5 + 0x1BD4u));
        if (rd16(m, a5 + 0x1C22u) && (int16_t)rd16(m, a5 + 0x1C1Au) < 0) {
            wr16(m, a5 + 0x1C1Au, 0x27);
            wr32(m, a5 + 0x1C1Cu, rd32(m, a5 + 0x1BEAu));
        }
    }

draw:
    /* 0x0C6A54: draw the flashing panel when its timer is active. */
    if ((int16_t)rd16(m, a5 + 0x1C18u) < 0)
        goto target;
    if (!rd16(m, a5 + 0x1C2Cu) && rd16(m, a5 + 0x1BCEu)) {
        uint16_t progress = rd16(m, a5 + 0x1BACu);
        r->d[0] = (uint32_t)progress << 2;
        r->a[1] = rd32(m, a5 + 0x1BB8u);
        if (!(rd8(m, r->a[1]) & 0xF0u) ||
            (rd16(m, a5 - 0x6104u) == 4 && progress == 0xC10))
            goto decrement;
    }
    if (rd16(m, a5 + 0x1C16u) == 0x3B) {           /* 0x0C6A8C */
        push_word(m, r, 0xB3);
        push_long(m, r, 0x0C6A9Eu);
        sound_record(m, r);
        r->a[7] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u));
        push_word(m, r, (uint16_t)r->d[7]);
        push_word(m, r, 0xB3);
        push_long(m, r, 0x0C6AB2u);
        adjust_sound(m, r);
        r->a[7] += 4u;
        push_word(m, r, 0xB3);
        push_long(m, r, 0x0C6ABEu);
        Sub_2F3A(m, r);
        r->a[7] += 2u;
    }
    /* 0x0C6AC0: enqueue the panel, then the directional marker. */
    r->a[1] = (rd8(m, a5 + 0x1C19u) & 2u) ? 0x341E6u : 0x34192u;
    if (rd16(m, a5 + 0x1CF0u))
        queue_sprite(m, r, r->a[1], 0x50, 0x60, rd16(m, a5 + 0x1C28u), 0, 0);
    push_long(m, r, 0x0C6B00u);
    draw_marker(m, r);

decrement:
    wr16(m, a5 + 0x1C18u, (uint16_t)(rd16(m, a5 + 0x1C18u) - 1u)); /* 0x0C6B00 */
target:
    push_long(m, r, 0x0C6B08u);                      /* 0x0C6B04 */
    draw_target(m, r);
    r->a[7] += 4u;
    return 0;
}
