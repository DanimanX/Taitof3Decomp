/* ROM 0x0AF03C: the shared branch tail of the object step that starts at
 * 0x0AEFBA (Ghidra split it off as a 4-byte "function" because the PC was
 * executed there):
 *
 *   0AF03C  blt.b  $af05e         ; the 0x0BD546 floor probe left D0 = 0
 *   0AF03E  bra.b  $af05a
 *   0AF05A  add.l  d2,$46(a4)     ; integrate the step into the position long
 *   0AF05E  jmp    $3fd8.w        ; = jmp ([$10,a4]); 0x3FDE -> ([$14,a4]);
 *                                 ;   0x3FE4 -> ([$18,a4]) -> object body
 *
 * The body it tail-jumps into is the 0x0AF456 walker (0x49F2 sector gate,
 * footstep hand-off 0x4A50/0x4CB0, script 0x0AF520[D0]) or the 0x0AF266 ride
 * step; both finish in the shared 0x003FEA epilogue (0x003FF4 draw record,
 * then park 0x3FBE at +0).  D0 is 0 after 0x0BD546 in every captured frame,
 * so N is clear and the 0x0AF03C branch always falls through (CCR is not part
 * of the register capture, so the taken arm cannot be modelled). */
#include "ea_auto.h"

/* ---- 0x00004CB0: footstep id for the sub-record at *(A4+4) -------------
 * Saves D0/A0 (movem.l d0/a0), so both survive.  A0 now holds 0x4D50/0x4D58
 * or the +0x10 variant 0x4D60/0x4D68 picked by bit 3; a per-slot counter at
 * A5-0x60B2 walks 0..3 and the word table entry is queued through 0x2F3A. */
static void h_4CB0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0_in = r->a[0];
    const uint32_t d0_in = r->d[0];
    uint32_t a0 = rd32(m, r->a[4] + 0x0004u);
    uint16_t d0;

    if ((rd8(m, a0 + 0x0011u) & 0x01u) == 0u)      /* 0x004CB8 btst.b #0 */
        return;                                    /* 0x004CBE beq $4cf6 */
    if ((rd8(m, a0 + 0x0011u) & 0x02u) != 0u) {    /* 0x004CC2 btst.b #1 */
        a0 = 0x00004D58u;                          /* 0x004CE0 lea $4d58(pc),a0 */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)
            a0 = 0x00004D68u;                      /* 0x004CEE */
    } else {
        a0 = 0x00004D50u;                          /* 0x004CCA lea $4d50(pc),a0 */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)
            a0 = 0x00004D60u;                      /* 0x004CD8 */
    }

    wr16(m, a5 - 0x60B2u, (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u)); /* 0x004D14 */
    d0 = rd16(m, a5 - 0x60B2u);                    /* 0x004D18 */
    if ((int16_t)d0 >= 4) {                        /* 0x004D1C cmpi.w #4 ; blt */
        d0 = 0u;                                   /* 0x004D24 moveq #0,d0 */
        wr16(m, a5 - 0x60B2u, 0u);                 /* 0x004D26 */
    }
    d0 = rd16(m, a0 + (uint32_t)((int16_t)d0 * 2)); /* 0x004D2A move.w (a0,d0.w*2) */
    push_word(m, r, d0);                           /* 0x004D2E move.w d0,-(a7) */
    push_long(m, r, 0x00004D36u);                  /* 0x004D30 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x004D36 lea 2(a7),a7 */
    r->d[0] = d0_in;                               /* 0x004D3A movem.l (a7)+,d0/a0 */
    r->a[0] = a0_in;
}

/* ---- 0x003FEA: bsr 0x3FF4, then the 0x3FB6 epilogue -------------------- */
static void h_3FEA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00003FEEu);                  /* 0x003FEA bsr.w $3ff4 */
    (void)Ea_003FF4(m, r);                         /* 0x003FF4 draw record */
    r->a[6] = 0x00003FBEu;                         /* 0x003FB6 lea $3fbe(pc),a6 */
    wr32(m, r->a[4] + 0x0000u, 0x00003FBEu);       /* 0x003FBA move.l a6,(a4) */
}

/* ---- 0x0AF456: the walker body the dispatch words land in -------------- */
static void h_AF456(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd16(m, a4 + 0x00CCu) != 0u)               /* 0x0AF456 tst.w/beq */
        wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u)); /* 0x0AF45C */
    push_long(m, r, 0x000AF464u);                  /* 0x0AF460 jsr $49f2.w */
    Ea_0049F2(m, r);
    if ((uint16_t)r->d[0] == 0u)                   /* 0x0AF464 tst.w d0 ; beq */
        goto normal;
    if ((int16_t)(uint16_t)r->d[0] < 0)            /* 0x0AF468 blt */
        goto leave;
    if ((int16_t)(uint16_t)r->d[1] < 0x20)         /* 0x0AF46A cmpi.w #$20 ; blt */
        goto normal;

leave:                                             /* 0x0AF470 bftst $5e(a4) */
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {
        if ((rd16(m, a4 + 0x005Eu) & 0x4000u) == 0u)
            goto normal;                           /* 0x0AF47E beq $af498 */
    }
    wr32(m, a4 + 0x001Cu, 0x000AF880u);            /* 0x0AF480 */
    r->a[0] = a4 + 0x0034u;                        /* 0x0AF488 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x0AF48C */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x0AF490 */
    goto epilogue;                                 /* 0x0AF494 bra.w $af51c */

normal:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)        /* 0x0AF498 tst.w $56(a4) ; blt */
        goto epilogue;
    a0 = rd32(m, a4 + 0x0004u);                    /* 0x0AF4A0 movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x0010u) == 0u)               /* 0x0AF4A4 tst.w $10(a0) ; beq */
        goto epilogue;

    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* 0x0AF4AC */
    push_long(m, r, 0x000AF4B4u);                  /* 0x0AF4B0 jsr $4a50.w */
    (void)Ea_004A50(m, r);
    h_4CB0(m, r);                                  /* 0x0AF4B4 jsr $4cb0.w */

    r->d[0] = set_word(r->d[0], 2u);               /* 0x0AF4B8 moveq #$2,d0 */
    wr32(m, a4 + 0x0064u, 0x00028000u);            /* 0x0AF4BA */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0054u)); /* 0x0AF4C2 */
    wr16(m, a4 + 0x0054u, 0x000Au);                /* 0x0AF4C6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x000Au)); /* 0x0AF4CC */
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au)
                                     + (uint16_t)r->d[1])); /* 0x0AF4D0 */
    r->d[1] = set_word(r->d[1], rd8(m, a0 + 0x0010u)); /* 0x0AF4D4 move.b */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1)); /* 0x0AF4D8 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 1u)); /* 0x0AF4DA */
    if ((uint16_t)r->d[1] != 0u)                   /* 0x0AF4DE beq */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0AF4E0 */
    wr16(m, a0 + 0x0010u, 0u);                     /* 0x0AF4E2 clr.w $10(a0) */
    wr16(m, a4 + 0x0056u, 0xFFFFu);                /* 0x0AF4E6 */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x8000u)); /* 0x0AF4EC */
    push_word(m, r, 0x006Du);                      /* 0x0AF4F2 move.w #$6d,-(a7) */
    push_long(m, r, 0x000AF4FCu);                  /* 0x0AF4F6 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0AF4FC lea 2(a7),a7 */
    wr16(m, a4 + 0x0062u, (uint16_t)r->d[0]);      /* 0x0AF500 move.w d0,$62(a4) */
    r->d[0] = rd32(m, 0x000AF520u                   /* 0x0AF504 long table, d0.w*4 */
                   + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
    wr32(m, a4 + 0x001Cu, r->d[0]);                /* 0x0AF50C */
    r->a[0] = a4 + 0x0034u;                        /* 0x0AF510 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x0AF514 */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x0AF518 clr.w $44(a4) */

epilogue:
    h_3FEA(m, r);                                  /* 0x0AF51C jmp $3fea */
}

/* The A4 handler chain: 0x3FD8 -> *[A4+0x10], 0x3FDE -> *[A4+0x14],
 * 0x3FE4 -> *[A4+0x18]; 0x3FEA is the shared epilogue.  A tail jump pushes
 * no return address, so the final rts pops the caller's PC. */
static int tail_dispatch(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t t = 0x00003FD8u;

    for (unsigned hop = 0u; hop < 8u; ++hop) {
        switch (t) {
        case 0x00003FD8u:                          /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x0010u);
            break;
        case 0x00003FDEu:                          /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x0014u);
            break;
        case 0x00003FE4u:                          /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x0018u);
            break;
        case 0x00003FEAu:                          /* 0x003FEA bsr/bra epilogue */
            h_3FEA(m, r);
            return 0;
        case 0x00003FF4u:                          /* the physics body itself */
            push_long(m, r, 0x00003FB6u);
            (void)Ea_003FF4(m, r);
            return 0;
        case 0x000AF456u:                          /* the walker body */
            h_AF456(m, r);
            return 0;
        case 0x000AF266u:                          /* the ride step */
            return Ea_0AF266(m, r);
        default:
            return -1;                             /* body not decompiled */
        }
    }
    return -1;
}

int Ea_0AF03C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    int rc;

    /* 0x0AF03C blt.b / 0x0AF03E bra.b: D0 = 0 from the 0x0BD546 probe, so the
     * fall-through is taken; 0x0AF05A add.l d2,$46(a4).
     * The entry is the blt itself, so it branches on the CCR the caller left
     * (r->sr; a capture without the SR column leaves it 0 = fall through). */
    if (r->sr == 0u || (((r->sr >> 3) ^ (r->sr >> 1)) & 1u) == 0u)   /* blt: N ^ V */
        wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + r->d[2]);

    rc = tail_dispatch(m, r);                      /* 0x0AF05E jmp $3fd8.w */

    r->a[7] = sp + 4u;                             /* the tail body's rts */
    return rc;
}
