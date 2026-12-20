/* ROM 0x03A03E: CPU AI main loop for character index 13; resets task stack, handles hitstun/wait yields via 0x02A8A2, and dispatches reactive AI actions via 0x03A7F6 -> 0x03A9A4. */
#include "kk_auto.h"

static int yield_03A03E(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02A8A2: yield one task frame via jsr $A86. */
static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    return yield_03A03E(m, r, 0x0001u, 0x0002A8AAu);               /* 0x02A8A2..0x02A8A6 */
}

/* ROM 0x03A684: pick wait count 1..4 via PRNG and enter 0x02AB1E (yields 1 frame). */
static int sKk_03A684(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0003A688u);                                  /* 0x03A684 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 3u) + 1u));  /* 0x03A688..0x03A68C andi.w #$3,d0 ; addq.w #$1,d0 */
    r->pc = 0x02AB1Eu;                                             /* 0x03A68E jmp $2ab1e.l */
    return Kk_02AB1E(m, r);
}

/* ROM 0x03A9A4: dispatch action code D1 via jump table 0x03A9BE after 0x03A7F6 matches. */
static int sKk_03A9A4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, off;
    uint32_t target;

    wr32(m, r->a[2] + 0x100u, 0x0003A9A0u);                        /* 0x03A9A4 move.l #$3a9a0,$100(a2) */
    d1w = (uint16_t)(0u - (uint16_t)r->d[1]);                      /* 0x03A9AC neg.w d1 */
    off = rd16(m, 0x0003A9BEu + (uint32_t)(int32_t)(int16_t)d1w * 2u); /* 0x03A9AE move.w $3a9be(pc,d1.w*2),d1 */
    r->d[1] = set_word(r->d[1], off);
    target = 0x0003A9BEu + (uint32_t)(int32_t)(int16_t)off;
    push_long(m, r, 0x0003A9BAu);                                  /* 0x03A9B6 jsr $3a9be(pc,d1.w) */
    if (target == 0x0003B49Au) {
        push_long(m, r, 0x0003B49Eu);                              /* 0x03B49A jsr $3a684(pc) */
        return sKk_03A684(m, r);
    }
    /* 0x03A9B6 other targets (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x03A7F6: check reactive AI condition; on match rts directly into 0x03A9A4 pushed by pea. */
static int sKk_03A7F6_cont(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t v5c = (int16_t)rd16(m, a3 + 0x5Cu);

    if (rd16(m, a2 + 0x11Eu) == 0u && v5c != 1 && v5c != 6 && v5c != 7 &&
        v5c != 8 && v5c != 3 && v5c != 4 && v5c != 9 && v5c != 10 &&
        v5c != 12 && v5c != 13 &&
        !(v5c == 1 && (uint16_t)rd16(m, a3 + 0x62u) < 0x28u) &&
        !((uint16_t)d2w <= 0xA0u &&
          (int16_t)rd16(m, a3 + 0x58u) >= 0x1C &&
          (int16_t)rd16(m, a3 + 0x58u) <= 0x1F) &&
        (int16_t)d2w >= 0 && (uint16_t)d2w <= 0x44u) {
        /* 0x03A8F6..0x03A906: tst.w d2 ; bmi ; cmpi.w #$44,d2 ; bhi ; move.w #$fff4,d1 ; moveq #$0,d0 ; rts -> 0x03A9A4 */
        r->d[1] = 0xFFF4u;
        r->d[0] = 0u;
        return sKk_03A9A4(m, r);
    }
    /* 0x03A7F6 other branches (no capture reaches it yet, not counted) */
    return -1;
}

int Kk_03A03E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x03A03Eu: goto L_03A03E;
    default: return -1;
    }

L_03A03E:
    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x03A03E movea.l $120(a2),a7 */
    wr32(m, a2 + 0x100u, 0x0003A7F6u);                             /* 0x03A042 move.l #$3a7f6,$100(a2) */
    goto L_03A052;                                                 /* 0x03A04A bra.b $3a052 */

L_03A04C:
    push_long(m, r, 0x0003A052u);                                  /* 0x03A04C jsr $2a8a2.l */
    return sKk_02A8A2_yield(m, r);

L_03A052:
    if ((r->d[7] & (1u << 29)) != 0u) {                            /* 0x03A052..0x03A056 btst.l #$1d,d7 ; bne.b $3a04c */
        goto L_03A04C;
    }
    if ((r->d[7] & (1u << 31)) != 0u) {                            /* 0x03A058..0x03A05C btst.l #$1f,d7 ; bne.b $3a04c */
        goto L_03A04C;
    }
    if ((r->d[2] & 0x8000u) != 0u) {                               /* 0x03A05E..0x03A060 tst.w d2 ; bpl.b $3a06e */
        wr16(m, a2 + 0x58u, 1u);                                   /* 0x03A062 move.w #$1,$58(a2) */
        push_long(m, r, 0x0003A06Eu);                              /* 0x03A068 jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }
    if ((r->d[6] & (1u << 12)) != 0u) {                            /* 0x03A06E..0x03A072 btst.l #$c,d6 ; bne.w $3a728 */
        /* 0x03A728 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0003A07Au);                                  /* 0x03A076 jsr $3a7f6(pc) */
    return sKk_03A7F6_cont(m, r);
}
