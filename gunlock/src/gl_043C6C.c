/* ROM 0x043C6C: stage-3 boss phase timer tick. Decrement +0x62; while it stays
 * non-negative run the shared tick at 0x0444D4 (indirect call through $7C then
 * 0x0445EA). When it underflows arm the next phase ($4=0x043C8C,
 * $94=0x0479E0, $C4=0x047C06) and fall through into the 0x043C8C body. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* ROM 0x025676: collision/damage helper shared with the other boss ticks. */
static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                     /* 0x02567A bra.w $25930 */
}

/* ROM 0x03A8EA: pick player target slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t active = rd8(m, a5 - 0x34EEu);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 12u);
    B8(r->d[4], active);
    if ((active & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
        if (active & 1u) {
            push_long(m, r, r->d[1]); push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u); r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u); if (Gl_00B7B6(m, r) < 0) return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]); r->d[1] = rd32(m, r->a[7] + 4u); r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u); r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u); if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]); r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* Limb/wing handler calls of 0x0445EA. Only the phase-B handlers of this
 * routine are reached by the captures; the limb/wing slots stay empty, so a
 * value outside this list is reported as undecompiled. */
static int dispatch_phase(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    switch (pc) {
    case 0x0479E0u: return Gl_0479E0(m, r);
    case 0x0479F0u: return Gl_0479F0(m, r);
    case 0x047C06u: return Gl_047C06(m, r);
    case 0x047C16u: return Gl_047C16(m, r);
    default: return -1;                     /* (no capture reaches it yet, not counted) */
    }
}

/* ROM 0x0445EA: common "stage-3 boss" tail: ground collision checks, player
 * targeting, body sprites, hitboxes, then the $94/$C4 limb handlers. The
 * existing Gl_0445EA only dispatches the phase-A handler pair, so this copy
 * adds the phase-B pair reached from 0x043C6C. */
static int boss_tail_445ea(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t limb_offsets[6] = { 0x0F0u, 0x138u, 0x180u, 0x1B0u, 0x1E0u, 0x210u };
    static const uint32_t return_pcs[6]   = { 0x0447EEu, 0x0447FAu, 0x044806u, 0x044812u, 0x04481Eu, 0x04482Au };
    static const uint16_t wing_flag[5]    = { 0x2C0u, 0x240u, 0x260u, 0x280u, 0x2A0u };
    static const uint16_t wing_fn[5]      = { 0x2C8u, 0x248u, 0x268u, 0x288u, 0x2A8u };
    static const uint32_t wing_ret[5]     = { 0x00044844u, 0x00044852u, 0x00044860u, 0x0004486Eu, 0x0004487Cu };
    uint32_t a4 = r->a[4];
    uint32_t height;

    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) { /* 0x0445EA..0x0445F6 */
        /* 0x0445FA..0x0446A2 */
        push_long(m, r, 0x00044600u);                           /* 0x0445FA jsr $25632.l */
        if (Gl_025632(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;                              /* 0x04460C bmi.w $4487e */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
        r->d[2] = rd32(m, a4 + 8u) - 0x1800u;
        r->d[3] = rd32(m, a4 + 8u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x00044646u);                           /* 0x044640 jsr $25676.l */
        if (sGl_025676(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;                              /* 0x044652 bmi.w $4487e */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
        r->d[2] = rd32(m, a4 + 8u) + 0x0800u;
        r->d[3] = rd32(m, a4 + 8u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x0004468Cu);                           /* 0x044686 jsr $25676.l */
        if (sGl_025676(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;                              /* 0x044698 bmi.w $4487e */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
    }

    r->a[0] = a4 + 0x3Cu;                                       /* 0x0446A8 jsr $307f4.l */
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            if (rd32(m, a4 + 0x10u) == 0u)
                damage >>= 2;
            W16(r->d[0], damage);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
            wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);                               /* 0x0446E4 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);                               /* 0x0446EA */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));  /* 0x0446EE */
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;                     /* 0x0446F2..0x0446FA */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0)
        r->d[3] = 2u;                                           /* 0x044708 */

    if (height != 0u) {                                         /* 0x04470A tst.l $10(a4) ; beq.b $4474c */
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x000C13B6u : 0x000C13C2u;
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x0004472Cu : 0x00044748u);
            if (Gl_029BD8(m, r) < 0) return -1;
        }
    } else {
        if (rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u) != 0u) { /* 0x04474C..0x044758 */
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13CEu;
            push_long(m, r, 0x0004476Cu);
            if (Gl_02D904(m, r) < 0) return -1;
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13D4u;
            push_long(m, r, 0x0004477Eu);
            if (Gl_02D904(m, r) < 0) return -1;
        }
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x000C13B6u : 0x000C13C2u;
            push_long(m, r, side == 0u ? 0x0004479Au : 0x000447B6u);
            if (Gl_02DB44(m, r) < 0) return -1;
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                     /* 0x0447B6 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);                     /* 0x0447BC move.w d4, $44(a4) */
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {                    /* 0x0447C0 */
        if (rd32(m, a4 + 0x10u) == 0u) {                        /* 0x0447C6 */
            push_long(m, r, 0x000447D2u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u));                    /* 0x0447D4 */
            W16(r->d[2], 6u);                                   /* 0x0447D8 */
            push_long(m, r, 0x000447E2u);                       /* 0x0447DC */
            if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    for (unsigned i = 0; i < 6u; ++i) {                         /* 0x0447E2..0x04482A */
        uint32_t limb = a4 + limb_offsets[i];
        if (rd16(m, limb) != 0u) {
            push_long(m, r, return_pcs[i]);
            if (dispatch_phase(m, r, rd32(m, limb + 4u)) < 0)
                return -1;
        }
    }
    push_long(m, r, 0x00044830u);                               /* 0x04482A */
    if (dispatch_phase(m, r, rd32(m, a4 + 0x94u)) < 0) return -1;
    push_long(m, r, 0x00044836u);                               /* 0x044830 */
    if (dispatch_phase(m, r, rd32(m, a4 + 0xC4u)) < 0) return -1;

    for (int i = 0; i < 5; ++i) {                               /* 0x044836..0x04487C */
        if (rd16(m, a4 + wing_flag[i]) != 0u) {
            push_long(m, r, wing_ret[i]);
            if (dispatch_phase(m, r, rd32(m, a4 + wing_fn[i])) < 0)
                return -1;
        }
    }

    r->a[7] += 4u;                                              /* 0x04487C rts */
    return 0;
}

/* ROM 0x0444D4: call the state handler stored at A4+$7C and then run the
 * common 0x0445EA tail (which pops this routine's return address). */
static int boss_tick_444d4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t fn;

    push_long(m, r, 0x000444DAu);                 /* 0x0444D4 jsr ([$7c,a4]) */
    fn = rd32(m, a4 + 0x7Cu);
    if (fn == 0x00044580u) {
        if (Gl_044580(m, r) < 0)                  /* 0x044580 */
            return -1;
    } else if (fn == 0x000445DAu) {               /* 0x0445DA */
        r->d[0] = rd32(m, a4 + 0x18u);
        r->d[1] = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        r->a[7] += 4u;                            /* 0x0445DA rts */
    } else {
        return -1;                                /* (no capture reaches it yet, not counted) */
    }

    /* 0x0444DA bra.w $445ea. The phase-B limb handlers (0x0479Ex/0x47C1x) are
     * not in Gl_0445EA's dispatch, so run the local copy for those; phase A
     * keeps using the verified Gl_0445EA. */
    {
        uint32_t f94 = rd32(m, a4 + 0x94u), fc4 = rd32(m, a4 + 0xC4u);
        if (f94 == 0x000479E0u || f94 == 0x000479F0u)
            return boss_tail_445ea(m, r);
        if (f94 == 0x00047A70u && (fc4 == 0x00047C96u || fc4 == 0x00047C6Cu))
            return Gl_0445EA(m, r);
    }
    return -1;                                    /* (no capture reaches it yet, not counted) */
}

int Gl_043C6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);

    wr16(m, a4 + 0x62u, t);                       /* 0x043C6C subq.w #$1,$62(a4) */
    if ((int16_t)t >= 0) {                        /* 0x043C70 bpl.w $444d4 */
        return boss_tick_444d4(m, r);
    }

    wr32(m, a4 + 0x04u, 0x00043C8Cu);             /* 0x043C74 move.l #$43c8c,$4(a4) */
    wr32(m, a4 + 0x94u, 0x000479E0u);             /* 0x043C7C move.l #$479e0,$94(a4) */
    wr32(m, a4 + 0xC4u, 0x00047C06u);             /* 0x043C84 move.l #$47c06,$c4(a4) */

    /* 0x043C8C (fall-through): if the phase words +0x90/+0xC0 are both != 2 the
     * state machine goes straight to 0x0444D4 with $4 unchanged. */
    if (rd16(m, a4 + 0x90u) == 2u) {              /* 0x043C8C beq.b $43c9e */
        /* 0x043C9E */
        wr32(m, a4 + 0x04u, 0x00043CACu);
        wr16(m, a4 + 0x62u, 0x0030u);             /* 0x043CA6 */
        wr16(m, a4 + 0x62u, 0x002Fu);             /* 0x043CAC subq.w #$1 ; 0x043CB0 bpl.w $444d4 */
    } else if (rd16(m, a4 + 0xC0u) == 2u) {       /* 0x043C94 cmpi.w #$2,$c0(a4) */
        /* 0x043C9E */
        wr32(m, a4 + 0x04u, 0x00043CACu);
        wr16(m, a4 + 0x62u, 0x0030u);             /* 0x043CA6 */
        wr16(m, a4 + 0x62u, 0x002Fu);             /* 0x043CAC subq.w #$1 ; 0x043CB0 bpl.w $444d4 */
    }

    return boss_tick_444d4(m, r);                 /* 0x043C9A bne.w $444d4 */
}
