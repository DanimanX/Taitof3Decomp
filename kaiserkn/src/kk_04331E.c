/* ROM 0x04331E: generate randomized 12-stage tournament opponent order at A5+0x456E. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at A5-0x1E40 and return new value in D0. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[5] - 0x1E40u);                    /* 0x001FFA move.w -$1e40(a5),d0 */
    d0 ^= 0x9630u;                                                 /* 0x001FFE eori.w #$9630,d0 */
    d0 = (uint16_t)(d0 - 0x6553u);                                 /* 0x002002 subi.w #$6553,d0 */
    d0 = (uint16_t)((d0 << 2) | (d0 >> 14));                       /* 0x002006 rol.w #2,d0 */
    wr16(m, r->a[5] - 0x1E40u, d0);                                /* 0x002008 move.w d0,-$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

static int run(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w;
    uint32_t addr;

    if (r->pc == 0x00043334u) goto L_043334;
    push_long(m, r, 0x043322u);                                    /* 0x04331E jsr $1ffa.w */
    sKk_001FFA(m, r);
    r->d[0] &= 0x0000FFFFu;                                        /* 0x043322 andi.l #$ffff,d0 */
    {
        uint32_t q = r->d[0] / 9u;                                 /* 0x043328 divu.w #$9,d0 */
        uint32_t rem = r->d[0] % 9u;
        r->d[0] = (rem << 16) | (q & 0xFFFFu);
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x04332C swap d0 */
    w = (uint16_t)r->d[0];                                         /* 0x04332E cmpi.w #$9,d0 */
    if (w >= 9u) {                                                 /* 0x043332 bcs.b $43336 */
L_043334:
        r->d[0] = 0u;                                              /* 0x043334 moveq #0,d0 */
    }
    r->a[0] = r->a[5] + 0x456Eu;                                   /* 0x043336 lea.l $456e(a5),a0 */
    r->d[5] = 0u;                                                  /* 0x04333A moveq #0,d5 */
    addr = rd32(m, 0x03F1ACu + (uint32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x04333C move.w ([$03f1ac,pc,d0.w*4]),d1 */
    r->d[1] = set_word(r->d[1], rd16(m, addr));
    wr16(m, r->a[0], (uint16_t)r->d[1]);                           /* 0x043342 move.w d1,(a0)+ */
    r->a[0] += 2u;
    r->d[5] |= (1u << (r->d[0] & 31u));                            /* 0x043344 bset d0,d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);                /* 0x043346 move.w d1,d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));    /* 0x043348 add.w d1,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[2]));    /* 0x04334A add.w d2,d1 */
    r->a[1] = 0x0433A0u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x04334C lea.l $0433a0(pc,d1.w),a1 */
    r->d[7] = 2u;                                                  /* 0x043352 moveq #2,d7 */
    for (;;) {
        r->d[0] = 0u;                                              /* 0x043354 moveq #0,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1]);       /* 0x043356 move.b (a1)+,d0 */
        r->a[1] += 1u;
        wr16(m, r->a[0], (uint16_t)r->d[0]);                       /* 0x043358 move.w d0,(a0)+ */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], rd16(m, 0x03F32Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u)); /* 0x04335A move.w $03f32c(pc,d0.w*2),d0 */
        r->d[5] |= (1u << (r->d[0] & 31u));                        /* 0x043360 bset d0,d5 */
        w = (uint16_t)((uint16_t)r->d[7] - 1u);                    /* 0x043362 dbra d7,$43354 */
        r->d[7] = set_word(r->d[7], w);
        if (w == 0xFFFFu) {
            break;
        }
    }
    r->d[7] = 4u;                                                  /* 0x043366 moveq #4,d7 */
    for (;;) {
        push_long(m, r, 0x04336Cu);                                /* 0x043368 jsr $1ffa.w */
        sKk_001FFA(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x000Fu)); /* 0x04336C andi.w #$f,d0 */
        r->d[1] = 8u;                                              /* 0x043370 moveq #8,d1 */
        for (;;) {
            if ((r->d[5] & (1u << (r->d[1] & 31u))) == 0u) {       /* 0x043372 btst d1,d5; 0x043374 beq.b $4337e */
                w = (uint16_t)((uint16_t)r->d[0] - 1u);            /* 0x04337E subq.w #1,d0 */
                r->d[0] = set_word(r->d[0], w);
                if ((int16_t)w < 0) {                              /* 0x043380 bpl.b $43376 */
                    break;
                }
            }
            w = (uint16_t)((uint16_t)r->d[1] - 1u);                /* 0x043376 subq.w #1,d1 */
            r->d[1] = set_word(r->d[1], w);
            if ((int16_t)w < 0) {                                  /* 0x043378 bpl.b $43372 */
                r->d[1] = 8u;                                      /* 0x04337A moveq #8,d1 */
            }                                                      /* 0x04337C bra.b $43372 */
        }
        r->d[5] |= (1u << (r->d[1] & 31u));                        /* 0x043382 bset d1,d5 */
        addr = rd32(m, 0x03F1ACu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u); /* 0x043384 move.w ([$03f1ac,pc,d1.w*4]),(a0)+ */
        wr16(m, r->a[0], rd16(m, addr));
        r->a[0] += 2u;
        w = (uint16_t)((uint16_t)r->d[7] - 1u);                    /* 0x04338A dbra d7,$43368 */
        r->d[7] = set_word(r->d[7], w);
        if (w == 0xFFFFu) {
            break;
        }
    }
    wr16(m, r->a[0], 0x0008u);                                     /* 0x04338E move.w #8,(a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x0009u);                                     /* 0x043392 move.w #9,(a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x000Bu);                                     /* 0x043396 move.w #11,(a0) */
    wr16(m, r->a[5] + 0x45BCu, 0u);                                /* 0x04339A clr.w $45bc(a5) */
    r->a[7] += 4u;                                                 /* 0x04339E rts */
    return 0;
}

/* The remainder of a division by 9 is never 9 or more: 0x043334 is entered directly, and pc is then where the rts returned to. */
int Kk_04331E(const f3mem_t *m, f3regs_t *r)
{
    const int direct = r->pc == 0x00043334u;
    const int rc = run(m, r);

    if (direct && rc == 0) r->pc = rd32(m, r->a[7] - 4u);
    return rc;
}
