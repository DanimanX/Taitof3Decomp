/* ROM 0x167C48: spawn one state-1 "elevator car" actor — stage state id 1 in
 * A4+0xD4, remap it through the 0x167CEC table to 0x1F, spawn the object with
 * 0x003E90 (which runs the 0x1F start script 0x0A7F48) and arm the new task
 * with the 0x003A4A script.  0x167C48 is one of 17 identical stubs
 * (0x167C48..0x167CA8) that only load D2 with a state id and fall into the
 * common body at 0x167CAC. */
#include "ea_auto.h"

static inline uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ---- 0x003F26: blank the 0x100 bytes of the block at A4 ----------------- */
static int h_zero(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4];                           /* 003F26 movea.l a4,a0 */
    uint32_t d1 = wset(r->d[1], 0u);                 /* 003F2C moveq #$0,d1 */
    uint32_t d2 = wset(r->d[2], 0x007Fu);            /* 003F28 move.w #$7f,d2 */

    do {                                             /* 003F2E move.w d1,(a0)+ */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d2 = wset(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 003F30 dbra d2 */
    } while ((uint16_t)d2 != 0xFFFFu);
    r->a[0] = a0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                   /* 003F34 rts */
    return 0;
}

/* ---- 0x003F06: recycle a block from the A5-0x60D2 free list ------------- */
static int h_alloc(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[5] - 0x60D2u);            /* 003F06 movea.l -$60d2(a5),a0 */
    if (r->a[0] >= 0x00401F90u) {                    /* 003F0A cmpa.l #$401f90,a0 */
        r->d[0] = 0u;                                /* 003F10 bcc.b $3f22 ; moveq #$0,d0 */
        r->a[7] += 4u;                               /* 003F24 rts */
        return 0;
    }
    r->a[4] = rd32(m, r->a[0]);                      /* 003F12 movea.l (a0),a4 */
    r->d[0] = r->a[4];                               /* 003F14 move.l a4,d0 */
    wr32(m, r->a[0], 0u);                            /* 003F16 clr.l (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[5] - 0x60D2u, r->a[0]);             /* 003F18 move.l a0,-$60d2(a5) */
    push_long(m, r, 0x00003F20u);                    /* 003F1C bsr.w $3f26 */
    if (h_zero(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 003F24 rts */
    return 0;
}

/* ---- 0x0A68FE: take a sprite block from the A5-0xAE8 free list ----------- */
static int h_sprite(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[5] - 0x0AE8u);            /* 0A68FE movea.l -$ae8(a5),a0 */
    if (r->a[0] >= 0x00407518u) {                    /* 0A6902 cmpa.l #$407518,a0 */
        r->d[0] = 0u;                                /* 0A6908 bcc.b $a6936 ; moveq #$0,d0 */
        r->a[7] += 4u;                               /* 0A6938 rts */
        return 0;
    }
    r->a[1] = rd32(m, r->a[0]);                      /* 0A690A movea.l (a0),a1 */
    r->d[0] = r->a[1];                               /* 0A690C move.l a1,d0 */
    wr32(m, r->a[0], 0u);                            /* 0A690E clr.l (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[5] - 0x0AE8u, r->a[0]);             /* 0A6910 */
    wr32(m, r->a[4] + 0x04u, r->a[1]);               /* 0A6914 move.l a1,$4(a4) */
    wr16(m, r->a[1] + 0x00u, 0u);                    /* 0A6918 clr.w (a1) */
    wr16(m, r->a[1] + 0x08u, 0u);                    /* 0A691A clr.w $8(a1) */
    wr16(m, r->a[1] + 0x04u, 0u);                    /* 0A691E clr.w $4(a1) */
    wr16(m, r->a[1] + 0x0Cu, 0u);                    /* 0A6922 clr.w $c(a1) */
    wr16(m, r->a[1] + 0x10u, 0u);                    /* 0A6926 clr.w $10(a1) */
    wr8(m, r->a[1] + 0x12u, 0xFFu);                  /* 0A692A move.b #$ff,$12(a1) */
    wr8(m, r->a[1] + 0x13u, 0u);                     /* 0A6930 clr.b $13(a1) */
    r->a[7] += 4u;                                   /* 0A6938 rts */
    return 0;
}

/* ---- 0x004D70: arm the freshly spawned object's handlers ---------------- */
static int h_arm(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);                /* 004D70 */
    wr32(m, a4 + 0x10u, 0x00003FDEu);                /* 004D78 */
    wr32(m, a4 + 0x14u, 0x00003FE4u);                /* 004D80 */
    wr32(m, a4 + 0x18u, 0x00003FEAu);                /* 004D88 */
    wr16(m, a4 + 0x70u, 0u);                         /* 004D90 */
    wr16(m, a4 + 0x72u, 0u);                         /* 004D94 */
    wr16(m, a4 + 0x74u, 0u);                         /* 004D98 */
    wr16(m, a4 + 0x76u, 0u);                         /* 004D9C */
    wr16(m, a4 + 0x78u, 0u);                         /* 004DA0 */
    r->a[7] += 4u;                                   /* 004DA4 rts */
    return 0;
}

/* ---- 0x003F92: count the live spawned objects and arm the new task ------ */
static int h_tail(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0) {          /* 003F92 tst.w ; 003F96 blt */
        wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u)); /* 003FA2 addq */
    } else {
        uint32_t d2 = wset(r->d[2], rd16(m, a5 - 0x60D6u));           /* 003F98 */
        d2 = wset(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 - 0x60D4u))); /* 003F9C sub.w */
        r->d[2] = d2;
    }
    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u));    /* 003FA6 addq */
    push_long(m, r, 0x00003FAEu);                    /* 003FAA jsr $4d70.w */
    if (h_arm(m, r) < 0)
        return -1;
    r->a[0] = a4 + 0x34u;                            /* 003FAE lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                    /* 003FB2 move.l a0,$20(a4) */
    r->a[6] = 0x00003FBEu;                           /* 003FB6 lea $3fbe(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                    /* 003FBA move.l a6,(a4) */
    r->a[7] += 4u;                                   /* 003FBC rts */
    return 0;
}

/* ---- 0x0A7F48: start script of id 0x1F (table 0x0A62A2[0x1E]) ----------
 * Sets the "thrown" flag bits, forces the frame word $5A to 2 and joins the
 * shared script body at 0x0A7F5A. */
static int h_script_1F(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t w;

    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u)); /* 0A7F48 bfset {14:1} */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x10u)); /* 0A7F4E bfset {11:1} */
    wr16(m, a4 + 0x5Au, 2u);                                    /* 0A7F54 move.w #$2,$5a(a4) */

    /* 0A7F5A bfclr {1:1} ; 0A7F60 {0:1} ; 0A7F66 {2:1} ; 0A7F6C {12:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x80u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x20u));
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) & ~0x08u));
    wr16(m, a4 + 0x8Cu, 0u);                                    /* 0A7F72 */
    wr16(m, a4 + 0x90u, 0u);                                    /* 0A7F76 */
    wr16(m, a4 + 0x94u, 0u);                                    /* 0A7F7A */

    /* 0A7F7E bftst {11:1} ; 0A7F84 bne.b $a7fa4 -- clear only if nothing set it */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) == 0u) {
        /* 0A7F86 jsr $1338.l ; 0A7F8C andi.w #$f,d0 ; 0A7F90 beq.b $a7f9e */
        push_long(m, r, 0x000A7F8Cu);
        if (Ea_001338(m, r) < 0)
            return -1;
        d0 = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu));
        r->d[0] = d0;
        if ((uint16_t)d0 != 0u) {
            /* 0A7F92 addq.w #$1,-$ad2(a5) ; 0A7F96 andi.w #$f,-$ad2(a5) ;
             * 0A7F9C bne.b $a7fa4 */
            wr16(m, a5 - 0x0AD2u, (uint16_t)(rd16(m, a5 - 0x0AD2u) + 1u));
            w = (uint16_t)(rd16(m, a5 - 0x0AD2u) & 0x000Fu);
            wr16(m, a5 - 0x0AD2u, w);
            if (w != 0u)
                goto L_A7FA4;
        }
        wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u)); /* 0A7F9E bfset {14:1} */
    }

L_A7FA4:
    wr16(m, a4 + 0x56u, 0xFFFFu);                    /* 0A7FA4 move.w #$ffff,$56(a4) */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u) {        /* 0A7FAA bftst {11:1} */
        d0 = 0x000A8D8Au;                            /* 0A7FB2 */
    } else {
        /* 0A7FBA addi.w #$fff0,$46(a4) ; 0A7FC0 move.l #$a8d66,d0 ;
         * 0A7FC6 bftst {14:1} ; 0A7FCC beq.b $a7fd4 */
        wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + 0xFFF0u));
        d0 = 0x000A8D66u;
        if ((rd8(m, a4 + 0x5Fu) & 0x02u) != 0u)
            d0 = 0x000A8D78u;                        /* 0A7FCE */
    }
    wr32(m, a4 + 0x1Cu, d0);                         /* 0A7FD4 move.l d0,$1c(a4) */
    return h_tail(m, r);                             /* 0A7FD8 jmp $3f92.l */
}

/* ---- 0x003E90: spawn the object staged at A5-0x60C0..-0x60C6 ----------- */
static int h_spawn(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a4, d1;

    push_movem(m, r, 0x1706u);                       /* 003E90 movem.l d1-d2/a0-a2/a4 */
    push_long(m, r, 0x00003E98u);                    /* 003E94 bsr.w $3f06 */
    if (h_alloc(m, r) < 0)
        return -1;
    if (r->d[0] == 0u)                               /* 003E98 tst.l d0 ; 003E9A beq.w */
        goto L_003F00;

    push_long(m, r, 0x00003EA4u);                    /* 003E9E jsr $a68fe.l */
    if (h_sprite(m, r) < 0)
        return -1;
    if (r->d[0] == 0u)                               /* 003EA4 tst.l d0 ; 003EA6 beq.w */
        goto L_003F00;

    a4 = r->a[4];
    wr32(m, a4 + 0x38u, 0u);                         /* 003EAA move.l #$0,$38(a4) */
    d1 = rd32(m, a5 - 0x60BAu);                      /* 003EB2 move.l -$60ba(a5),d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                  /* 003EB6 bne.b $3ebc */
        wr32(m, a5 - 0x60BEu, a4);                   /* 003EB8 move.l a4,-$60be(a5) */
    }
    wr32(m, a5 - 0x60BAu, a4);                       /* 003EBC move.l a4,-$60ba(a5) */
    wr32(m, a4 + 0x34u, d1);                         /* 003EC0 move.l d1,$34(a4) */
    if (d1 != 0u) {                                  /* 003EC4 beq.b $3ecc */
        r->a[0] = d1;                                /* 003EC6 movea.l d1,a0 */
        wr32(m, d1 + 0x38u, a4);                     /* 003EC8 move.l a4,$38(a0) */
    }
    /* 003ECC move.w -$60c6(a5),$46(a4) ; 003ED2 -$60c4(a5) -> $4a(a4) ;
     * 003ED8 -$60c0(a5) -> $5c(a4) */
    wr16(m, a4 + 0x46u, rd16(m, a5 - 0x60C6u));
    wr16(m, a4 + 0x4Au, rd16(m, a5 - 0x60C4u));
    wr16(m, a4 + 0x5Cu, rd16(m, a5 - 0x60C0u));
    /* 003EDE move.w -$60c2(a5),d1 ; 003EE2 move.w d1,$5a(a4) ;
     * 003EE6 subq.w #$1,d1 ; 003EE8 lea.l $a62a2.l,a0 ;
     * 003EEE lsl.w #$2,d1 ; 003EF0 movea.l (a0,d1.w),a1 */
    d1 = wset(r->d[1], rd16(m, a5 - 0x60C2u));
    r->d[1] = d1;
    wr16(m, a4 + 0x5Au, (uint16_t)d1);
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u));
    d1 = wset(d1, (uint16_t)((uint16_t)d1 << 2));
    r->d[1] = d1;
    r->a[0] = 0x000A62A2u;
    r->a[1] = rd32(m, 0x000A62A2u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1);
    /* 003EF4 move.l a4,d0 ; 003EF6 movem.l d0,-(a7) ; 003EFA jsr (a1) */
    r->d[0] = a4;
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00003EFCu);
    if ((uint16_t)d1 != 0x0078u)                     /* only id 0x1F is decompiled */
        return -1;
    if (h_script_1F(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                      /* 003EFC movem.l (a7)+,d0 */
    r->a[7] += 4u;

L_003F00:
    r->d[1] = rd32(m, r->a[7] + 0u);                 /* 003F00 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                   /* 003F04 rts */
    return 0;
}

/* ---- 0x003A4A: arm the task's per-frame script chain (tail jmp) -------- */
static void h_task_arm(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);                /* 003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);                /* 003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);                /* 003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);                /* 003A62 */
    r->a[0] = a4 + 0x34u;                            /* 003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                    /* 003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                           /* 003A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                    /* 003A76 move.l a6,(a4) */
}

int Ea_167C48(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d2 = wset(r->d[2], 0x0001u);            /* 167C48 move.w #$1,d2 */
    uint32_t d0, d1;

    /* 167C4C bra.b $167cac */
    wr16(m, a4 + 0xD4u, (uint16_t)d2);               /* 167CAC move.w d2,$d4(a4) */
    /* 167CB0 move.w $167cec(pc,d2.w*8),d2 : 8-byte records, field 0 */
    d2 = wset(d2, rd16(m, 0x167CECu + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 8u));
    r->d[2] = d2;

    d0 = wset(r->d[0], rd16(m, a4 + 0x46u));         /* 167CB8 move.w $46(a4),d0 */
    d1 = wset(r->d[1], rd16(m, a4 + 0x4Au));         /* 167CBC move.w $4a(a4),d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a5 - 0x60C6u, (uint16_t)d0);             /* 167CC0 move.w d0,-$60c6(a5) */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);             /* 167CC4 move.w d1,-$60c4(a5) */
    wr16(m, a5 - 0x60C2u, (uint16_t)d2);             /* 167CC8 move.w d2,-$60c2(a5) */

    push_long(m, r, 0x00167CD2u);                    /* 167CCC jsr $3e90 */
    if (h_spawn(m, r) < 0)
        return -1;

    a4 = r->a[4];
    wr32(m, a4 + 0x1Cu, 0x00167DBCu);                /* 167CD2 move.l #$167dbc,$1c(a4) */
    r->a[0] = a4 + 0x34u;                            /* 167CDA lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                    /* 167CDE move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                         /* 167CE2 clr.w $44(a4) */

    h_task_arm(m, r);                                /* 167CE6 jmp $3a4a */

    r->d[2] = d2;                                    /* d2 survives the spawn */
    r->a[7] = sp + 4u;                               /* 0x003A78 rts pops the caller's PC */
    return 0;
}
