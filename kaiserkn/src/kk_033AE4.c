/* ROM 0x033AE4: AI close-in and attack trigger; approach to distance 0x3F via 0x02AC2E, then trigger action 9 via 0x02A902 (yields at 0x000A86). */
#include "kk_auto.h"

/* 0x02A8A2 up to its jsr $A86.w: yield one frame. */
static void s_02a8a2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
}

/* 0x02AC2E..0x02ABF6: distance check and approach yield (Kk_02AC2E returns -1 for the yielding branch). */
static int s_02ac2e_step(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];

    if ((int16_t)d2w < 0) {                                        /* 0x02AC2E..0x02AC30 tst.w d2 ; bpl.b $2ac34 */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x02AC32 neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w <= d0w) {                                              /* 0x02AC34..0x02AC36 cmp.w d0, d2 ; bls.w $2a516 */
        return Kk_02A516(m, r);
    }
    /* 0x02AC3A bra.w $2abb0 -> 0x02ABB0 cmp.w d0, d2 ; bhi.b $2abec */
    if (d2w > d0w) {
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x02ABEC swap d0 */
        push_long(m, r, r->d[0]);                                  /* 0x02ABEE move.l d0, -(a7) */
        wr16(m, r->a[2] + 0x58u, 1u);                              /* 0x02ABF0 move.w #$1, $58(a2) */
        push_long(m, r, 0x0002ABFAu);                              /* 0x02ABF6 jsr $2a8a2(pc) */
        s_02a8a2_yield(m, r);
        return 0;
    }
    return -1;
}

int Kk_033AE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((uint16_t)r->d[2] >= 0x003Fu) {                            /* 0x033AE4..0x033AE8 cmpi.w #$3f, d2 ; bcs.w $33b00 */
        r->d[0] = 0x0030003Fu;                                     /* 0x033AEC move.l #$30003f, d0 */
        push_long(m, r, 0x00033AF8u);                              /* 0x033AF2 jsr $2ac2e.l */
        if (s_02ac2e_step(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside 0x02ABB0 */
        if ((int32_t)r->d[0] >= 0) {                               /* 0x033AF8 bmi.w $33b00 (not reached when 0x02A516 returns -1) */
            return -1;
        }
    }

    r->d[0] = 0xFBFB0000u;                                         /* 0x033B00 move.l #$fbfb0000, d0 */
    if ((rd8(m, a2 + 0x0Du) & 0x01u) != 0u) {                      /* 0x033B06..0x033B0C btst.b #$0, $d(a2) ; beq.b $33b14 */
        r->d[0] = 0xF7F70000u;                                     /* 0x033B0E move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 0x0009u);                          /* 0x033B14 move.w #$9, d0 */
    push_long(m, r, 0x00033B1Eu);                                  /* 0x033B18 jsr $2a902.l */
    r->pc = 0x0002A902u;
    return Kk_02A902(m, r);
}
