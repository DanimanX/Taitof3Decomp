/* ROM 0x0C3D90: spawn an impact effect and consume the source hit count. */
#include "ea_auto.h"

/* 0x004D70-style object prologue shared by the initialisers: 0x003A4A installs
 * the four handler slots, arms +0x20 at +0x34 and the 0x3A7A script loop, then
 * rts's back to the caller of the initialiser. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

/* 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x0039C0: pop an object block off the A5-0x60EE pool and clear it with
 * 0x0039E0. D0 = the block (A4 points at it), 0 when the pool is exhausted. */
static void s_39c0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = rd32(m, a5 - 0x60EEu);               /* 0x0039C0 */
    if (r->a[0] < 0x00403090u) {                   /* 0x0039C4 cmpa.l #$403090,a0 */
        r->a[4] = rd32(m, r->a[0]);                /* 0x0039CC movea.l (a0),a4 */
        r->d[0] = r->a[4];                         /* 0x0039CE move.l a4,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0039D0 clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x60EEu, r->a[0]);            /* 0x0039D2 */
        push_long(m, r, 0x0039DAu);                /* 0x0039D6 bsr.w $39e0 */
        (void)Ea_0039E0(m, r);
    } else {
        r->d[0] = 0u;                              /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0039DE rts */
}

/* 0x0A68FE: pop an anim block off the A5-0xAE8 free list, hang it on A4+4 and
 * clear it. D0 = the block, 0 when the list is exhausted. */
static void s_a68fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    r->a[0] = rd32(m, a5 - 0x0AE8u);               /* 0x0A68FE */
    if (r->a[0] < 0x00407518u) {                   /* 0x0A6902 cmpa.l #$407518,a0 */
        r->a[1] = rd32(m, r->a[0]);                /* 0x0A690A movea.l (a0),a1 */
        r->d[0] = r->a[1];                         /* 0x0A690C move.l a1,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0A690E clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6910 */
        wr32(m, a4 + 0x0004u, r->a[1]);            /* 0x0A6914 */
        wr16(m, r->a[1] + 0x00u, 0u);              /* 0x0A6918 clr.w (a1) */
        wr16(m, r->a[1] + 0x08u, 0u);              /* 0x0A691A */
        wr16(m, r->a[1] + 0x04u, 0u);              /* 0x0A691E */
        wr16(m, r->a[1] + 0x0Cu, 0u);              /* 0x0A6922 */
        wr16(m, r->a[1] + 0x10u, 0u);              /* 0x0A6926 */
        wr8(m, r->a[1] + 0x12u, 0xFFu);            /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                              /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0A6938 rts */
}

/* 0x1641B0: initialize the impact object from the staged record. */
static void init_impact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    r->d[0] = rd32(m, a5 + 0x4DF0u);
    if (r->d[0] != 0x4077BEu)
        wr16(m, a4 + 0xCCu, 1u);

    /* 0x1641C4: mirror the horizontal offset and velocity. */
    if (rd16(m, a5 + 0x4DEEu) == 0u) {
        wr16(m, a4 + 0x46u, rd16(m, a4 + 0x46u) - 14u);
        wr16(m, a4 + 0x52u, 30u);
        wr8(m, a4 + 0xADu, rd8(m, a4 + 0xADu) | 1u);
    } else {
        wr16(m, a4 + 0x46u, rd16(m, a4 + 0x46u) + 14u);
        wr16(m, a4 + 0x52u, 0xFFE0u);
        wr8(m, a4 + 0xADu, rd8(m, a4 + 0xADu) & ~1u);
    }
    /* 0x1641F4: release the animation block and choose the script. */
    wr16(m, a4 + 0x5Eu, 0u);
    wr16(m, a4 + 0x4Eu, 2u);
    push_long(m, r, 0x164204u);
    s_a6954(m, r);
    wr32(m, a4 + 4u, 0u);
    if (rd16(m, a5 + 0x4DECu) != 0u) {
        wr16(m, a4 + 0x54u, 0x20u);
        wr16(m, a4 + 0x4Au, rd16(m, a4 + 0x4Au) - 8u);
        wr32(m, a4 + 0x1Cu, 0x16438Au);
    } else {
        wr16(m, a4 + 0x54u, 0u);
        wr16(m, a4 + 0x4Au, rd16(m, a4 + 0x4Au) + 10u);
        wr32(m, a4 + 0x1Cu, 0x164350u);
    }
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);
    s_3a4a(m, r);                                  /* 0x164256 tail jump */
}

static void spawn_impact(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, a4;
    uint16_t type;

    /* 0x00393C movem.l d1-d2/a0-a2/a4,-(a7) */
    push_movem(m, r, 0x1706u);

    push_long(m, r, 0x003944u);                    /* 0x003940 bsr.w $39c0 */
    s_39c0(m, r);
    push_long(m, r, r->d[0]);                      /* 0x003944 movem.l d0,-(a7) */

    if (r->d[0] != 0u) {                           /* 0x003948 tst.l d0 ; beq.b $39b6 */
        push_long(m, r, 0x003952u);                /* 0x00394C jsr $a68fe.l */
        s_a68fe(m, r);
        if (r->d[0] != 0u) {                       /* 0x003952 tst.l d0 ; beq.b $39b6 */
            a4 = r->a[4];
            /* 0x003956 addq.w #$1,-$60f0(a5) */
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));
            wr32(m, a4 + 0x0038u, 0u);             /* 0x00395A */
            /* 0x003962 move.l -$60e2(a5),d1 ; 0x003966 bne.b $396c */
            d1 = rd32(m, a5 - 0x60E2u);
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);         /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);             /* 0x00396C */
            wr32(m, a4 + 0x0034u, d1);             /* 0x003970 */
            if (d1 != 0u) {                        /* 0x003974 beq.b $397c */
                r->a[0] = d1;                      /* 0x003976 movea.l d1,a0 */
                wr32(m, d1 + 0x0038u, a4);         /* 0x003978 */
            }
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
            wr16(m, a4 + 0x00D2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */

            /* 0x003994 move.w -$60c2(a5),d1 ; 0x003998 move.w d1,$5a(a4) */
            type = rd16(m, a5 - 0x60C2u);
            d1 = set_word(r->d[1], type);
            r->d[1] = d1;
            wr16(m, a4 + 0x005Au, (uint16_t)d1);
            /* 0x00399C subq.w #$1,d1 ; 0x00399E andi.w #$ff,d1 */
            d1 = set_word(d1, (uint16_t)(((uint16_t)d1 - 1u) & 0x00FFu));
            r->d[1] = d1;
            /* 0x0039A2 lea.l $a6352.l,a0 ; 0x0039A8 movea.l (a0,d1.w*4),a1 */
            r->a[0] = 0x000A6352u;
            r->a[1] = rd32(m, 0x000A6352u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u);
            /* 0x0039AC movem.l d0,-(a7) ; 0x0039B0 jsr (a1) ; 0x0039B2 movem.l (a7)+,d0 */
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x0039B2u);
            /* The staged ID is 0x118, whose ROM handler is 0x1641B0. */
            init_impact(m, r);
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0039B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* 24 saved + RTS */
}

/* 0x14FD1A: publish the impact arguments and spawn type 0x118. */
static void stage_impact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_movem(m, r, 0x0107u);
    uint32_t sp = r->a[7];
    r->d[0] = set_word(r->d[0], rd16(m, sp + 0x14u));
    r->d[1] = set_word(r->d[1], rd16(m, sp + 0x16u));
    wr16(m, a5 + 0x4DEEu, rd16(m, sp + 0x18u));
    wr16(m, a5 + 0x4DECu, rd16(m, sp + 0x1Au));
    wr32(m, a5 + 0x4DF0u, rd32(m, sp + 0x1Cu));
    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x118u);
    push_long(m, r, 0x14FD4Cu);
    spawn_impact(m, r);

    /* 0x14FD4C: restore the saved registers and return. */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 20u;
}

int Ea_0C3D90(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0C3D90: require an active hit and template bit 12 at +0x20. */
    uint32_t a4 = r->a[4];
    if (rd16(m, a4 + 0x80u) == 0u ||
        (rd8(m, rd32(m, a4 + 0x9Cu) + 0x21u) & 8u) == 0u) {
        r->d[0] = 0u;
        r->a[7] += 4u;                            /* 0x0C3DF4 */
        return 0;
    }

    /* 0x0C3DA6: fetch, mirror and offset the template coordinates. */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x6Au));
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, 5u);
    push_long(m, r, rd32(m, a4 + 0x9Cu));
    push_long(m, r, 0x0C3DBAu);
    (void)Ea_0BFA46(m, r);
    uint16_t x = rd16(m, r->a[7]);
    uint16_t y = rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
    r->d[2] ^= 1u;
    r->d[0] = set_word(r->d[0], x + rd16(m, a4 + 0xA0u));
    r->d[1] = set_word(r->d[1], y + rd16(m, a4 + 0xA4u));

    /* 0x0C3DCC: spawn the effect, then decrement the hit count. */
    push_long(m, r, a4);
    push_word(m, r, 1u);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x0C3DDEu);
    stage_impact(m, r);
    r->a[7] += 12u;
    uint16_t count = rd16(m, a4 + 0xB4u);
    wr16(m, a4 + 0xB4u, count - 1u);               /* 0x0C3DE2 */
    if ((int16_t)count <= 1) {
        wr16(m, a4 + 0xB4u, 0u);
        wr16(m, a4 + 0xB2u, 0u);
    }
    r->d[0] = 0xFFFFFFFFu;                         /* 0x0C3DF0 */
    r->a[7] += 4u;
    return 0;
}
