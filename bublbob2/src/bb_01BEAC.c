/* ROM 0x01BEAC: enemy physics step (object SP+4): the state reaction
 * 0x01C056, the position saved to +0x1A/+0x1E, then by the state word +0x3E:
 * 3 = sink (0x01BEDC), 2 = airborne (0x01BEFA: gravity or the scripted
 * vertical path, landing, the horizontal drift by the 2-bit input bytes
 * +0x52/+0x53), otherwise just the per-object routine at +0x3A
 * (0x01C01E). Repeats while bit 5 of +1 is set again. d0-d2/a0/a4/a6 are
 * saved and restored. */
#include "bb_auto.h"

static int call2(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *),
                 uint32_t obj, uint16_t code, uint32_t ret)
{
    r->a[7] -= 4u; wr32(m, r->a[7], obj);      /* pea (aN) */
    r->a[7] -= 2u; wr16(m, r->a[7], code);     /* move.w #code,-(a7) */
    push_long(m, r, ret);
    if (fn(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* adda.w #6,a7 */
    return 0;
}

/* 0x01C10E: walk script refresh (jsr 0x018554) */
static void walk(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0001C114u);              /* 0x01C10E jsr 0x018554 */
    wr32(m, r->a[7] - 8u, r->d[0]);            /* 0x018554 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] - 4u, r->a[0]);
    Bb_018554_walk(m, r);
}

/* ROM 0x01C056: react to the state +0x3E of the object SP+4: 1 (0x01C06A)
 * restarts script 3 unless bit 1 of +2; 3 (0x01C086) on bit 1 restarts
 * script 1 and sets action 1 (or refreshes the walk script when +0x50); 2
 * (0x01C0B6) the same, else on bit 0 script 3 with action 4. d0/a0-a1/a6
 * are saved and restored. */
static int h_01C056(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = rd32(m, sp + 4u), t;
    uint32_t sv[4] = { r->d[0], r->a[0], r->a[1], r->a[6] };
    uint16_t st = rd16(m, a6 + 0x3Eu);
    int i, rc = 0;

    for (i = 0; i < 4; i++)                    /* 0x01C056 movem.l d0/a0-a1/a6,-(a7) */
        wr32(m, sp - 16u + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp - 16u;
    r->a[6] = a6;                              /* 0x01C05A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | st;    /* 0x01C05E */
    t = rd32(m, 0x0001C11Eu + (uint32_t)(int32_t)(int16_t)st * 4u); /* 0x01C062 jmp ([$1c11e,pc,d0.w*4]) */
    switch (t) {
    case 0x0001C116u:                          /* 0x01C116 (no capture reaches it yet, not counted): nothing */
        break;
    case 0x0001C06Au:                          /* ROM 0x01C06A */
        if (!(rd8(m, a6 + 2u) & 0x02u))
            rc = call2(m, r, Bb_01BE54, a6, 3u, 0x0001C07Eu); /* 0x01C074-0x01C07E */
        break;
    case 0x0001C086u:                          /* 0x01C086 (no capture reaches it yet, not counted) */
    case 0x0001C0B6u:                          /* ROM 0x01C0B6 */
        if (rd8(m, a6 + 2u) & 0x02u) {         /* 0x01C086 / 0x01C0B6 */
            int b = t == 0x0001C086u;

            rc = call2(m, r, Bb_01BE54, a6, 1u, b ? 0x0001C09Au : 0x0001C0CAu);
            if (rc < 0)
                break;
            if (rd8(m, a6 + 0x50u) != 0u)      /* 0x01C09E / 0x01C0CE */
                walk(m, r);                    /* 0x01C10E */
            else
                rc = call2(m, r, Bb_01B308, r->a[0], 1u, b ? 0x0001C0B0u : 0x0001C0E0u); /* pea (a0) */
        } else if (t == 0x0001C0B6u && (rd8(m, a6 + 2u) & 0x01u)) { /* 0x01C0E6 */
            rc = call2(m, r, Bb_01BE54, a6, 3u, 0x0001C0F8u); /* 0x01C0EE-0x01C0F8 */
            if (rc >= 0)
                rc = call2(m, r, Bb_01B308, r->a[0], 4u, 0x0001C108u); /* 0x01C0FC-0x01C108 */
        }
        break;
    default:
        return -1;
    }
    if (rc < 0)
        return -1;
    r->d[0] = sv[0]; r->a[0] = sv[1]; r->a[1] = sv[2]; r->a[6] = sv[3]; /* 0x01C118 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01C11C rts */
    return 0;
}

/* per-object routine at +0x3A (jsr ([a4]) with every register saved):
 * 0x018D64 player control, 0x0BD71C / 0x0BDA2A walking enemy; others not
 * translated yet */
static int hook(const f3mem_t *m, f3regs_t *r, uint32_t a6, uint32_t ret)
{
    uint32_t a4 = a6 + 0x3Au, fn;
    f3regs_t sv;
    int i;

    r->a[4] = a4;                              /* lea $3a(a6),a4 */
    fn = rd32(m, a4);
    if (fn == 0u)                              /* tst.l (a4) ; beq */
        return 0;
    sv = *r;
    for (i = 0; i < 8; i++)                    /* movem.l d0-d7/a0-a6,-(a7) */
        wr32(m, r->a[7] - 60u + 4u * (uint32_t)i, r->d[i]);
    for (i = 0; i < 7; i++)
        wr32(m, r->a[7] - 28u + 4u * (uint32_t)i, r->a[i]);
    r->a[7] -= 60u;
    push_long(m, r, ret);                      /* jsr ([a4]) */
    if (fn == 0x00018D64u) {
        if (Bb_018D64(m, r) < 0)
            return -1;
    } else if (fn == 0x000BD71Cu) {
        if (Bb_0BD71C(m, r) < 0)
            return -1;
    } else if (fn == 0x000BDA2Au) {
        if (Bb_0BDA2A(m, r) < 0)
            return -1;
    } else
        return -1;
    sv.sr = r->sr;
    *r = sv;                                   /* movem.l (a7)+,d0-d7/a0-a6 */
    return 0;
}

int Bb_01BEAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = rd32(m, sp + 4u), t;
    uint32_t sv[6] = { r->d[0], r->d[1], r->d[2], r->a[0], r->a[4], r->a[6] };
    uint32_t d0;
    int i;

    for (i = 0; i < 6; i++)                    /* 0x01BEAC movem.l d0-d2/a0/a4/a6,-(a7) */
        wr32(m, sp - 24u + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp - 24u;
    r->a[6] = a6;                              /* 0x01BEB0 */
    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x01BEB4 pea (a6) */
    push_long(m, r, 0x0001BEBAu);              /* 0x01BEB6 bsr.w 0x01C056 */
    if (h_01C056(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x01BEBA */
    wr32(m, a6 + 0x1Au, rd32(m, a6 + 6u));     /* 0x01BEBE */
    wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x0Au));  /* 0x01BEC4 */
    do {
        uint16_t st;

        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x20u)); /* 0x01BECA */
        st = rd16(m, a6 + 0x3Eu);              /* 0x01BED0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | st;
        t = rd32(m, 0x0001C042u + (uint32_t)(int32_t)(int16_t)st * 4u); /* 0x01BED4 jmp ([$1c042,pc,d0.w*4]) */
        if (t == 0x0001BEDCu) {
            /* 0x01BEDC (no capture reaches it yet, not counted): sinking: unless the hold bit 2 of +0xF was set
             * (cleared now), y += *(0x01BD24 + 4*speed +0x4C) */
            uint8_t f = rd8(m, a6 + 0x0Fu);

            wr8(m, a6 + 0x0Fu, (uint8_t)(f & ~0x04u));
            if (!(f & 0x04u)) {
                d0 = rd32(m, 0x0001BD24u + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x4Cu) * 4u); /* 0x01BEE6-0x01BEEA */
                r->d[0] = d0;
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x01BEF2 */
            }
            t = 0x0001C01Eu;
        }
        if (t == 0x0001C01Eu) {
            /* ROM 0x01C01E: the per-object routine */
            if (hook(m, r, a6, 0x0001C02Eu) < 0)
                return -1;
        } else if (t == 0x0001BEFAu) {
            /* ROM 0x01BEFA: airborne */
            uint16_t sp4c = rd16(m, a6 + 0x4Cu);
            uint32_t v;

            if (rd8(m, a6 + 0x50u) == 0u) {    /* 0x01BEFA tst.b $50(a6) */
                d0 = rd32(m, 0x0001BDD0u + (uint32_t)(int32_t)(int16_t)sp4c * 4u); /* 0x01BF00-0x01BF04 */
                v = rd32(m, a6 + 0x40u) + d0;
                wr32(m, a6 + 0x40u, v);        /* 0x01BF0C add.l d0,$40(a6) */
                d0 = v;                        /* 0x01BF10 */
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x01BF14 */
            } else {
                uint32_t a0 = rd32(m, 0x0001C1E6u + (uint32_t)(int32_t)(int16_t)sp4c * 4u); /* 0x01BF1E-0x01BF22 */
                uint16_t k = rd16(m, a6 + 0x56u); /* 0x01BF28 */

                r->a[0] = a0;
                wr16(m, a6 + 0x56u, (uint16_t)(k + 1u)); /* 0x01BF2C */
                d0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)k * 4u); /* 0x01BF30 */
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x01BF34 */
                wr32(m, a6 + 0x40u, d0);       /* 0x01BF38 */
                v = d0;
            }
            r->d[0] = d0;
            if (!(v & 0x80000000u)) {          /* 0x01BF3C bmi 0x01BF54 */
                if (call2(m, r, Bb_01B308, a6, 3u, 0x0001BF4Au) < 0) /* 0x01BF3E-0x01BF4A */
                    return -1;
                wr16(m, a6 + 0x16u, 3u);       /* 0x01BF4E */
            }
            d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x0Au); /* 0x01BF54 move.w $a(a6),d0 */
            r->d[0] = d0;
            if (!((uint8_t)((uint8_t)d0 - rd8(m, a6 + 0x49u)) & 0x80u)) { /* 0x01BF58 cmp.b $49(a6),d0 ; bmi */
                if (call2(m, r, Bb_01BE54, a6, 3u, 0x0001BF68u) < 0) /* 0x01BF5E-0x01BF68 */
                    return -1;
            } else {
                uint32_t d1, d2, h;

                if (rd8(m, a6 + 1u) & 0x02u)   /* 0x01BF70 */
                    wr8(m, a6 + 0x52u, 0u);    /* 0x01BF78 */
                if (hook(m, r, a6, 0x0001BF8Eu) < 0) /* 0x01BF7E-0x01BF8E */
                    return -1;
                d0 = rd16(m, a6 + 0x4Cu);      /* 0x01BF92 */
                if (rd8(m, a6 + 0x50u) != 0u)  /* 0x01BF96 */
                    d0 = rd32(m, 0x0001C61Au + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x01BF9C */
                else
                    d0 = rd32(m, 0x0001BE14u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x01BFA4 */
                r->d[0] = d0;
                d1 = rd8(m, a6 + 0x52u) & 3u;  /* 0x01BFAC bfextu $52(a6){6:2} */
                d2 = rd8(m, a6 + 0x53u) & 3u;  /* 0x01BFB2 */
                d1 = (d1 << 2) + d2;           /* 0x01BFB8-0x01BFBA */
                r->d[1] = d1; r->d[2] = d2;
                h = rd32(m, 0x0001BFC2u + d1 * 4u); /* 0x01BFBC jmp ([$1bfc2,pc,d1.w*4]) */
                switch (h) {
                case 0x0001C002u:              /* 0x01C000 (no capture reaches it yet, not counted) */
                    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0); break;
                case 0x0001C008u:              /* 0x01C008 (no capture reaches it yet, not counted) */
                    d0 = (uint32_t)((int32_t)d0 >> 1); r->d[0] = d0;
                    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0); break;
                case 0x0001C010u:              /* 0x01C010 (no capture reaches it yet, not counted) */
                    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0); break;
                case 0x0001C016u:              /* ROM 0x01C016 */
                    d0 = (uint32_t)((int32_t)d0 >> 1); r->d[0] = d0;
                    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0); break;
                case 0x0001C032u:
                    break;
                default:
                    return -1;
                }
            }
        } else
            return -1;
    } while (rd8(m, a6 + 1u) & 0x20u);         /* 0x01C032 btst #5,$1(a6) ; bne 0x01BECA */
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2];
    r->a[0] = sv[3]; r->a[4] = sv[4]; r->a[6] = sv[5]; /* 0x01C03C movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01C040 rts */
    return 0;
}
