/* ROM 0x0AF322: re-seat the object at A4 on the level (0x004466), then tail
 * dispatch through the object's handler pointers:
 *
 *   0AF322  jsr  $4466.w          ; floor/platform snap: A4+0xBE..0xC6 + Y nudge
 *   0AF326  jmp  $3FDE.w          ; 0x003FDE = jmp ([$14,A4]) -> 0x3FE4
 *                                 ; 0x003FE4 = jmp ([$18,A4]) -> 0x0AF456
 *
 * 0x004466 (static below) reads the object's own x/y (A4+0x46 / A4+0x4A), asks
 * 0x0BD9F2 for the platform record under it, saves the four record words at
 * A4+0xC0..0xC6, nudges the long Y at A4+0x4A by +0x18000 or -$10000 when the
 * floor found differs from it, and widens the record with a downward
 * (0x00456E -> 0x0BDB38) and an upward (0x004590 -> 0x0BDD0E) probe.
 *
 * 0x0AF326 is a tail jump, not a call: nothing is pushed, so the step's own rts
 * pops our caller's return address (A7 = entry SP + 4) and the registers it
 * leaves are what the caller sees.  A5 = 0x408000; A4 is the object base. */
#include "ea_auto.h"

/* ---- 0x004466: floor/platform snap for the object at A4 ------------------
 *   004466  d0 = $46(a4) ; d1 = $4a(a4) ; addi.w #0,d0 ; addi.w #-8,d1
 *   004476  jsr $0BD9F2      -> found Y in D0, record pointer in A0
 *   00447C  $be(a4) = d0 ; $c0..$c6(a4) = (a0)..$6(a0)
 *   004496  d0 != $4a(a4) -> nudge the long at +0x4A (+$18000 / -$10000)
 *   0044B0  push d0 ; bsr $456E (probe down) ; keep the larger +0xC0
 *   0044C2  bsr $4590 (probe up) ; keep the smaller +0xC2
 *   0044D0  pop d0 ; rts
 * The probes save D2-D4/A1-A2 themselves, so only D0/D1/A0/A1 and the Work
 * RAM writes survive.  0x0044D4 rts. */
static void ea_obj_ground_snap(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t found;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));       /* 0x004466 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));       /* 0x00446A */
    /* 0x00446E addi.w #$0,d0 only sets flags. */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0xFFF8u)); /* 0x004472 */

    push_long(m, r, 0x00447Cu);                               /* 0x004476 jsr */
    Ea_0BD9F2(m, r);                              /* found Y in D0, ptr in A0 */

    found = (uint16_t)r->d[0];
    wr16(m, a4 + 0x00BEu, found);                             /* 0x00447C */
    a0 = r->a[0];
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x0u));                /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x2u));                /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x4u));                /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, a0 + 0x6u));                /* 0x004490 */

    if ((int16_t)found != (int16_t)rd16(m, a4 + 0x004Au)) {   /* 0x004496 */
        if ((int16_t)found < (int16_t)rd16(m, a4 + 0x004Au))  /* 0x00449C */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x10000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x18000u); /* 0x00449E */
    }

    push_long(m, r, r->d[0]);                                 /* 0x0044B0 */
    push_long(m, r, 0x0044B8u);                               /* 0x0044B4 bsr */
    Ea_00456E(m, r);                              /* probe down: D0 Y, A0 record */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u))
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);             /* 0x0044BE */

    push_long(m, r, 0x0044C6u);                               /* 0x0044C2 bsr */
    Ea_004590(m, r);                              /* probe up:   D0 Y, A0 record */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u))
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);             /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                               /* 0x0044D0 */
    r->a[7] += 4u;
}                                                             /* 0x0044D4 rts */

/* ---- 0x004CB0: footstep for the sub-record at A4+4 ----------------------
 *   004CB0  movem.l d0/a0,-(a7)
 *   004CB4  a0 = $4(a4) ; btst.b #0,$11(a0) -> rts if clear
 *   004CC2  #1 ? $4D58 (or $4D68 when $10(a0) bit3) : $4D50 (or $4D60)
 *   004D14  ++word at A5-$60B2, wrap at 4, d0 = word at A0+d0*2
 *   004D2E  push d0 ; jsr $2F3A ; lea 2(a7),a7
 *   004D3A  movem.l (a7)+,d0/a0 ; rts
 * Called from 0x0AF4B4 by jsr; the movem save/restore is modelled, the rts is
 * the caller's (it pushes no return address for this helper). */
static void ea_footstep_4CB0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0;
    uint16_t d0;

    push_long(m, r, r->a[0]);                                 /* 0x004CB0 movem.l */
    push_long(m, r, r->d[0]);

    a0 = rd32(m, a4 + 0x0004u);                               /* 0x004CB4 */
    if ((rd8(m, a0 + 0x0011u) & 0x01u) == 0u) {               /* 0x004CB8 beq */
        goto restore;                                         /* 0x004CF6 */
    }
    if ((rd8(m, a0 + 0x0011u) & 0x02u) == 0u) {               /* 0x004CC2 bne */
        a0 = 0x00004D50u;                                     /* 0x004CCA lea */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)             /* 0x004CD0 */
            a0 = 0x00004D60u;                                 /* 0x004CD8 */
    } else {
        a0 = 0x00004D58u;                                     /* 0x004CE0 lea */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)             /* 0x004CE6 */
            a0 = 0x00004D68u;                                 /* 0x004CEE */
    }

    wr16(m, a5 - 0x60B2u, (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u)); /* 0x004D14 */
    d0 = rd16(m, a5 - 0x60B2u);                               /* 0x004D18 */
    if ((int16_t)d0 >= 4) {                                   /* 0x004D1C cmpi.w #4 */
        d0 = 0u;                                              /* 0x004D24 */
        wr16(m, a5 - 0x60B2u, 0u);                            /* 0x004D26 */
    }
    d0 = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2));  /* 0x004D2A */
    r->d[0] = set_word(r->d[0], d0);
    push_word(m, r, d0);                                      /* 0x004D2E */
    push_long(m, r, 0x004D36u);                               /* 0x004D30 jsr */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                            /* 0x004D36 lea 2(a7),a7 */

restore:
    r->d[0] = rd32(m, r->a[7]);                               /* 0x004D3A movem.l */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
}                                                             /* 0x004D3E rts */

/* ---- 0x0AF456: behaviour step reached through A4+0x18 -------------------
 *   0AF456  tst.w $cc(a4) ; beq ; subq.w #1,$cc(a4)
 *   0AF460  jsr $49F2 -> D0/D1 verdict
 *   0AF464  d0 == 0 -> one footstep (below) ; d0 < 0 or d1 >= $20 -> leave
 *   0AF470  leave needs $5e(a4){11:1} set and {1:1} clear, else footstep
 *   0AF480  leave: script $AF880, A4+$20 = A4+$34, clr.w $44(a4)
 *   0AF498  footstep: needs $56(a4) >= 0 and $10(*(A4+4)) != 0, then
 *           0x4A50, 0x4CB0, move.l #$28000,$64(a4), fold the Y step in
 *           $54(a4) into +$4A, play sound $6D, script $AF520[D0]
 *   0AF51C  jmp $3FEA.w  (every arm ends there)
 * Returns < 0 when a callee is not decompiled. */
static int ea_step_af456(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd16(m, a4 + 0x00CCu) != 0u)                          /* 0x0AF456 */
        wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u)); /* 0x0AF45C */

    push_long(m, r, 0x0AF464u);                               /* 0x0AF460 jsr */
    Ea_0049F2(m, r);
    if ((uint16_t)r->d[0] == 0u)                              /* 0x0AF464 tst/beq */
        goto footstep;
    if ((int16_t)(uint16_t)r->d[0] < 0)                       /* 0x0AF468 blt */
        goto leave;
    if ((int16_t)(uint16_t)r->d[1] < 0x20)                    /* 0x0AF46A blt */
        goto footstep;

leave:
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {            /* 0x0AF470 {11:1} */
        if ((rd16(m, a4 + 0x005Eu) & 0x4000u) == 0u)          /* 0x0AF478 {1:1} */
            goto footstep;
    }
    wr32(m, a4 + 0x001Cu, 0x000AF880u);                       /* 0x0AF480 */
    r->a[0] = a4 + 0x0034u;                                   /* 0x0AF488 lea */
    wr32(m, a4 + 0x0020u, r->a[0]);                           /* 0x0AF48C */
    wr16(m, a4 + 0x0044u, 0u);                                /* 0x0AF490 */
    return 0;                                                 /* 0x0AF494 bra $af51c */

footstep:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)                   /* 0x0AF498 blt */
        return 0;
    a0 = rd32(m, a4 + 0x0004u);                               /* 0x0AF4A0 */
    if (rd16(m, a0 + 0x0010u) == 0u)                          /* 0x0AF4A4 beq */
        return 0;
    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* 0x0AF4AC */

    push_long(m, r, 0x0AF4B4u);                               /* 0x0AF4B0 jsr */
    if (Ea_004A50(m, r) < 0)
        return -1;
    ea_footstep_4CB0(m, r);                                   /* 0x0AF4B4 jsr $4cb0 */
    a0 = r->a[0];

    r->d[0] = set_word(r->d[0], 2u);                          /* 0x0AF4B8 moveq #2 */
    wr32(m, a4 + 0x0064u, 0x00028000u);                       /* 0x0AF4BA */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0054u));       /* 0x0AF4C2 */
    wr16(m, a4 + 0x0054u, 0x000Au);                           /* 0x0AF4C6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x000Au)); /* 0x0AF4CC */
    wr16(m, a4 + 0x004Au,                                    /* 0x0AF4D0 */
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[1]));
    r->d[1] = set_word(r->d[1], rd8(m, a0 + 0x0010u));        /* 0x0AF4D4 move.b */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1)); /* 0x0AF4D8 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 1u)); /* 0x0AF4DA */
    if ((uint16_t)r->d[1] != 0u)                              /* 0x0AF4DE beq */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0AF4E0 */
    wr16(m, a0 + 0x0010u, 0u);                                /* 0x0AF4E2 clr.w */
    wr16(m, a4 + 0x0056u, 0xFFFFu);                           /* 0x0AF4E6 */
    wr16(m, a4 + 0x005Eu,                                     /* 0x0AF4EC bfset {0:1} */
         (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x8000u));
    push_word(m, r, 0x006Du);                                 /* 0x0AF4F2 */
    push_long(m, r, 0x0AF4FCu);                               /* 0x0AF4F6 jsr */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                            /* 0x0AF4FC lea 2(a7),a7 */
    wr16(m, a4 + 0x0062u, (uint16_t)r->d[0]);                 /* 0x0AF500 */
    /* 0x0AF504 move.l $af520(pc,d0.w),d0: PC base is the extension word at
     * 0x0AF506, so the table starts at 0x0AF520 and the index is scaled by 4. */
    r->d[0] = rd32(m, 0x000AF520u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
    wr32(m, a4 + 0x001Cu, r->d[0]);                           /* 0x0AF50C */
    r->a[0] = a4 + 0x0034u;                                   /* 0x0AF510 lea */
    wr32(m, a4 + 0x0020u, r->a[0]);                           /* 0x0AF514 */
    wr16(m, a4 + 0x0044u, 0u);                                /* 0x0AF518 clr.w */
    return 0;                                                 /* 0x0AF51C jmp $3fea */
}

/* The A4 handler ladder behind 0x3FDE: 0x3FD8 -> +0x10, 0x3FDE -> +0x14,
 * 0x3FE4 -> +0x18, and the step entries 0x3FEA (0x3FF4 + re-arm at 0x3FB6),
 * 0x3FF4 (the physics/sprite body) and 0x3FF0 (clr.l (a4) ; rts, kill).  A
 * tail jump pushes no return address: the step's rts pops the caller's PC. */
static int ea_tail_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                                /* jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x0010u);
            break;
        case 0x00003FDEu:                                /* jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x0014u);
            break;
        case 0x00003FE4u:                                /* jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x0018u);
            break;
        case 0x0000AF456u:                               /* behaviour step */
            if (ea_step_af456(m, r) < 0)
                return -1;
            t = 0x00003FEAu;                             /* 0x0AF51C jmp $3fea.w */
            break;
        case 0x00003FEAu:                                /* bsr $3FF4 ; bra $3FB6 */
            return Ea_003FEA(m, r);
        case 0x00003FF4u:
            return Ea_003FF4(m, r);
        case 0x00003FF0u:
            return Ea_003FF0(m, r);                      /* clr.l (a4) ; rts */
        default:
            return -1;                                   /* handler not decompiled */
        }
    }
    return -1;
}

int Ea_0AF322(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0AF326u);                              /* 0x0AF322 jsr */
    ea_obj_ground_snap(m, r);

    if (ea_tail_dispatch(m, r, 0x00003FDEu) < 0)              /* 0x0AF326 jmp */
        return -1;
    r->a[7] = sp + 4u;      /* the step's rts pops the caller's return address */
    return 0;
}
