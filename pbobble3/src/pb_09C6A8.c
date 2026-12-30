/* ROM 0x09C6A8: initialize transition scene tasks, palettes, and character portrait fades, setting state 0x09C6EA. */
#include "pb_auto.h"

/* ROM 0x08CC82: select palette-cycling/fade table from A0 by A5+0x2FD0/0x305C/0x2FE4 and apply via Pb_08CB44 and Pb_08AC0C. */
static int sub_08CC82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t outer_sp = sp - 12u;
    uint32_t inner_sp = outer_sp - 4u;
    uint32_t a0 = r->a[0];
    uint32_t d3;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    int rc;

    r->a[7] = outer_sp;                             /* 0x08CC82 movem.l d0-d1/a0, -(a7) */
    wr32(m, outer_sp + 0u, r->d[0]);
    wr32(m, outer_sp + 4u, r->d[1]);
    wr32(m, outer_sp + 8u, a0);

    r->a[7] = inner_sp;                             /* 0x08CC86 movem.l d3, -(a7) */
    wr32(m, inner_sp, r->d[3]);

    d3 = 0u;                                        /* 0x08CC8A moveq #$0, d3 */
    if (rd8(m, a5 + 0x2FD0u) != 0u) {               /* 0x08CC8C..0x08CC90 tst.b $2fd0(a5) ; beq */
        d3 = 4u;                                    /* 0x08CC92 moveq #$4, d3 */
    }
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3); /* 0x08CC94 movea.l (a0, d3.w), a0 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a5 + 0x305Cu); /* 0x08CC98 move.w $305c(a5), d3 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 4)); /* 0x08CC9C movea.l (a0, d3.w * 4), a0 */

    r->d[3] = rd32(m, inner_sp);                    /* 0x08CCA0 movem.l (a7)+, d3 */
    r->a[7] = outer_sp;

    if (rd8(m, a5 + 0x2FE4u) != 0u) {               /* 0x08CCA4..0x08CCA8 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x08CCAA moveq #$ff, d0 */
        r->d[1] = 3u;                               /* 0x08CCAC moveq #$3, d1 */
        d0w = 0xFFFFu;
        d1w = 3u;
    }
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d1w * 4)); /* 0x08CCAE movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x08CCB2 movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;

    push_long(m, r, 0x0008CCBAu);                   /* 0x08CCB6 bsr.w $8cb44 */
    if ((rc = Pb_08CB44(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x08CCBA move.w d2, d0 */
    push_long(m, r, 0x0008CCC2u);                   /* 0x08CCBC jsr $8ac0c.l */
    if ((rc = Pb_08AC0C(m, r)) < 0) return rc;

    r->d[0] = rd32(m, outer_sp + 0u);               /* 0x08CCC2 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, outer_sp + 4u);
    r->a[0] = rd32(m, outer_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CCC6 rts */
    return 0;
}

/* ROM 0x08CC6E: invoke sub_08CC82 with palette table 0x0BA306. */
static int sub_08CC6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int rc;

    r->a[7] = save_sp;                              /* 0x08CC6E movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);
    r->a[0] = 0x000BA306u;                          /* 0x08CC72 lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CC7Cu);                   /* 0x08CC78 bsr.w $8cc82 */
    if ((rc = sub_08CC82(m, r)) < 0) return rc;
    r->a[0] = rd32(m, save_sp);                     /* 0x08CC7C movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x08CC80 rts */
    return 0;
}

/* ROM 0x09A722: enqueue character portrait palette fades for players 1 and 2 via Pb_00304C. */
static int sub_09A722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a4 = 0x0009A8E8u;                      /* 0x09A726 lea.l $9a8e8.l, a4 */
    uint32_t a3 = 0x0009A918u;                      /* 0x09A72C lea.l $9a918.l, a3 */
    uint32_t a2 = 0x0009A8F0u;                      /* 0x09A732 lea.l $9a8f0.l, a2 */
    uint32_t d7 = 0u;                               /* 0x09A738 moveq #$0, d7 */
    uint32_t a0 = r->a[0];
    int rc;

    r->a[7] = save_sp;                              /* 0x09A722 movem.l d0/d7/a2-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    do {
        uint16_t d0w;
        a0 = rd32(m, a4);                           /* 0x09A73A movea.l (a4)+, a0 */
        a4 += 4u;
        d0w = (uint16_t)(rd8(m, a0) & 0x0Fu);       /* 0x09A73C..0x09A73E move.b (a0), d0 ; andi.w #$f, d0 */
        d0w = (uint16_t)(d0w + d0w);                /* 0x09A742 add.w d0, d0 */
        if ((rd8(m, 0x0041F85Eu) & (1u << (d7 & 7u))) != 0u) { /* 0x09A744..0x09A74A */
            d0w = (uint16_t)(d0w + (uint16_t)d7);   /* 0x09A74C add.w d7, d0 */
        }
        push_word(m, r, 0x0010u);                   /* 0x09A74E move.w #$10, -(a7) */
        push_word(m, r, 0x0005u);                   /* 0x09A752 move.w #$5, -(a7) */
        push_word(m, r, rd16(m, a2 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2))); /* 0x09A756 move.w (a2, d7.w*2), -(a7) */
        push_long(m, r, rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d0w * 4))); /* 0x09A75A move.l (a3, d0.w*4), -(a7) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->d[7] = d7;
        r->a[0] = a0;
        r->a[2] = a2;
        r->a[3] = a3;
        r->a[4] = a4;
        push_long(m, r, 0x0009A764u);               /* 0x09A75E jsr $304c.l */
        if ((rc = Pb_00304C(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x09A764 lea.l $a(a7), a7 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u); /* 0x09A768 addq.w #$1, d7 */
    } while ((int16_t)(uint16_t)d7 < 2);            /* 0x09A76A..0x09A76E cmpi.w #$2, d7 ; blt */

    r->a[0] = a0;
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09A770 movem.l (a7)+, d0/d7/a2-a4 */
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x09A774 rts */
    return 0;
}

int Pb_09C6A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009C6ACu);                   /* 0x09C6A8 bsr.w $9c780 */
    if ((rc = Pb_09C780(m, r)) < 0) return rc;

    r->d[0] = 1u;                                   /* 0x09C6AC moveq #$1, d0 */
    r->a[0] = 0x0009C7A4u;                          /* 0x09C6AE lea.l $9c7a4.l, a0 */
    push_long(m, r, 0x0009C6BAu);                   /* 0x09C6B4 jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) return rc;

    r->a[0] = 0x0009CC98u;                          /* 0x09C6BA lea.l $9cc98.l, a0 */
    r->d[0] = 5u;                                   /* 0x09C6C0 moveq #$5, d0 */
    push_long(m, r, 0x0009C6C8u);                   /* 0x09C6C2 jsr $8ac0c.l */
    if ((rc = Pb_08AC0C(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], 0u);                /* 0x09C6C8 move.w #$0, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09C6CC move.w #$3, d1 */
    r->d[2] = set_word(r->d[2], 5u);                /* 0x09C6D0 move.w #$5, d2 */
    push_long(m, r, 0x0009C6DAu);                   /* 0x09C6D4 jsr $8cc6e.l */
    if ((rc = sub_08CC6E(m, r)) < 0) return rc;

    push_long(m, r, 0x0009C6E0u);                   /* 0x09C6DA jsr $9a722.l */
    if ((rc = sub_09A722(m, r)) < 0) return rc;

    wr32(m, a5 - 0x03DAu, 0x0009C6EAu);             /* 0x09C6E0 move.l #$9c6ea, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09C6E8 rts */
    return 0;
}
