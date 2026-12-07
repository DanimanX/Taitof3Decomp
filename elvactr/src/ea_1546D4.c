/* ROM 0x1546D4: the idle/hold script of a scripted actor. Neither player being
 * live (bits 0/1 of A5-0x6105), it queues the actor through 0x1548CE and then
 * tail-jumps into its per-frame handler (0x3AA0 -> *(A4+0x14) -> *(A4+0x18) =
 * 0x3AAC, which refreshes the corner box, pushes a sprite record and re-arms
 * the object's driver at 0x3A7A). With a live player nearby (0x154842 ->
 * 0x14F494) it switches to script 0x154510 instead. */
#include "ea_auto.h"

/* 0x154842: probe the actor against the player record in A0, mirrored bounds
 * depending on the actor's facing (A4+0xBA). */
static int h_154842(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint16_t x = rd16(m, a4 + 0x46u);         /* 0x154842 move.w $46(a4),d0 */
    const uint16_t y = rd16(m, a4 + 0x4Au);         /* 0x154846 move.w $4a(a4),d1 */
    uint32_t ret_pc;

    r->d[0] = set_word(r->d[0], x);
    r->d[1] = set_word(r->d[1], y);
    if (rd16(m, a4 + 0xBAu) != 0) {                 /* 0x15484A tst.w $ba(a4) / bne */
        push_word(m, r, 0x0080u);                   /* 0x15486C move.w #$80,-(a7) */
        push_word(m, r, 0x0000u);                   /* 0x154870 move.w #$0,-(a7) */
        ret_pc = 0x00154880u;
    } else {
        push_word(m, r, 0x0000u);                   /* 0x154852 move.w #$0,-(a7) */
        push_word(m, r, 0xFF80u);                   /* 0x154856 move.w #$ff80,-(a7) */
        ret_pc = 0x00154866u;
    }
    push_long(m, r, r->a[0]);                       /* 0x15485A/74 move.l a0,-(a7) */
    push_word(m, r, y);                             /* 0x15485C/76 move.w d1,-(a7) */
    push_word(m, r, x);                             /* 0x15485E/78 move.w d0,-(a7) */
    push_long(m, r, ret_pc);                        /* 0x154860/7A jsr $14f494.l */
    if (Ea_14F494(m, r) < 0)
        return -1;
    r->a[7] += 12u;                                 /* 0x154866/80 lea.l $c(a7),a7 */
    r->a[7] += 4u;                                  /* 0x154884 rts */
    return 0;
}

/* 0x000C58: append one 8-byte record {d1.w, a0.l, d0.w} to the table at
 * 0x416000 (word count at 0x417240, capped at 0x30) and flag 0x417242 = 2.
 * D0 = 0 on success, -1 when the table is full; D1/D2/A0/A2 are restored. */
static void h_0C58(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d0v,
                   uint32_t d1v)
{
    uint16_t d2 = rd16(m, 0x00417240u);             /* 0x0C70 move.w $417240.l,d2 */
    uint32_t a2;

    if ((int16_t)d2 >= 0x30) {                      /* 0x0C76 cmpi.w #$30 / bge */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x0CAC moveq #$ff,d0 */
        r->a[7] += 4u;                              /* 0x0CAA rts */
        return;
    }
    a2 = 0x00416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x0C7C lsl.w #3 / 0x0C84 adda.w */
    wr16(m, a2, (uint16_t)d1v);                     /* 0x0C86 move.w d1,(a2) */
    wr32(m, a2 + 2u, a0);                           /* 0x0C88 move.l a0,$2(a2) */
    wr16(m, a2 + 6u, (uint16_t)d0v);                /* 0x0C8C move.w d0,$6(a2) */
    wr16(m, 0x00417242u, 2u);                       /* 0x0C90 move.w #$2,$417242.l */
    wr16(m, 0x00417240u, (uint16_t)(rd16(m, 0x00417240u) + 1u)); /* 0x0C98 */
    r->d[0] = 0u;                                   /* 0x0C9E moveq #$0,d0 */
    r->a[7] += 4u;                                  /* 0x0CAA rts */
}

/* 0x1548CE: queue the (0x1548EC, 0x51F8, 2) record. */
static void h_1548CE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 2u);                            /* 0x1548CE move.l #$2,-(a7) */
    push_long(m, r, 0x000051F8u);                   /* 0x1548D4 move.l #$51f8,-(a7) */
    push_long(m, r, 0x001548ECu);                   /* 0x1548DA move.l #$1548ec,-(a7) */
    push_long(m, r, 0x001548E6u);                   /* 0x1548E0 jsr $c58 */
    h_0C58(m, r, 0x001548ECu, 0x000051F8u, 2u);
    r->a[7] += 12u;                                 /* 0x1548E6 lea.l $c(a7),a7 */
    r->a[7] += 4u;                                  /* 0x1548EA rts */
}

int Ea_1546D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t target;

    if (rd8(m, a5 - 0x6105u) & 0x01u) {             /* 0x1546D4 btst.b #$0 / beq */
        r->a[0] = a5 - 0x842u;                      /* 0x1546DC lea.l -$842(a5),a0 */
        push_long(m, r, 0x001546E4u);               /* 0x1546E0 bsr.w $154842 */
        if (h_154842(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[0] != 0u)                /* 0x1546E4 tst.w d0 / bne.w */
            goto switch_script;                     /* 0x1546E6 bne.w $154708 */
    }
    if (rd8(m, a5 - 0x6105u) & 0x02u) {             /* 0x1546EA btst.b #$1 / beq */
        r->a[0] = a5 + 0x9Au;                       /* 0x1546F2 lea.l $9a(a5),a0 */
        push_long(m, r, 0x001546FAu);               /* 0x1546F6 bsr.w $154842 */
        if (h_154842(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[0] != 0u)                /* 0x1546FA tst.w d0 / bne.w */
            goto switch_script;
    }
    push_long(m, r, 0x00154704u);                   /* 0x154700 bsr.w $1548ce */
    h_1548CE(m, r);
    goto dispatch;                                  /* 0x154704 bra.w $15471c */

switch_script:
    wr32(m, a4 + 0x1Cu, 0x00154510u);               /* 0x154708 move.l #$154510,$1c(a4) */
    r->a[0] = a4 + 0x34u;                           /* 0x154710 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                   /* 0x154714 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                        /* 0x154718 clr.w $44(a4) */

dispatch:
    /* 0x15471C jmp $3aa0.l: 0x3AA0 jmp (*(A4+0x14)), which holds 0x3AA6 --
     * 0x3AA6 jmp (*(A4+0x18)) -- the actor's per-frame handler 0x154790. */
    target = rd32(m, a4 + 0x14u);
    r->a[0] = target;
    for (unsigned hop = 0; hop < 4u && target == 0x00003AA6u; ++hop) {
        target = rd32(m, a4 + 0x18u);
        r->a[0] = target;
    }
    if (target == 0x00154790u)
        return Ea_154790(m, r);                     /* tail jump; pops caller's PC */
    return -1;                                      /* per-frame handler not decompiled */
}
