/* ROM 0x0A9056: rebuild the overlay sprite lists for the status/score bar
 * (lists at 0xC65C2/0xC65B0/0xC65C8), swap the two counters at A2+4/+6 while
 * bit 0 of 0x40F04D is set, and queue the scrolling entry at A2+0x10. */
#include "gl_auto.h"

/* 0x02EB26: append one descriptor (A0, D0..D5) to the sprite queue at
 * A5-0x2918, at most $7f live entries; on overflow return $7ff/$7ff/$ffff. */
static void add_sprite_2eb26(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5];
    uint16_t d6;
    uint32_t a1;

    push_long(m, r, ret);                       /* jsr return address */
    push_long(m, r, r->d[6]);                   /* 0x02EB26 move.l d6,-(a7) */
    d6 = rd16(m, a5 - 0x291Au);                 /* 0x02EB28 move.w -$291a(a5),d6 */
    r->d[6] = set_word(r->d[6], d6);
    if ((int16_t)d6 >= 0x7F)                    /* 0x02EB2C cmpi.w #$7f,d6; overflow branch 0x02EB6A..0x02EB74 (no capture reaches it yet) */
        goto full;                              /* 0x02EB30 bge */
    if ((uint16_t)r->d[2] == 0u)                /* 0x02EB32 tst.w d2 (no capture reaches it yet) */
        goto full;                              /* 0x02EB34 beq */
    if ((int16_t)(uint16_t)r->d[2] < 0)         /* 0x02EB36 bmi (no capture reaches it yet) */
        goto full;
    d6 = (uint16_t)(d6 + 1u);                   /* 0x02EB38 addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6);
    wr16(m, a5 - 0x291Au, d6);                  /* 0x02EB3A */
    a1 = rd32(m, a5 - 0x2918u);                 /* 0x02EB3E movea.l -$2918(a5),a1 */
    wr16(m, a1, d6);                            /* 0x02EB42 move.w d6,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);             /* 0x02EB44 move.w d2,(a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                  /* 0x02EB46 */
    a1 = rd32(m, a5 - 0x2914u);                 /* 0x02EB4A movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                            /* 0x02EB4E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);             /* 0x02EB50 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);             /* 0x02EB52 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);             /* 0x02EB54 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);             /* 0x02EB56 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);             /* 0x02EB58 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                       /* 0x02EB5A move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0326E4u);                     /* 0x02EB5C move.l #$326e4,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;                               /* movea.l leaves a1 = payload end */
    wr32(m, a5 - 0x2914u, a1);                  /* 0x02EB62 */
    r->d[6] = rd32(m, r->a[7]);                 /* 0x02EB66 move.l (a7)+,d6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x02EB68 rts */
    return;

full:
    r->d[6] = rd32(m, r->a[7]);                 /* 0x02EB6A move.l (a7)+,d6 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], 0x7FFu);        /* 0x02EB6C move.w #$7ff,d0 */
    r->d[1] = set_word(r->d[1], 0x7FFu);        /* 0x02EB70 move.w #$7ff,d1 */
    r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x02EB74 move.w #$ffff,d2 */
    r->a[7] += 4u;                              /* 0x02EB78 rts */
}

int Gl_0A9056(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                               /* 0x0A9056 moveq #$0,d0 */
    r->d[1] = 0u;                               /* 0x0A9058 moveq #$0,d1 */
    r->d[2] = set_word(r->d[2], 0x113u);        /* 0x0A905A move.w #$113,d2 */
    r->d[3] = set_word(r->d[3], 0x12Au);        /* 0x0A905E move.w #$12a,d3 */

    r->a[0] = 0x0C65C2u;                        /* 0x0A9062 lea $c65c2.l,a0 */
    push_long(m, r, 0x0A906Eu);                 /* 0x0A9068 jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;

    if (rd8(m, 0x40F04Du) & 1u) {               /* 0x0A906E btst.b #$0,$40f04d.l */
        r->a[0] = 0x0C6574u;                    /* 0x0A907A lea $c6574.l,a0 */
        r->d[5] = set_word(r->d[5], 1u);        /* 0x0A9080 move.w #$1,d5 */
        push_long(m, r, 0x0A908Au);             /* 0x0A9084 jsr $2ed76.l */
        if (Gl_02ED76(m, r) < 0) return -1;
    }                                           /* 0x0A9076 beq.w $a908a */

    r->a[0] = 0x0C65B0u;                        /* 0x0A908A lea $c65b0.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));  /* 0x0A9090 move.w $4(a2),d0 */
    r->d[5] = set_word(r->d[5], 1u);            /* 0x0A9094 move.w #$1,d5 */
    push_long(m, r, 0x0A909Eu);                 /* 0x0A9098 jsr $2ec78.l */
    if (Gl_02EC78(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 6u));  /* 0x0A909E move.w $6(a2),d0 */
    r->d[5] = set_word(r->d[5], 0u);            /* 0x0A90A2 move.w #$0,d5 */
    push_long(m, r, 0x0A90ACu);                 /* 0x0A90A6 jsr $2ec78.l */
    if (Gl_02EC78(m, r) < 0) return -1;

    if (rd8(m, 0x40F04Du) & 1u) {               /* 0x0A90AC btst.b #$0,$40f04d.l */
        wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) - 1u)); /* 0x0A90B8 subq.w */
        wr16(m, r->a[2] + 6u, (uint16_t)(rd16(m, r->a[2] + 6u) + 1u)); /* 0x0A90BC addq.w */
    }                                           /* 0x0A90B4 beq.w $a90c0 */

    r->d[0] = 0u;                               /* 0x0A90C0 moveq #$0,d0 */
    r->d[1] = 0u;                               /* 0x0A90C2 moveq #$0,d1 */
    r->a[0] = 0x0C65C8u;                        /* 0x0A90C4 lea $c65c8.l,a0 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x10u)); /* 0x0A90CA move.w $10(a2),d4 */
    if ((uint16_t)r->d[4] == 0u) {              /* 0x0A90CE beq.w $a90e6 */
        push_long(m, r, 0x0A90ECu);             /* 0x0A90E6 jsr $2ea7c.l */
        if (Gl_02EA7C(m, r) < 0) return -1;
    } else {
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] & 0xFFu)); /* 0x0A90D2 andi.w #$ff,d4 */
        add_sprite_2eb26(m, r, 0x0A90DCu);      /* 0x0A90D6 jsr $2eb26.l */
        wr16(m, r->a[2] + 0x10u, (uint16_t)(rd16(m, r->a[2] + 0x10u) - 0xFu)); /* 0x0A90DC */
        /* 0x0A90E2 bra.w $a90ec */
    }

    r->a[7] += 4u;                              /* 0x0A90EC rts */
    return 0;
}
