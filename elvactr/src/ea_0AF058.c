/* ROM 0x0AF058: one-step handler of a "walking" object -- shift its +0x46 long
 * (the +0x46 word plus the +0x48 sub-position) by D2 unless the incoming CCR
 * says "less than", then tail-jump into the shared handler dispatch
 * 0x003FD8 -> ([$10,A4]) -> ([$14,A4]) -> ([$18,A4]); this object's +0x18 slot
 * holds its behaviour step 0x0AF456, which ends at 0x003FEA (bsr 0x003FF4 then
 * lea $3fbe(pc),a6 ; move.l a6,(a4) ; rts).
 *
 *   0AF058  blt.b $af05e          ; taken when N != V (signed less)
 *   0AF05A  add.l d2,$46(a4)      ; 32-bit: a borrow also moves +0x48
 *   0AF05E  jmp $3fd8.w           ; tail jump: no return address is pushed
 *
 * The entry is `jmp ([$c,a4])` from the 0x003FBE loop right after
 * `subq.w #1,$44(a4)` (0x003FCE), so the blt N/V are that countdown's (0/0 for
 * any counter but 0x8000): the subtract runs. A plain function capture carries
 * no SR, so r->sr is 0 there -- same verdict -- and the CCR of a caller that
 * does supply it is still honoured. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep its upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x004CB0: footstep table pick for the sub-record at A4+4. Plays the sound id
 * table[-$60b2(a5) mod 4] through 0x002F3A. Entered by jsr; its own
 * `movem.l d0/a0,-(a7)` / `movem.l (a7)+,d0/a0` pair restores D0 and A0, so
 * only the sound call and the -$60b2(a5) counter are visible. */
static void s_4cb0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    const uint32_t d0_saved = r->d[0], a0_saved = r->a[0];
    uint32_t a0 = rd32(m, a4 + 0x0004u);           /* 0x004CB4 movea.l $4(a4),a0 */
    uint16_t d0;

    if ((rd8(m, a0 + 0x0011u) & 0x01u) == 0u)      /* 0x004CB8 btst.b #$0,$11(a0) */
        goto done;                                 /* 0x004CBE beq.w $4cf6 */

    if ((rd8(m, a0 + 0x0011u) & 0x02u) != 0u) {    /* 0x004CC2 btst.b #$1 */
        a0 = 0x00004D58u;                          /* 0x004CE0 lea $4d58(pc),a0 */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)  /* 0x004CE6 btst.b #$3 */
            a0 = 0x00004D68u;                      /* 0x004CEE lea $4d68(pc),a0 */
    } else {
        a0 = 0x00004D50u;                          /* 0x004CCA lea $4d50(pc),a0 */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)  /* 0x004CD0 btst.b #$3 */
            a0 = 0x00004D60u;                      /* 0x004CD8 lea $4d60(pc),a0 */
    }

    wr16(m, a5 - 0x60B2u, (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u)); /* 0x004D14 */
    d0 = rd16(m, a5 - 0x60B2u);                    /* 0x004D18 move.w -$60b2(a5),d0 */
    if ((int16_t)d0 >= 4) {                        /* 0x004D1C cmpi.w #$4 ; blt */
        d0 = 0u;                                   /* 0x004D24 moveq #$0,d0 */
        wr16(m, a5 - 0x60B2u, 0u);                 /* 0x004D26 */
    }
    d0 = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x004D2A (a0,d0.w*2) */
    push_word(m, r, d0);                           /* 0x004D2E move.w d0,-(a7) */
    push_long(m, r, 0x00004D36u);                  /* 0x004D30 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x004D36 lea $2(a7),a7 */

done:
    r->d[0] = d0_saved;                            /* 0x004D3A movem.l (a7)+,d0/a0 */
    r->a[0] = a0_saved;
    r->a[7] += 4u;                                 /* 0x004D3E rts */
}

/* 0x004A50 is already accepted as Ea_004A50 (it pops the return address). */

/* 0x003FEA: bsr 0x003FF4 (the sprite/physics body, which pops the pushed
 * return address), then 0x003FB6 lea $3fbe(pc),a6 ; move.l a6,(a4) ; rts. */
static int s_3fea(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00003FEEu);                  /* 0x003FEA bsr.w $3ff4 */
    Ea_003FF4(m, r);

    r->a[6] = 0x00003FBEu;                         /* 0x003FB6 lea $3fbe(pc),a6 */
    wr32(m, r->a[4] + 0x0000u, r->a[6]);           /* 0x003FBA move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003FBC rts */
    return 0;
}

/* ROM 0x0AF456: behaviour step -- the probe 0x0049F2 decides whether the object
 * leaves (arm script 0x0AF880 at +0x1C) or plays one footstep and re-arms the
 * follow-up script from the long table at 0x0AF520 indexed by the sound
 * command 0x002F3A returned. Every arm ends at the 0x003FEA tail. */
static int s_af456(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x00CCu) != 0u)               /* 0x0AF456 tst.w / beq $af460 */
        wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u)); /* 0x0AF45C */

    push_long(m, r, 0x000AF464u);                  /* 0x0AF460 jsr $49f2.w */
    Ea_0049F2(m, r);

    if ((int16_t)(uint16_t)r->d[0] == 0)           /* 0x0AF464 tst.w d0 / beq */
        goto normal;
    if ((int16_t)(uint16_t)r->d[0] < 0)            /* 0x0AF468 blt */
        goto leave;
    if ((int16_t)(uint16_t)r->d[1] < 0x20)         /* 0x0AF46A cmpi.w #$20,d1 ; blt */
        goto normal;

leave:
    /* 0x0AF470 bftst $5e(a4){11:1} ; 0x0AF476 beq $af480 ; then {1:1} */
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {
        if ((rd16(m, a4 + 0x005Eu) & 0x4000u) == 0u)
            goto normal;                           /* 0x0AF47E beq $af498 */
    }
    wr32(m, a4 + 0x001Cu, 0x000AF880u);            /* 0x0AF480 */
    r->a[0] = a4 + 0x0034u;                        /* 0x0AF488 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x0AF48C */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x0AF490 clr.w $44(a4) */
    return s_3fea(m, r);                           /* 0x0AF494 bra.w $af51c */

normal:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)        /* 0x0AF498 tst.w $56(a4) ; blt */
        return s_3fea(m, r);                       /* 0x0AF49C blt.w $af51c */

    r->a[0] = rd32(m, a4 + 0x0004u);               /* 0x0AF4A0 movea.l $4(a4),a0 */
    if (rd16(m, r->a[0] + 0x0010u) == 0u)          /* 0x0AF4A4 tst.w $10(a0) ; beq */
        return s_3fea(m, r);                       /* 0x0AF4A8 beq.w $af51c */

    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* 0x0AF4AC */

    push_long(m, r, 0x000AF4B4u);                  /* 0x0AF4B0 jsr $4a50.w */
    Ea_004A50(m, r);
    s_4cb0(m, r);                                  /* 0x0AF4B4 jsr $4cb0.w */

    r->d[0] = wset(r->d[0], 2u);                   /* 0x0AF4B8 moveq #$2,d0 */
    wr32(m, a4 + 0x0064u, 0x00028000u);            /* 0x0AF4BA move.l #$28000,$64(a4) */
    r->d[1] = wset(r->d[1], rd16(m, a4 + 0x0054u)); /* 0x0AF4C2 move.w $54(a4),d1 */
    wr16(m, a4 + 0x0054u, 0x000Au);                /* 0x0AF4C6 move.w #$a,$54(a4) */
    r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x000Au)); /* 0x0AF4CC subi.w */
    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[1])); /* 0x0AF4D0 add.w d1 */
    r->d[1] = wset(r->d[1], rd8(m, r->a[0] + 0x0010u)); /* 0x0AF4D4 move.b $10(a0),d1 */
    r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1)); /* 0x0AF4D8 lsr.w #1 */
    r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] & 1u)); /* 0x0AF4DA andi.w #1 */
    if ((uint16_t)r->d[1] != 0u)                   /* 0x0AF4DE beq $af4e2 */
        r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0AF4E0 addq.w */
    wr16(m, r->a[0] + 0x0010u, 0u);                /* 0x0AF4E2 clr.w $10(a0) */
    wr16(m, a4 + 0x0056u, 0xFFFFu);                /* 0x0AF4E6 move.w #$ffff,$56(a4) */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x8000u)); /* 0x0AF4EC */

    push_word(m, r, 0x006Du);                      /* 0x0AF4F2 move.w #$6d,-(a7) */
    push_long(m, r, 0x000AF4FCu);                  /* 0x0AF4F6 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0AF4FC lea $2(a7),a7 */

    wr16(m, a4 + 0x0062u, (uint16_t)r->d[0]);      /* 0x0AF500 move.w d0,$62(a4) */
    /* 0x0AF504 move.l $af520(pc,d0.w),d0: ext word at 0x0AF506, base 0x0AF520,
     * D0.w index sign-extended and scaled by 4. */
    {
        int16_t idx = (int16_t)(uint16_t)r->d[0];

        r->d[0] = rd32(m, 0x000AF520u + (uint32_t)(idx * 4));
    }
    wr32(m, a4 + 0x001Cu, r->d[0]);                /* 0x0AF50C */
    r->a[0] = a4 + 0x0034u;                        /* 0x0AF510 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x0AF514 */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x0AF518 clr.w $44(a4) */
    return s_3fea(m, r);                           /* 0x0AF51C jmp $3fea.w */
}

/* 0x003FD8 / 0x003FDE / 0x003FE4: the object's handler dispatch, each slot a
 * plain `jmp ([d16,a4])`. A tail jump pushes no return address, so the final
 * body's rts pops the caller's PC. */
static int tail_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                           /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x0010u);
            break;
        case 0x00003FDEu:                           /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x0014u);
            break;
        case 0x00003FE4u:                           /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x0018u);
            break;
        case 0x0000AF456u:
            return s_af456(m, r);                   /* this object's behaviour step */
        case 0x00003FEAu:
            return Ea_003FEA(m, r);                 /* 0x003FEA bsr $3ff4 ; bra $3fb6 */
        case 0x00003FF4u:
            return Ea_003FF4(m, r);                 /* the sprite/physics body */
        case 0x00003FF0u:
            return Ea_003FF0(m, r);                 /* 0x003FF0 clr.l (a4) ; rts */
        default:
            return -1;                              /* handler not decompiled */
        }
    }
    return -1;
}

static int ea_0af058_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint16_t ccr = (uint16_t)(r->sr & 0xFFu);

    /* 0x0AF058 blt.b $af05e: skip the add when N == V */
    if (((ccr & 0x08u) != 0u) == ((ccr & 0x02u) != 0u)) {
        wr32(m, a4 + 0x0046u,                       /* 0x0AF05A add.l d2,$46(a4) */
             rd32(m, a4 + 0x0046u) + r->d[2]);
    }

    return tail_dispatch(m, r, 0x00003FD8u);        /* 0x0AF05E jmp $3fd8.w */
}

/* 0x0AF058 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0AF058(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0af058_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
