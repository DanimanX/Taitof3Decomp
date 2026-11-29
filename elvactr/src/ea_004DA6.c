/* ROM 0x004DA6: refresh the actor's map probe and box columns (0x004466),
 * flip bit 0 of A4+0xB5, then hand control to the step body parked in the
 * object's 0x3FDE handler slots:
 *
 *   004DA6  jsr $4466(pc)
 *   004DAA  bchg.b #$0,$b5(a4)
 *   004DB0  jmp $3fde.w          ; 0x3FDE = jmp ([$14,a4])
 *                                ; 0x3FE4 = jmp ([$18,a4])
 *
 * In the capture the slot pair is 0x3FE4 / 0x0AF456, so the chain ends in the
 * walker body 0x0AF456 (sector gate 0x0049F2, ground-contact hand-off) whose
 * last jump is 0x3FEA: bsr 0x3FF4 (queue the 18-byte sprite record) and the
 * shared 0x3FB6 re-arm (A6 = 0x3FBE, the same value parked at (A4), rts).
 * The 0x3FEA rts pops the caller's return address, so a7 ends at entry SP + 4.
 * 0x004466 is inlined; 0x0BD9F2 / 0x00456E / 0x004590 / 0x003FF4 / 0x0049F2 /
 * 0x004A50 / 0x002F3A come from ea_auto.h. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep its upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* word operand sign-extended to a 32-bit delta (adda.w / Dn.w*2 / disp16). */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* bfset/bfextu on memory: the field is counted from the MSB of the byte at the
 * adjusted address ({2:1} at A5+0x30EE = bit 5 of that byte). */
static void bfset_mem(const f3mem_t *m, uint32_t ea, unsigned off, unsigned width)
{
    uint32_t d;

    ea += off / 8u;
    off %= 8u;
    d = rd32(m, ea);
    d |= (0xFFFFFFFFu << (32u - width)) >> off;
    wr32(m, ea, d);
}

static int bftst_mem(const f3mem_t *m, uint32_t ea, unsigned off, unsigned width)
{
    ea += off / 8u;
    off %= 8u;
    return (rd32(m, ea) & ((0xFFFFFFFFu << (32u - width)) >> off)) != 0u;
}

/* ---- callee 0x004466: probe the map at the actor's own cell, keep the box
 * columns of the record found, and step the +0x4A row long toward the probe
 * row (down one 0x10000 unit, up 0x18000) when the two disagree. 0x00456E /
 * 0x004590 leave their key in D0.w and their record in A0. ------------------ */
static int h_004466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t key;

    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x004466 move.w $46(a4),d0 */
    r->d[1] = wset(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x00446A move.w $4a(a4),d1 */
    /* 0x00446E addi.w #$0,d0 -- value unchanged, only the flags move */
    r->d[1] = wset(r->d[1], (uint16_t)(r->d[1] + 0xFFF8u)); /* 0x004472 addi.w #$fff8 */

    push_long(m, r, 0x00447Cu);                  /* 0x004476 jsr $0bd9f2.l */
    if (Ea_0BD9F2(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);    /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0u)); /* 0x004480 move.w (a0),$c0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x2u)); /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x4u)); /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 0x6u)); /* 0x004490 */

    key = (uint16_t)r->d[0];
    if (key != rd16(m, a4 + 0x004Au)) {           /* 0x004496 cmp.w $4a(a4),d0 ; beq */
        if ((int16_t)key < (int16_t)rd16(m, a4 + 0x004Au))
            wr32(m, a4 + 0x004Au,
                 rd32(m, a4 + 0x004Au) - 0x10000u); /* 0x0044A8 subi.l #$10000 */
        else
            wr32(m, a4 + 0x004Au,
                 rd32(m, a4 + 0x004Au) + 0x18000u); /* 0x00449E addi.l #$18000 */
    }

    push_long(m, r, r->d[0]);                    /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                  /* 0x0044B4 bsr.w $456e */
    if (Ea_00456E(m, r) < 0)
        return -1;
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u))
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]); /* 0x0044BE move.w d0,$c0(a4) */

    push_long(m, r, 0x0044C6u);                  /* 0x0044C2 bsr.w $4590 */
    if (Ea_004590(m, r) < 0)
        return -1;
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u))
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]); /* 0x0044CC move.w d0,$c2(a4) */

    r->d[0] = rd32(m, r->a[7]);                  /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                               /* 0x0044D4 rts */
    return 0;
}

/* ---- callee 0x004CB0: play the object's owner footstep sound ------------ */
static void h_004CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0s = r->d[0], a0s = r->a[0];
    uint32_t tbl = 0u;
    uint16_t d0;

    r->a[7] -= 8u;                               /* 0x004CB0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, d0s);
    wr32(m, r->a[7] + 4u, a0s);

    a0 = rd32(m, r->a[4] + 0x04u);               /* 0x004CB4 movea.l $4(a4),a0 */
    if ((rd8(m, a0 + 0x11u) & 0x01u) == 0u)      /* 0x004CB8 btst.b #0 */
        goto done;
    if ((rd8(m, a0 + 0x11u) & 0x02u) != 0u) {    /* 0x004CC2 btst.b #1 ; bne */
        tbl = 0x00004D58u;                       /* 0x004CE0 lea $4d58(pc),a0 */
        if ((rd8(m, tbl + 0x10u) & 0x08u) == 0u)  /* 0x004CE6 btst.b #3,$10(a0) */
            goto tail;
        tbl = 0x00004D68u;                       /* 0x004CEE */
    } else {
        tbl = 0x00004D50u;                       /* 0x004CCA */
        if ((rd8(m, tbl + 0x10u) & 0x08u) == 0u)  /* 0x004CD0 */
            goto tail;
        tbl = 0x00004D60u;                       /* 0x004CD8 */
    }

tail:
    d0 = (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u); /* 0x004D14 addq.w #1 */
    wr16(m, a5 - 0x60B2u, d0);
    if ((int16_t)d0 >= 4) {                      /* 0x004D1C cmpi.w #4 ; blt */
        d0 = 0u;                                 /* 0x004D24 moveq #0 */
        wr16(m, a5 - 0x60B2u, 0u);               /* 0x004D26 */
    }
    d0 = rd16(m, tbl + sx16(d0) * 2u);           /* 0x004D2A move.w (a0,d0.w*2),d0 */
    push_word(m, r, d0);                         /* 0x004D2E move.w d0,-(a7) */
    push_long(m, r, 0x004D36u);                  /* 0x004D30 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                               /* 0x004D36 lea 2(a7),a7 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);             /* 0x004D3A movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                               /* 0x004D3E rts */
}

/* ---- callee 0x0AF456: the walker step body the dispatch words land in. The
 * sector gate 0x0049F2 picks the next task body or the ground-contact block;
 * every exit finishes through the shared 0x3FEA epilogue -------------------- */
static int h_0AF456(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0, d1 = r->d[1];

    d0 = wset(r->d[0], rd16(m, a4 + 0x00CCu));    /* 0x0AF456 move.w $cc(a4),d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 != 0u) {                     /* 0x0AF45A beq.b $af460 */
        d0 = wset(d0, (uint16_t)((uint16_t)d0 - 1u));
        wr16(m, a4 + 0x00CCu, (uint16_t)d0);      /* 0x0AF45C subq.w #1,$cc(a4) */
        r->d[0] = d0;
    }

    push_long(m, r, 0x0AF460u);                   /* 0x0AF460 jsr $49f2.w */
    if (Ea_0049F2(m, r) < 0)
        return -1;
    d0 = r->d[0];                                 /* the sector gate's key stays in d0 */
    d1 = r->d[1];
    if ((int16_t)(uint16_t)r->d[0] == 0)          /* 0x0AF466 tst.w ; beq */
        goto no_move;
    if ((int16_t)(uint16_t)r->d[0] < 0)           /* 0x0AF468 blt */
        goto check_bits;
    if ((int16_t)(uint16_t)r->d[1] < 0x20)        /* 0x0AF46E cmpi.w #$20 ; blt */
        goto no_move;

check_bits:
    /* 0x0AF470 bftst $5e(a4){11:1} ; beq $af480 ; 0x0AF478 {1:1} ; beq $af498 */
    if (bftst_mem(m, a4 + 0x5Eu, 11, 1) && !bftst_mem(m, a4 + 0x5Eu, 1, 1))
        goto no_move;
    wr32(m, a4 + 0x001Cu, 0x000AF880u);           /* 0x0AF480 move.l #$af880,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                       /* 0x0AF488 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);               /* 0x0AF48C move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                    /* 0x0AF490 clr.w $44(a4) */
    goto tail;

no_move:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)       /* 0x0AF498 tst.w ; blt */
        goto tail;
    a0 = rd32(m, a4 + 0x0004u);                   /* 0x0AF4A0 movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x0010u) == 0u)              /* 0x0AF4A4 tst.w ; beq */
        goto tail;

    /* 0x0AF4AC: the pad is pressed -- run the ground-contact hand-off. */
    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* subq.w #1 */
    push_long(m, r, 0x0AF4B4u);                   /* 0x0AF4B0 jsr $4a50.w */
    if (Ea_004A50(m, r) < 0)
        return -1;
    push_long(m, r, 0x0AF4B8u);                   /* 0x0AF4B4 jsr $4cb0.w */
    h_004CB0(m, r);

    d0 = 2u;                                      /* 0x0AF4B8 moveq #2,d0 */
    wr32(m, a4 + 0x0064u, 0x00028000u);           /* 0x0AF4BA */
    d1 = wset(r->d[1], rd16(m, a4 + 0x0054u));    /* 0x0AF4C2 move.w $54(a4),d1 */
    wr16(m, a4 + 0x0054u, 0x000Au);               /* 0x0AF4C6 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x0Au)); /* 0x0AF4CC subi.w #$a */
    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)d1)); /* 0x0AF4D0 add.w */
    d1 = wset(d1, rd8(m, a0 + 0x0010u));          /* 0x0AF4D4 move.b $10(a0),d1 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 >> 1)); /* 0x0AF4D8 lsr.w #1 */
    d1 = wset(d1, (uint16_t)(d1 & 1u));           /* 0x0AF4DA andi.w #1 */
    if (d1 != 0u)                                 /* 0x0AF4DE beq */
        d0 = wset(d0, 3u);                        /* 0x0AF4E0 addq.w #1 */
    wr16(m, a0 + 0x0010u, 0u);                    /* 0x0AF4E2 clr.w $10(a0) */
    wr16(m, a4 + 0x0056u, 0xFFFFu);               /* 0x0AF4E6 */
    bfset_mem(m, a4 + 0x5Eu, 0, 1);               /* 0x0AF4EC bfset {0:1} */

    push_word(m, r, 0x006Du);                     /* 0x0AF4F2 move.w #$6d,-(a7) */
    push_long(m, r, 0x0AF4FCu);                   /* 0x0AF4F6 jsr $2f3a.l */
    if (Ea_002F3A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                /* 0x0AF4FC lea 2(a7),a7 */
    wr16(m, a4 + 0x0062u, (uint16_t)d0);          /* 0x0AF500 move.w d0,$62(a4) */
    d0 = rd32(m, 0x000AF520u + sx16((uint16_t)d0) * 4u); /* 0x0AF504 */
    wr32(m, a4 + 0x001Cu, d0);                    /* 0x0AF50C move.l d0,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                       /* 0x0AF510 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);               /* 0x0AF514 */
    wr16(m, a4 + 0x0044u, 0u);                    /* 0x0AF518 clr.w */

tail:
    /* 0x0AF51C jmp $3fea.w: 0x3FEA bsr.w $3ff4 ; 0x3FEE bra $3fb6 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x003FEEu);                   /* the bsr's return address */
    if (Ea_003FF4(m, r) < 0)
        return -1;
    r->a[6] = 0x003FBEu;                          /* 0x003FB6 lea.l $3fbe(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);               /* 0x003FBA move.l a6,(a4) */
    return 0;                                     /* 0x003FBC rts */
}

int Ea_004DA6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t entry_sp = r->a[7];
    uint32_t target = 0x003FDEu;

    push_long(m, r, 0x004DAAu);                  /* 0x004DA6 jsr $4466(pc) */
    if (h_004466(m, r) < 0)
        return -1;

    /* 0x004DAA bchg.b #$0,$b5(a4) */
    wr8(m, a4 + 0x00B5u, (uint8_t)(rd8(m, a4 + 0x00B5u) ^ 0x01u));

    /* 0x004DB0 jmp $3fde.w : 0x3FDE = jmp ([$14,a4]) ; 0x3FE4 = jmp ([$18,a4]) */
    for (unsigned hop = 0; hop < 4u; ++hop) {
        if (target == 0x003FDEu)
            target = rd32(m, a4 + 0x0014u);
        else if (target == 0x003FE4u)
            target = rd32(m, a4 + 0x0018u);
        else
            break;
    }

    switch (target) {
    case 0x003FEAu:                              /* 0x3FEA bsr.w $3ff4 ; bra $3fb6 */
        push_long(m, r, 0x003FEEu);
        if (Ea_003FF4(m, r) < 0)
            return -1;
        r->a[6] = 0x003FBEu;                     /* 0x003FB6 lea.l $3fbe(pc),a6 */
        wr32(m, a4 + 0x0000u, r->a[6]);          /* 0x003FBA move.l a6,(a4) */
        break;
    case 0x0AF456u:
        if (h_0AF456(m, r) < 0)
            return -1;
        break;
    case 0x003FF0u:                              /* 0x3FF0 clr.l (a4) ; rts */
        if (Ea_003FF0(m, r) < 0)
            return -1;
        break;
    case 0x0A8A7Au:
        if (Ea_0A8A7A(m, r) < 0)
            return -1;
        break;
    case 0x0A8BA4u:
        if (Ea_0A8BA4(m, r) < 0)
            return -1;
        break;
    default:
        return -1;                               /* handler not decompiled */
    }

    r->a[7] = entry_sp + 4u;                     /* the chain's final rts */
    return 0;
}
