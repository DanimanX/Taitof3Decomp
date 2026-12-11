/* ROM 0x0B036C: Project ending background/debris slot (A2+D6+0x300) and queue sprite via 0x02E59C/0x02E68C/0x02E704. */
#include "gl_auto.h"

/* Queue projected entry with handler and scale table offset. */
static int queue_proj_entry(const f3mem_t *m, f3regs_t *r, uint32_t ret_2e458,
                            uint32_t tbl_addr, uint32_t handler)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 - 0x291Au) < 0x7F) {
        push_word(m, r, (uint16_t)r->d[3]);
        push_long(m, r, ret_2e458);
        if (Gl_02E458(m, r) < 0)
            return -1;
        if ((int16_t)(uint16_t)r->d[3] < 0) {
            r->a[7] += 2u;
        } else {
            uint16_t d6w = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u);
            r->d[6] = set_word(r->d[6], d6w);
            wr16(m, a5 - 0x291Au, d6w);

            uint32_t a1 = rd32(m, a5 - 0x2918u);
            wr16(m, a1, d6w); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;
            wr32(m, a5 - 0x2918u, a1);

            a1 = rd32(m, a5 - 0x2914u);
            wr16(m, a1, 0u); a1 += 2u;
            uint16_t d3w = (uint16_t)r->d[3];
            if (d3w >= 0x0800u) {
                int16_t q = (int16_t)(0x00010000 / (int16_t)d3w);
                r->d[4] = set_word(r->d[4], (uint16_t)(0x0100 - q));
            } else {
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, tbl_addr + d3w);
            }
            wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;
            uint16_t z = rd16(m, r->a[7]);
            r->a[7] += 2u;
            wr16(m, a1, z); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;
            wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;
            wr32(m, a1, r->a[0]); a1 += 4u;
            wr32(m, a1, handler); a1 += 4u;
            r->a[1] = a1;
            wr32(m, a5 - 0x2914u, a1);
            r->a[7] += 4u;
            return 0;
        }
    }

    r->d[0] = set_word(r->d[0], 0x07FFu);
    r->d[2] = set_word(r->d[2], 0x07FFu);
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02E59C: Queue projected entry with handler 0x032686. */
static int sub_02E59C(const f3mem_t *m, f3regs_t *r)
{
    return queue_proj_entry(m, r, 0x0002E5ACu, 0x0002EE74u, 0x00032686u); /* 0x02E59C..0x02E612 */
}

/* ROM 0x02E68C: Queue projected entry with handler 0x03247C. */
static int sub_02E68C(const f3mem_t *m, f3regs_t *r)
{
    return queue_proj_entry(m, r, 0x0002E69Cu, 0x0002EE74u, 0x0003247Cu); /* 0x02E68C..0x02E702 */
}

/* ROM 0x02E704: Queue projected entry with handler 0x03257E. */
static int sub_02E704(const f3mem_t *m, f3regs_t *r)
{
    return queue_proj_entry(m, r, 0x0002E714u, 0x0002EE74u, 0x0003257Eu); /* 0x02E704..0x02E77A */
}

int Gl_0B036C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int16_t d6w = (int16_t)(uint16_t)r->d[6];
    uint32_t slot = a2 + d6w + 0x0300u;

    push_long(m, r, r->d[7]);                               /* 0x0B036C movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);

    r->d[0] = (uint32_t)(int16_t)rd16(m, slot + 0u);        /* 0x0B0370 movem.w $300(a2, d6.w), d0-d3/d5 */
    r->d[1] = (uint32_t)(int16_t)rd16(m, slot + 2u);
    r->d[2] = (uint32_t)(int16_t)rd16(m, slot + 4u);
    r->d[3] = (uint32_t)(int16_t)rd16(m, slot + 6u);
    r->d[5] = (uint32_t)(int16_t)rd16(m, slot + 8u);

    if ((int16_t)rd16(m, a5 - 0x2954u) >= 0) {              /* 0x0B0378..0x0B037C */
        uint16_t d7w = rd16(m, slot + 10u);                 /* 0x0B037E */
        r->d[7] = set_word(r->d[7], d7w);
        int do_snap = (d7w != 0u);
        if (!do_snap) {                                     /* 0x0B0384 */
            uint32_t ptr14 = rd32(m, a4 + 0x14u);
            d7w = (uint16_t)(rd16(m, a5 - 0x2964u) + rd16(m, ptr14 + 0x6Cu)); /* 0x0B0386..0x0B038A */
            r->d[7] = set_word(r->d[7], d7w);
            if ((uint16_t)r->d[1] < d7w) {                  /* 0x0B0392..0x0B0394 bcc.b $b03d4 */
                wr16(m, slot + 10u, rd16(m, ptr14 + 0x6Cu)); /* 0x0B0396 */
                wr16(m, ptr14 + 0x6Cu, (uint16_t)(rd16(m, ptr14 + 0x6Cu) + 1u)); /* 0x0B03A2 */
                do_snap = 1;
            }
        }
        if (do_snap) {
            uint16_t ybase = rd16(m, a5 - 0x2964u);         /* 0x0B03AA */
            wr16(m, slot + 2u, ybase);                      /* 0x0B03AE */
            r->d[1] = set_word(r->d[1], (uint16_t)(ybase + rd16(m, slot + 10u))); /* 0x0B03B4 */
        }
    } else {
        /* 0x0B03BC..0x0B03CC (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = rd32(m, slot + 12u);                          /* 0x0B03D4 movea.l $30c(a2, d6.w), a0 */
    int16_t d5s = (int16_t)(uint16_t)r->d[5];               /* 0x0B03DA */
    if (d5s == 0) {                                         /* 0x0B03DC */
        push_long(m, r, 0x000B03F0u);                       /* 0x0B03EA jsr $2e59c.l */
        if (sub_02E59C(m, r) < 0)
            return -1;
    } else if (d5s > 0) {                                   /* 0x0B03DE */
        r->d[5] = set_word(r->d[5], (uint16_t)(d5s - 1));   /* 0x0B03E0 */
        push_long(m, r, 0x000B03E8u);                       /* 0x0B03E2 jsr $2e68c.l */
        if (sub_02E68C(m, r) < 0)
            return -1;
    } else {
        r->d[5] &= ~(1u << 15);                             /* 0x0B03F2 bclr #15, d5 */
        push_long(m, r, 0x000B03FCu);                       /* 0x0B03F6 jsr $2e704.l */
        if (sub_02E704(m, r) < 0)
            return -1;
    }

    r->d[6] = rd32(m, r->a[7]);                             /* 0x0B03FC movem.l (a7)+, d6-d7 */
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x0B0400 rts */
    return 0;
}
