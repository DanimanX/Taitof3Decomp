/* ROM 0x0A7302: draw the whole stage backdrop for the level word at A5-0x6104.
 * Four passes fill the 0x30-entry draw queue at 0x416000 (through 0x000C58),
 * each entry = {height word at +0, block pointer at +2, type word at +6}:
 *   1. 0x0C68E6[d0] list of blocks +4, type 0x1000, height 0x1F, one 0x80 row
 *      per entry, leaving when the list yields a value <= 0;
 *   2. 0x0C6912[d0] list, type 0x1C00, height 0x1F (a zero entry only skips);
 *   3. 0x136AA8 (same list walk at 0x136AFA[d0], type 0x3B80 -> 0x3B00 ...);
 *   4. 0xD29D8 pairs {type, block} with height 0x10;
 *   then the four-layer loop over 0x0A7440[d0] blocks (type 0x20, height 0x20,
 *   the layer index added into the type's high word), and 0x0BEA1C queues the
 *   two floor grids at 0x0BEA04[2*A5-0x7F4 + A5-0x83E] and
 *   0x0BEA04[2*A5+0xE8 + A5+0x9E]. Every queued write retries after a trap #5
 *   when the queue is full. */
#include "ea_auto.h"

/* 0x000C58 (not translated yet): append one draw block to the 0x30-entry queue
 * at 0x417242/0x417240. The args after the jsr: 4(SP) = block, 8(SP) = type
 * word, 0xC(SP) = height word. D0 = 0, or 0xFFFFFFFF when the queue is full.
 * D1, D2, A0 and A2 are saved and restored. */
static void Sub_C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x000C64 movea.l $8(a6),a0 */
    uint32_t d0 = rd32(m, r->a[7] + 8u);             /* 0x000C68 move.l $c(a6),d0 */
    uint32_t d1 = rd32(m, r->a[7] + 12u);            /* 0x000C6C move.l $10(a6),d1 */
    uint16_t d2 = rd16(m, 0x00417240u);              /* 0x000C70 */

    if ((int16_t)d2 >= 0x0030) {                     /* 0x000C76 bge 0x000CAC */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x000CAC moveq #$ff,d0 */
    } else {
        uint32_t a2 = 0x00416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x000C7C..84 */

        wr16(m, a2, (uint16_t)d1);                   /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                        /* 0x000C88 */
        wr16(m, a2 + 6u, (uint16_t)d0);              /* 0x000C8C */
        wr16(m, 0x00417242u, 0x0002u);               /* 0x000C90 */
        wr16(m, 0x00417240u, (uint16_t)(d2 + 1u));   /* 0x000C98 */
        r->d[0] = 0u;                                /* 0x000C9E moveq #$0,d0 */
    }
    r->a[7] += 4u;                                   /* 0x000CAA rts */
}

/* 0x000C18 (the VBlank renderer, not translated yet): consume the queue —
 * clear the mode word at 0x417242, copy each entry's longs from its block
 * pointer to 0x440000 + type word (count = the entry's height word + 1) and
 * clear the count at 0x417240. This is what every `trap #5` in this routine
 * waits for, and why the retry loops below make progress. */
static void frame_wait(const f3mem_t *m)
{
    uint16_t n = rd16(m, 0x00417240u);
    uint32_t a2 = 0x00416000u;

    wr16(m, 0x00417242u, 0u);                        /* 0x000C1E clr.w */
    for (uint16_t i = 0; i < n; i++) {               /* 0x000C32..0x000C4C */
        uint16_t cnt = rd16(m, a2);                  /* 0x000C32 move.w (a2),d2 */
        uint32_t src = rd32(m, a2 + 2u);             /* 0x000C34 */
        uint16_t dst = rd16(m, a2 + 6u);             /* 0x000C38 */

        for (uint32_t k = 0; k <= (uint32_t)cnt; k++) { /* 0x000C3E..0x000C44 */
            wr32(m, 0x00440000u + (uint32_t)(int32_t)(int16_t)dst, rd32(m, src));
            src += 4u;
            dst = (uint16_t)(dst + 4u);
        }
        a2 += 8u;                                    /* 0x000C48 lea.l 8(a2),a2 */
    }
    wr16(m, 0x00417240u, 0u);                        /* 0x000C50 clr.w */
}

/* 0x136AA8 (not translated yet): third backdrop pass. The list at 0x136AFA[d0]
 * is walked from a type of 0x3B80 downwards by 0x80 per entry; a zero entry
 * just steps the type, a negative entry ends it. */
static void Sub_136AA8(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0, a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2;
    const uint32_t sp_entry = r->a[7] - 4u;          /* 0x136AA8 link.w a6,#0 */
    uint32_t sp;

    wr32(m, r->a[7] - 4u, r->a[6]);
    r->a[7] -= 4u;
    r->a[6] = r->a[7];
    /* 0x136AAC movem.l d0-d2/a0-a1,-(a7): highest register first */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    d0 = set_word(d0, rd16(m, a5 - 0x6104u));        /* 0x136AB0 */
    if ((int16_t)(uint16_t)d0 < 0)                   /* 0x136AB4 bpl */
        d0 = 0u;                                     /* 0x136AB6 clr.l d0 */
    a0 = rd32(m, 0x00136AFAu +
              4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x136AB8..0x136ABC */
    d2 = set_word(0u, 0x3B80u);                      /* 0x136AC0 move.w #$3b80,d2 */

    for (;;) {
        d1 = rd32(m, a0);                            /* 0x136AC4 move.l (a0)+,d1 */
        a0 += 4u;
        if (d1 == 0u)                                /* 0x136AC6 beq 0x136AEC */
            goto step;
        if ((int32_t)d1 < 0)                         /* 0x136ACA bmi 0x136AF2 */
            break;
        for (;;) {
            push_long(m, r, 0x00000020u);            /* 0x136ACE move.l #$20,-(a7) */
            push_long(m, r, set_word(d2, (uint16_t)d2)); /* 0x136AD4 move.l d2 */
            push_long(m, r, d1);                     /* 0x136AD6 */
            push_long(m, r, 0x136ADEu);              /* 0x136AD8 jsr $c58 */
            Sub_C58(m, r);
            d0 = r->d[0];
            r->a[7] += 12u;                          /* 0x136ADE lea.l $c(a7),a7 */
            if ((int32_t)d0 >= 0)                    /* 0x136AE4 bpl 0x136AEC */
                break;
            frame_wait(m);                           /* 0x136AE8 trap #5 */
        }
step:                                                /* 0x136AEC subi.w #$80,d2 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x0080u));
    }
    /* 0x136AF2 movem.l (a7)+,d0-d2/a0-a1 */
    d0 = rd32(m, r->a[7] + 0u);
    d1 = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    a1 = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[6] = rd32(m, r->a[7]);                      /* 0x136AF6 unlk a6 */
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    (void)sp_entry;
    sp = r->a[7];
    r->a[7] = sp + 4u;                               /* 0x136AF8 rts */
}

/* Beyond the captured span (see the stop at 0x0A73DE below): 0x0A73E0..0x0A7434
 * queue the four backdrop layers from 0x0A7440[A5-0x6104] (type 0x20, height
 * 0x20, layer index added into the type's high word, D1 in 0x80 steps), and
 * 0x0A7438 calls 0x0BEA1C, which queues the two floor grids from the block
 * table at 0x0BEA04 (word index 2*A5-0x7F4 + A5-0x83E and 2*A5+0xE8 + A5+0x9E,
 * type (2*row + 0x140) << 6, height 0x20). Both are left out here: they only
 * run after the frame wait at 0x0A73DE, i.e. outside any single-frame pair.
 */

int Ea_0A7302(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    const uint32_t sp = r->a[7];
    uint32_t idx;

    r->a[7] = sp - 8u;                               /* 0x0A7302 movem.l d2-d3 */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);

    /* ---- pass 1: 0x0A7306..0x0A734E ---------------------------------- */
    d0 = set_word(d0, rd16(m, a5 - 0x6104u));        /* 0x0A7306 */
    if ((int16_t)(uint16_t)d0 < 0)                   /* 0x0A730A bpl */
        d0 = 0u;                                     /* 0x0A730C moveq #$0,d0 */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    a0 = rd32(m, 0x000C68E6u + idx * 4u);            /* 0x0A730E..0x0A7314 */
    d3 = 0x00001000u;                                /* 0x0A7318 move.l #$1000,d3 */
    /* 0x0A731E bra 0x0A734C */

    for (;;) {                                       /* 0x0A734C */
        d2 = rd32(m, a0);                            /* move.l (a0)+,d2 */
        a0 += 4u;
        if ((int32_t)d2 <= 0)                        /* 0x0A734E bgt 0x0A7320 */
            break;
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 4u)); /* 0x0A7320 addq.w #4,d2 */
        for (;;) {                                   /* 0x0A7322 */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0xFF80u));
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 4u));
            push_long(m, r, a0);                     /* 0x0A7328 move.l a0,-(a7) */
            push_long(m, r, 0x0000001Fu);            /* 0x0A732A */
            push_long(m, r, d3);                     /* 0x0A7330 */
            push_long(m, r, d2);                     /* 0x0A7332 */
            push_long(m, r, 0x0A733Au);              /* 0x0A7334 jsr $c58 */
            r->d[1] = d1;
            r->d[2] = d2;
            Sub_C58(m, r);
            d0 = r->d[0];
            r->a[7] += 12u;                          /* 0x0A733A lea.l $c(a7),a7 */
            a0 = rd32(m, r->a[7]);                   /* 0x0A733E movea.l (a7)+,a0 */
            r->a[7] += 4u;
            if (d0 == 0u)                            /* 0x0A7340 beq 0x0A7348 */
                break;
            frame_wait(m);                           /* 0x0A7344 trap #5 */
        }
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0080u)); /* 0x0A7348 */
    }

    /* ---- pass 2: 0x0A7350..0x0A739A ---------------------------------- */
    d0 = set_word(d0, rd16(m, a5 - 0x6104u));        /* 0x0A7350 */
    if ((int16_t)(uint16_t)d0 < 0)                   /* 0x0A7354 bpl */
        d0 = 0u;                                     /* 0x0A7356 moveq #$0,d0 */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    a0 = rd32(m, 0x000C6912u + idx * 4u);            /* 0x0A7358..0x0A735E */
    d3 = 0x00001C00u;                                /* 0x0A7362 move.l #$1c00,d3 */
    /* 0x0A7368 bra 0x0A7396 */

    for (;;) {                                       /* 0x0A7396 */
        d2 = rd32(m, a0);                            /* move.l (a0)+,d2 */
        a0 += 4u;
        if ((int32_t)d2 > 0) {                       /* 0x0A7398 bgt 0x0A736A */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 4u)); /* 0x0A736A addq.w #4,d2 */
            for (;;) {                               /* 0x0A736C */
                d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0xFF80u));
                d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 4u));
                push_long(m, r, a0);                 /* 0x0A7372 */
                push_long(m, r, 0x0000001Fu);        /* 0x0A7374 */
                push_long(m, r, d3);                 /* 0x0A737A */
                push_long(m, r, d2);                 /* 0x0A737C */
                push_long(m, r, 0x0A7384u);          /* 0x0A737E jsr $c58 */
                r->d[1] = d1;
                r->d[2] = d2;
                Sub_C58(m, r);
                d0 = r->d[0];
                r->a[7] += 12u;                      /* 0x0A7384 */
                a0 = rd32(m, r->a[7]);               /* 0x0A7388 */
                r->a[7] += 4u;
                if (d0 == 0u)                        /* 0x0A738A beq 0x0A7392 */
                    break;
                frame_wait(m);                       /* 0x0A738E trap #5 */
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0080u)); /* 0x0A7392 */
            continue;
        }
        if (d2 == 0u) {                              /* 0x0A739A beq 0x0A7392 */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0080u));
            continue;
        }
        break;                                       /* negative: end of list */
    }

    /* ---- 0x0A739C..0x0A73DE: restore, the 0x136AA8 pass, the pair list -- */
    d2 = rd32(m, r->a[7] + 0u);                      /* 0x0A739C movem.l (a7)+ */
    d3 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp;
    r->d[2] = d2;
    r->d[3] = d3;
    push_long(m, r, 0x0A73A6u);                      /* 0x0A73A0 jsr $136aa8 */
    Sub_136AA8(m, r, a5);
    d0 = r->d[0];
    d1 = r->d[1];

    r->a[7] -= 8u;                                   /* 0x0A73A6 movem.l d2-d3 */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    a0 = 0x000D29D8u;                                /* 0x0A73AA lea.l $d29d8 */
    /* 0x0A73B0 bra 0x0A73D6 */
    while (rd32(m, a0) != 0u) {                      /* 0x0A73D6 tst.l (a0) */
        uint32_t pushed_sp;

        d2 = rd32(m, a0);                            /* 0x0A73B2 move.l (a0)+,d2 */
        a0 += 4u;
        d3 = rd32(m, a0);                            /* 0x0A73B4 move.l (a0)+,d3 */
        a0 += 4u;
        push_long(m, r, a0);                         /* 0x0A73B6 move.l a0,-(a7) */
        pushed_sp = r->a[7];
        for (;;) {
            push_long(m, r, 0x00000010u);            /* 0x0A73B8 move.l #$10,-(a7) */
            push_long(m, r, d2);                     /* 0x0A73BE */
            push_long(m, r, d3);                     /* 0x0A73C0 */
            push_long(m, r, 0x0A73C8u);              /* 0x0A73C2 jsr $c58 */
            r->d[1] = d1;
            r->d[2] = d2;
            Sub_C58(m, r);
            d0 = r->d[0];
            r->a[7] += 12u;                          /* 0x0A73C8 lea.l $c(a7),a7 */
            r->a[7] = pushed_sp;
            if (d0 == 0u)                            /* 0x0A73CC beq 0x0A73D4 */
                break;
            frame_wait(m);                           /* 0x0A73D0 trap #5 */
        }
        a0 = rd32(m, r->a[7]);                       /* 0x0A73D4 movea.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    d2 = rd32(m, r->a[7] + 0u);                      /* 0x0A73DA movem.l (a7)+ */
    d3 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x0A73DE trap #5: the routine has queued ~14 of its 143 blocks, so this
     * unconditional yield sleeps the task and the rest of the routine runs in
     * the following frames (the 0x30-entry queue at 0x416000 is refilled only
     * by the 0x000C18 VBlank renderer). The capture for this routine is an
     * ABORT capture (F3_INJECT_ABORT=1 F3_EXIT=0A73DE) that stops here, inside
     * one frame, so the translation stops here too: D0 = 0 from the last
     * 0x000C58 call, D1 untouched, A0 = the 0x0D29D8 pair-list cursor after the
     * last pair (0x0D29F8). */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    return 0;
}
