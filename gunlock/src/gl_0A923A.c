/* ROM 0x0A923A: rebuild the status/score sprite lists (two layouts: the plain
 * two-list one, or the wide $4E0+ mode that also queues the four scrolling
 * columns at A2+8..+0xE through 0x2ED76), then flush the 0xC65C8 list. */
#include "gl_auto.h"

/* 0x0B562A: sound-side gate; any path that does not early-return jumps to
 * 0x0B563E, which is not translated. Returns 0 when the gate is closed.
 * Only the wide layout calls it: the captures never reach this or 0x0B563E. */
static int snd_gate_0b562a(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, ret);                       /* jsr return address */
    if (rd8(m, a5 - 0x5D1Cu) & 0x80u)           /* 0x0B562A tst.b -$5d1c(a5) */
        goto tail;                              /* 0x0B562E bmi.b $b563e */
    if (rd8(m, a5 - 0x5D50u) == 0u) {           /* 0x0B5630 tst.b -$5d50(a5) */
        r->a[7] += 4u;                          /* 0x0B563C rts */
        return 0;
    }
    if (rd8(m, a5 - 0x5CF7u) == 0u) {           /* 0x0B5636 tst.b -$5cf7(a5) */
        r->a[7] += 4u;                          /* 0x0B563C rts */
        return 0;
    }
tail:
    return -1;                                  /* 0x0B563E (not translated) */
}

int Gl_0A923A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                               /* 0x0A923A moveq #$0,d0 */
    r->d[1] = 0u;                               /* 0x0A923C moveq #$0,d1 */
    r->d[2] = set_word(r->d[2], 0x113u);        /* 0x0A923E move.w #$113,d2 */
    r->d[3] = set_word(r->d[3], 0x12Au);        /* 0x0A9242 move.w #$12a,d3 */

    r->a[0] = 0x0C65C2u;                        /* 0x0A9246 lea $c65c2.l,a0 */
    push_long(m, r, 0x0A9252u);                 /* 0x0A924C jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;

    if (rd8(m, 0x40F04Du) & 1u) {               /* 0x0A9252 btst.b #$0,$40f04d.l */
        r->a[0] = 0x0C6574u;                    /* 0x0A925E lea $c6574.l,a0 */
        r->d[5] = set_word(r->d[5], 1u);        /* 0x0A9264 move.w #$1,d5 */
        push_long(m, r, 0x0A926Eu);             /* 0x0A9268 jsr $2ed76.l */
        if (Gl_02ED76(m, r) < 0) return -1;
    }                                           /* 0x0A925A beq.w $a926e */

    r->a[0] = 0x0C65B0u;                        /* 0x0A926E lea $c65b0.l,a0 */

    if (rd16(m, 0x40F04Cu) < 0x4E0u) {          /* 0x0A9274 cmpi.w #$4e0,$40f04c.l; the $4E0+ branch 0x0A92B4..0x0A9352 (no capture reaches it yet, not counted) */
        /* narrow layout */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u)); /* 0x0A9280 move.w $4(a2),d0 */
        r->d[5] = set_word(r->d[5], 1u);        /* 0x0A9284 move.w #$1,d5 */
        push_long(m, r, 0x0A928Eu);             /* 0x0A9288 jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0) return -1;

        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 6u)); /* 0x0A928E move.w $6(a2),d0 */
        r->d[5] = set_word(r->d[5], 0u);        /* 0x0A9292 move.w #$0,d5 */
        push_long(m, r, 0x0A9296u);             /* 0x0A9296 jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0) return -1;

        if (rd8(m, 0x40F04Du) & 1u) {           /* 0x0A929C btst.b #$0,$40f04d.l */
            wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) - 1u)); /* 0x0A92A8 */
            wr16(m, r->a[2] + 6u, (uint16_t)(rd16(m, r->a[2] + 6u) + 1u)); /* 0x0A92AC */
        }                                       /* 0x0A92A4 beq.w $a9358 */
        /* 0x0A92B0 bra.w $a9358 */
    } else {
        /* wide layout, 0x0A927C bcc.w $a92b4 (no capture reaches it yet) */
        push_word(m, r, 0x1Bu);                 /* 0x0A92B4 move.w #$1b,-(a7) */
        if (snd_gate_0b562a(m, r, 0x0A92BEu) < 0)
            return -1;                          /* 0x0A92B8 jsr $b562a.l */
        r->a[7] += 2u;                          /* 0x0A92BE addq.l #$2,a7 */

        r->d[5] = 3u;                           /* 0x0A92C0 moveq #$3,d5 */
        push_long(m, r, 0x0A92C8u);             /* 0x0A92C2 jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0) return -1;
        r->d[5] = 2u;                           /* 0x0A92C8 moveq #$2,d5 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* 0x0A92CA */
        push_long(m, r, 0x0A92D2u);             /* 0x0A92CC jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0) return -1;
        r->d[5] = 1u;                           /* 0x0A92D2 moveq #$1,d5 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* 0x0A92D4 */
        push_long(m, r, 0x0A92DCu);             /* 0x0A92D6 jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0) return -1;
        r->d[5] = 0u;                           /* 0x0A92DC moveq #$0,d5 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* 0x0A92DE */
        push_long(m, r, 0x0A92E6u);             /* 0x0A92E0 jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0) return -1;

        r->a[0] = 0x0C656Eu;                    /* 0x0A92E6 lea $c656e.l,a0 */
        r->d[2] = set_word(r->d[2], 0x113u);    /* 0x0A92EC move.w #$113,d2 */
        push_long(m, r, 0x0A92F6u);             /* 0x0A92F0 jsr $2ea7c.l */
        if (Gl_02EA7C(m, r) < 0) return -1;

        r->a[0] = 0x0C6592u;                    /* 0x0A92F6 lea $c6592.l,a0 */
        r->d[2] = set_word(r->d[2], 0x113u);    /* 0x0A92FC move.w #$113,d2 */
        wr16(m, r->a[2] + 0x08u, (uint16_t)(rd16(m, r->a[2] + 0x08u) + 1u)); /* 0x0A9300 */
        wr16(m, r->a[2] + 0x0Au, (uint16_t)(rd16(m, r->a[2] + 0x0Au) + 1u)); /* 0x0A9304 */
        wr16(m, r->a[2] + 0x0Cu, (uint16_t)(rd16(m, r->a[2] + 0x0Cu) + 1u)); /* 0x0A9308 */
        wr16(m, r->a[2] + 0x0Eu, (uint16_t)(rd16(m, r->a[2] + 0x0Eu) + 1u)); /* 0x0A930C */

        r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x08u)); /* 0x0A9310 */
        if ((int16_t)(uint16_t)r->d[5] >= 0) {  /* 0x0A9314 bmi.w $a9322 */
            r->d[5] = set_word(r->d[5], 0u);    /* 0x0A9318 move.w #$0,d5 */
            push_long(m, r, 0x0A9322u);         /* 0x0A931C jsr $2ed76.l */
            if (Gl_02ED76(m, r) < 0) return -1;
        }
        r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x0Au)); /* 0x0A9322 */
        if ((int16_t)(uint16_t)r->d[5] >= 0) {  /* 0x0A9326 bmi.w $a9334 */
            r->d[5] = set_word(r->d[5], 1u);    /* 0x0A932A move.w #$1,d5 */
            push_long(m, r, 0x0A9334u);         /* 0x0A932E jsr $2ed76.l */
            if (Gl_02ED76(m, r) < 0) return -1;
        }
        /* 0x0A9334 is also a separate entry in functions.tsv; this path falls
         * into it. */
        r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x0Cu)); /* 0x0A9334 */
        if ((int16_t)(uint16_t)r->d[5] >= 0) {  /* 0x0A9338 bmi.w $a9346 */
            r->d[5] = set_word(r->d[5], 2u);    /* 0x0A933C move.w #$2,d5 */
            push_long(m, r, 0x0A9346u);         /* 0x0A9340 jsr $2ed76.l */
            if (Gl_02ED76(m, r) < 0) return -1;
        }
        r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x0Eu)); /* 0x0A9346 */
        if ((int16_t)(uint16_t)r->d[5] >= 0) {  /* 0x0A934A bmi.w $a9358 */
            r->d[5] = set_word(r->d[5], 3u);    /* 0x0A934E move.w #$3,d5 */
            push_long(m, r, 0x0A9358u);         /* 0x0A9352 jsr $2ed76.l */
            if (Gl_02ED76(m, r) < 0) return -1;
        }
    }

    /* 0x0A9358 (shared tail) */
    r->d[0] = 0u;                               /* 0x0A9358 moveq #$0,d0 */
    r->d[1] = 0u;                               /* 0x0A935A moveq #$0,d1 */
    r->a[0] = 0x0C65C8u;                        /* 0x0A935C lea $c65c8.l,a0 */
    push_long(m, r, 0x0A9368u);                 /* 0x0A9362 jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;

    r->a[7] += 4u;                              /* 0x0A9368 rts */
    return 0;
}
