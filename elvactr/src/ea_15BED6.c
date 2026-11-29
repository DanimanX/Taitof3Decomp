/* ROM 0x15BED6: step of the "elevator door" object at A4. When the door sprite
 * (+4 block, flags at +0x10) reports bit 4 or bit 6 it restarts the anim step
 * at 0x15BE34 and clears the +0x56 delay; otherwise it ticks the delay down.
 * Once the delay has run out it stages the door motion through 0x15033C, frees
 * the anim block (0xA6954) and finishes in the visibility test 0x14F2E0 and
 * the render step 0x3AAC. */
#include "ea_auto.h"

/* 0x15033C: add the per-door speed term to the object's A5+0x9A / A5-0x842
 * accumulator (+0x62): pick the ROM entry 0x783C[(type-0x101)] and double it
 * once when the floor tile under the object is walkable (0x15039A) and once
 * when the sprite block has bit 7 set. */
static int Sub_15039A(const f3mem_t *m, f3regs_t *r);

static void Sub_15033C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1, d1;
    uint16_t d0;

    r->a[7] -= 8u;                                 /* 0x15033C movem.l d0/a1,-(a7) */
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    a0 = rd32(m, a4 + 0x04u);                      /* 0x150340 movea.l $4(a4),a0 */
    a1 = a5 - 0x0842u;                             /* 0x150344 lea -$842(a5),a1 */
    if ((rd8(m, a0 + 0x10u) & 0x20u) == 0u) {      /* 0x150348 btst.b #5,$10(a0) */
        if ((rd8(m, a0 + 0x10u) & 0x08u) != 0u)    /* 0x150350 btst.b #3,$10(a0) */
            a1 = a5 + 0x009Au;                     /* 0x150358 lea $9a(a5),a1 */
        a0 = 0x0000783Cu;                          /* 0x15035C lea $783C.l,a0 */
        d0 = rd16(m, a4 + 0x005Au);                /* 0x150362/0x150364 */
        d0 = (uint16_t)(d0 - 0x0101u);             /* 0x150368 subi.w #$101,d0 */
        d1 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x15036C */
        d0 = rd16(m, a4 + 0x004Au);                /* 0x150370 move.w $4a(a4),d0 */
        push_long(m, r, a0);                       /* 0x150374 movem.l a0,-(a7) */
        push_long(m, r, 0x0015037Cu);              /* 0x150378 bsr $15039A */
        r->d[1] = d1;
        if (Sub_15039A(m, r))                      /* 0x150380 beq.b $150386 */
            d1 = d1 << 1;                          /* 0x150384 asl.l #1,d1 */
        a0 = rd32(m, r->a[7]);                     /* 0x15037C movem.l (a7)+,a0 */
        r->a[7] += 4u;
        if ((rd8(m, a0 + 0x10u) & 0x80u) != 0u)    /* 0x150386 btst.b #7,$10(a0) */
            d1 = d1 << 1;                          /* 0x15038E asl.l #1,d1 */
        wr32(m, a1 + 0x0062u,                      /* 0x150390 add.l d1,$62(a1) */
             rd32(m, a1 + 0x0062u) + d1);
        r->a[0] = a0;
        r->a[1] = a1;
        r->d[1] = d1;
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;                                 /* 0x150398 rts */
}

/* 0x15039A: is the floor tile under D0.w (relative to A5+0x1BC6, from the map
 * at A5+0x4A68) one of the walkable ids 0xBBBB / 0x0B0B? D0 = 0 (Z set) when
 * yes, 0xFFFFFFFF otherwise. */
static int Sub_15039A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0;

    r->a[7] += 4u;                                 /* the callee's rts pops its frame */
    if (rd16(m, a5 + 0x3790u) != 0u) {             /* 0x15039A tst.w $3790(a5) */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x1503BE moveq #$ff,d0 */
        return 0;
    }
    a0 = a5 + 0x4A68u;                             /* 0x1503A2 lea $4a68(a5),a0 */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)); /* 0x1503A6 sub.w */
    r->a[0] = a0;
    if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u) == 0xBBBBu) { /* 0x1503AA */
        r->d[0] = 0u;                              /* 0x1503C2 moveq #0,d0 */
        return 1;
    }
    if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u) == 0x0B0Bu) { /* 0x1503B4 */
        r->d[0] = 0u;
        return 1;
    }
    r->d[0] = 0xFFFFFFFFu;                         /* 0x1503BE moveq #$ff,d0 */
    return 0;
}

/* 0x0A6954: hand the anim block at A4+4 back to the A5-0xAE8 free list. */
static void Sub_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);             /* 0x0A6954 move.l $4(a4),d0 */

    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0A6958 beq.b $A6974 */
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u) - 4u;      /* 0x0A695C/0x0A6960 */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 clr.b $13(a1) */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C move.l #0,$4(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

int Ea_15BED6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int z;

    if ((int16_t)rd16(m, a4 + 0x0096u) == 0) {     /* 0x15BED6 tst.w $96(a4) */
        z = 1;
        goto L15BF28;                              /* 0x15BEDA beq.w $15BF28 */
    }
    r->a[0] = rd32(m, a4 + 0x0004u);               /* 0x15BEDE movea.l $4(a4),a0 */
    if (r->a[0] == 0u) {                           /* 0x15BEE2 tst.l a0 */
        z = 1;
        goto L15BF28;
    }
    if ((int16_t)rd16(m, r->a[0] + 0x0010u) == 0) { /* 0x15BEE8 tst.w $10(a0) */
        z = 1;
        goto L15BF28;
    }
    if ((rd8(m, r->a[0] + 0x0010u) & 0x10u) != 0u ||   /* 0x15BEF0 btst.b #4 */
        (rd8(m, r->a[0] + 0x0010u) & 0x40u) != 0u) {   /* 0x15BEFA btst.b #6 */
        wr32(m, a4 + 0x001Cu, 0x0015BE34u);        /* 0x15BF0C */
        r->a[0] = a4 + 0x0034u;                    /* 0x15BF14 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);            /* 0x15BF18 */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x15BF1C */
        wr16(m, a4 + 0x0056u, 0u);                 /* 0x15BF20 */
        r->d[0] = 1u;                              /* 0x15BF26 moveq #1,d0 */
        z = 0;
    } else {
        wr16(m, a4 + 0x0056u,                      /* 0x15BF04 subq.w #1,$56(a4) */
             (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
        r->d[0] = 0u;                              /* 0x15BF08 moveq #0,d0 */
        z = 1;
    }

L15BF28:
    if (!z)
        goto L15BF68;                              /* 0x15BF28 bne.w $15BF68 */

    if ((int16_t)rd16(m, a4 + 0x0056u) > 0)        /* 0x15BF2C tst.w $56(a4) */
        goto L15BF5C;                              /* 0x15BF30 bgt.w $15BF5C */

    push_long(m, r, 0x0015BF3Au);                  /* 0x15BF34 jsr $15033C */
    Sub_15033C(m, r);
    push_long(m, r, 0x0015BF40u);                  /* 0x15BF3A jsr $A6954 */
    Sub_0A6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                     /* 0x15BF40 move.l #0,$4(a4) */
    wr32(m, a4 + 0x001Cu, 0x0015BD88u);            /* 0x15BF48 */
    r->a[0] = a4 + 0x0034u;                        /* 0x15BF50 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x15BF54 */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x15BF58 */

L15BF5C:
    push_long(m, r, 0x0015BF62u);                  /* 0x15BF5C jsr $14F2E0 */
    Ea_14F2E0(m, r);
    Ea_003AAC(m, r);                               /* 0x15BF62 jmp $3AAC (tail) */
    return 0;

L15BF68:
    push_long(m, r, 0x0015BF6Eu);                  /* 0x15BF68 jsr $15033C */
    Sub_15033C(m, r);
    push_long(m, r, 0x0015BF74u);                  /* 0x15BF6E jsr $A6954 */
    Sub_0A6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                     /* 0x15BF74 move.l #0,$4(a4) */
    push_long(m, r, 0x0015BF82u);                  /* 0x15BF7C jsr $14F2E0 */
    Ea_14F2E0(m, r);
    Ea_003AAC(m, r);                               /* 0x15BF82 jmp $3AAC (tail) */
    return 0;
}
