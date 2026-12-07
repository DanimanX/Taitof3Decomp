/* ROM 0x15AC68: (re)spawn the sub-object that the effect object at A4 is in
 * state A4+0x5A for. Its caller tables it as one of the type initialisers
 * (0x0A6352[0x5A..0x5D]); every state picks its own child type:
 *
 *   15AC68  bsr 0x15AC34  (find a free long in A5+0x4DCA[0..7], store A4)
 *           bne -> 0x15ACEE (table full: 0x1C/0x20/0x44 seeded, jump 0x3A4A)
 *   15AC6E  jsr 0x0A6954 (return the anim block at A4+4 to the A5-0xAE8 list)
 *   15AC74  long A4+4 = 0 ; word A4+0x5E = 0 ; +0x56 = 1 ; +0x4E = 1
 *           +0x52 = 0 ; +0x54 = 4 ; long A4+0x90 = 0x2C00
 *   15ACA0  D1 = word A4+0x4A ; D0 = word A4+0x46 ; jsr 0x0BD9F2 (map probe)
 *           word A4+0xBC = D0.w
 *   15ACB2  idx = word A4+0x5A - 0x141
 *           long A4+0x1C = long[0x15ACF4 + sx16(idx)*4]   (the child's handler)
 *           D0.w = word[0x15AD24 + sx16(idx)*2]           (the child's type id)
 *   15ACCC  word A5-0x60C6 = word A4+0x46 ; A5-0x60C4 = word A4+0x4A ;
 *           A5-0x60C2 = D0.w
 *   15ACDC  jsr 0x00393C (create the child from that staged record)
 *           when D0 != 0: long D0+0x3C = A4 (back link)
 *   15ACEE  jmp 0x003A4A (install the four handlers, arm A4, rts to OUR caller)
 *
 * 0x15AC34 returns Z set when it found a slot and Z clear when the table is
 * full; that is the Z the `bne` at 0x15AC6A tests. */
#include "ea_auto.h"

/* Local copy of 0x0BD9F2 (map probe); the accepted ea_0BD9F2.c returns 0x8000
 * off-map where 0x0BD9BC does `move.w #$7fff,d0`. D3 = 0xFF on entry, so only
 * the 0x0BDA8E scan arm is reachable. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

static uint32_t h_probe(const f3mem_t *m, uint32_t a5, uint32_t d0in,
                        uint16_t d1w, uint32_t *a0out)
{
    uint16_t d0 = (uint16_t)d0in, d2 = (uint16_t)d0in, d4, d3, w;
    uint32_t a0, a1, a2;
    int in_map = 1;

    d4 = (uint16_t)(d1w - rd16(m, a5 + 0x099Au));
    d4 = asr_w(d4, 1);
    if (d4 >= rd16(m, a5 + 0x099Eu))
        in_map = 0;
    if (in_map) {
        d4 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));
        d4 = asr_w(d4, 2);
        if (d4 >= rd16(m, a5 + 0x099Cu))
            in_map = 0;
    }

    if (in_map) {
        a0 = rd32(m, a5 + 0x0988u);
        d4 = rd16(m, a0 + sx16(d4) * 2u);
        d4 = (uint16_t)(0u - d4);
        a0 += sx16(rd16(m, a0 + sx16(d4) * 2u - 2u));
        a0 -= 4u;
        do {
            a0 += 4u;
        } while ((int16_t)d1w > (int16_t)rd16(m, a0));
        d0 = rd16(m, a0);
        a0 += 2u;
        a0 += sx16(rd16(m, a0));
    } else {
        d0 = 0x7FFFu;                          /* 0x0BD9BC */
        a0 = 0x000BD5AEu;
    }

    d3 = rd16(m, 0x41B818u);
    if ((int16_t)d3 >= 0) {
        a2 = 0x41B81Cu;
        for (;;) {
            a1 = rd32(m, a2);
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0u && !outside(m, a1 + 0x24u, d2)) {
                w = rd16(m, a1 + 0x2Cu);
                if ((int16_t)d0 > (int16_t)w && (int16_t)d1w <= (int16_t)w) {
                    d0 = w;
                    a0 = a1 + 0x24u;
                }
            }
            if (!outside(m, a1 + 0x34u, d2)) {
                w = rd16(m, a1 + 0x3Cu);
                if ((int16_t)d0 > (int16_t)w && (int16_t)d1w <= (int16_t)w) {
                    d0 = w;
                    a0 = a1 + 0x34u;
                }
            }
            if (d3 == 0u)
                break;
            d3 = (uint16_t)(d3 - 1u);
        }
    }
    *a0out = a0;
    return (d0in & 0xFFFF0000u) | d0;
}

/* 0x0A6954: give the anim block at A4+4 back to the A5-0xAE8 free list.
 * Leaves A1 = the block (0x0A695A movea.l d0,a1), D0 = it. */
static void h_a6954(const f3mem_t *m, uint32_t a5, uint32_t a4, uint32_t *a0,
                    uint32_t *a1)
{
    uint32_t d0 = rd32(m, a4 + 4u);

    if (d0 != 0u) {
        *a1 = d0;
        *a0 = rd32(m, a5 - 0x0AE8u) - 4u;       /* 0x0A695C/60 move.l a1,-(a0) */
        wr32(m, *a0, d0);
        wr32(m, a5 - 0x0AE8u, *a0);
        wr8(m, d0 + 0x13u, 0u);
        wr32(m, a4 + 4u, 0u);
    }
}

/* 0x003A4A: install the four handler slots, arm A4+0x20 and the 0x3A7A loop. */
static void h_3a4a(const f3mem_t *m, uint32_t a4, uint32_t *a0, uint32_t *a6)
{
    wr32(m, a4 + 0x000Cu, 0x00003A9Au);
    wr32(m, a4 + 0x0010u, 0x00003AA0u);
    wr32(m, a4 + 0x0014u, 0x00003AA6u);
    wr32(m, a4 + 0x0018u, 0x00003AACu);
    *a0 = a4 + 0x34u;                           /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, *a0);
    *a6 = 0x00003A7Au;                          /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, *a6);
}

int Ea_15AC68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0 = r->a[0], a1 = r->a[1];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a2;
    uint16_t idx;
    int found = 0;

    /* 0x15AC34: look for a free long in A5+0x4DCA[0..7] */
    a2 = a5 + 0x4DCAu;
    d1 = (d1 & 0xFFFF0000u) | 7u;
    for (;;) {
        if (rd32(m, a2) == 0u) {                /* 0x15AC3C tst.l (a2) */
            wr32(m, a2, a4);                    /* 0x15AC42 */
            d1 = 0u;                            /* 0x15AC44 moveq #0,d1 */
            found = 1;
            break;
        }
        a2 += 4u;                               /* 0x15AC48 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
        if ((int16_t)(uint16_t)d1 == -1) {      /* 0x15AC4C dbra */
            /* table full: seed A4 for the 0x3A4A prologue and return Z clear */
            wr32(m, a4 + 0x001Cu, 0x0015B44Au); /* 0x15AC50 */
            a0 = a4 + 0x34u;                    /* 0x15AC58 lea.l $34(a4),a0 */
            wr32(m, a4 + 0x0020u, a0);          /* 0x15AC5C */
            wr16(m, a4 + 0x0044u, 0u);          /* 0x15AC60 */
            d1 = 1u;                            /* 0x15AC64 moveq #1,d1 */
            break;
        }
    }

    if (found) {
        /* 0x15AC6E..0x15AC98 */
        h_a6954(m, a5, a4, &a0, &a1);           /* jsr 0x0A6954 */
        wr32(m, a4 + 0x0004u, 0u);
        wr16(m, a4 + 0x005Eu, 0u);
        wr16(m, a4 + 0x0056u, 1u);
        wr16(m, a4 + 0x004Eu, 1u);
        wr16(m, a4 + 0x0052u, 0u);
        wr16(m, a4 + 0x0054u, 4u);
        wr32(m, a4 + 0x0090u, 0x2C00u);

        /* 0x15ACA0..0x15ACAE: map probe, store the key in +0xBC */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
        d0 = h_probe(m, a5, d0, (uint16_t)d1, &a0);
        wr16(m, a4 + 0x00BCu, (uint16_t)d0);

        /* 0x15ACB2..0x15ACBA: state -> child handler and child type id */
        idx = (uint16_t)(rd16(m, a4 + 0x5Au) - 0x141u);
        wr32(m, a4 + 0x001Cu, rd32(m, 0x0015ACF4u + sx16(idx) * 4u));
        d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x0015AD24u + sx16(idx) * 2u);

        /* 0x15ACCC..0x15ACDC: stage the child record and create it */
        wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x46u));
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
        wr16(m, a5 - 0x60C2u, (uint16_t)d0);
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x0015ACE2u);           /* jsr 0x00393C */
        if (Ea_00393C(m, r) != 0) return -1;
        d0 = r->d[0];
        a0 = r->a[0];
        if (d0 != 0u) {                         /* 0x15ACE2 tst.l d0 ; beq */
            a0 = d0;                            /* 0x15ACE8 movea.l d0,a0 */
            wr32(m, a0 + 0x003Cu, a4);          /* 0x15ACEA */
        }
    }

    /* 0x15ACEE jmp 0x003A4A, whose rts returns to our caller */
    h_3a4a(m, a4, &a0, &a6);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;                               /* left by 0x15AC34 */
    r->a[6] = a6;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
