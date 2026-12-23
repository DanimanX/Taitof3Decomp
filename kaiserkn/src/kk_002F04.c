/* ROM 0x002F04: convert D3.w + 1 colours of 4 bytes (unused, R, G, B) at A3 to palette words RRRR GGGG BBBB RGB0 at A4. Nothing known calls it.
 * Entries: 0x002F04, 0x002F2E (one component), 0x002F3E (component above the whole table: the last entry is 0xFF, so never) */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

static inline uint32_t set_byte(uint32_t reg, uint32_t b) { return (reg & 0xFFFFFF00u) | (b & 0xFFu); }

/* ROM 0x002F2E: D0 = 5-bit level of the 8-bit component (A3)+, from the 32 thresholds at 0x002ED4. */
static void component(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    if (entry == 0x002F3Eu) goto L_002F3E;
    r->a[0] = 0x002ED4u;                                             /* 0x002F2E lea.l $2ed4(pc), a0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[3]));                    /* 0x002F32 move.b (a3)+, d0 */
    r->a[3] += 1u;
    r->d[1] = 0x1Fu;                                                 /* 0x002F34 moveq #$1f, d1 */
    do {
        r->a[0] += 1u;                                               /* 0x002F36 cmp.b (a0)+, d0 */
        if ((uint8_t)r->d[0] <= rd8(m, r->a[0] - 1u)) goto L_002F40; /* 0x002F38 dbls d1, $2f36 ; 0x002F3C bls.b $2f40 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
L_002F3E:
    r->d[1] = 0u;                                                    /* 0x002F3E moveq #$0, d1 */
L_002F40:
    r->d[0] = 0x1Fu;                                                 /* 0x002F40 moveq #$1f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[1]));      /* 0x002F42 sub.w d1, d0 */
    r->a[7] += 4u;                                                   /* 0x002F44 rts */
}

int Kk_002F04(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x002F2Eu || r->pc == 0x002F3Eu) {
        component(m, r, r->pc);
        r->a[7] -= 4u;
        return rts(m, r);
    }
    do {
        r->a[3] += 1u;                                               /* 0x002F04 addq.l #$1, a3 */
        push_long(m, r, 0x002F0Au);                                  /* 0x002F06 jsr $2f2e(pc) */
        component(m, r, 0x002F2Eu);
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0x1Eu) << 11 | (r->d[0] & 1u) << 3)); /* 0x002F0A lsl.w #$7, d0 ; 0x002F0C roxr.b #$8, d0 ; 0x002F0E roxl.w #$4, d0 */
        wr16(m, r->a[4], (uint16_t)r->d[0]);                         /* 0x002F10 move.w d0, (a4) */
        push_long(m, r, 0x002F16u);                                  /* 0x002F12 jsr $2f2e(pc) */
        component(m, r, 0x002F2Eu);
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0x1Eu) << 7 | (r->d[0] & 1u) << 2)); /* 0x002F16 lsl.w #$7, d0 ; 0x002F18 lsr.b #$5, d0 */
        wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) | r->d[0]));    /* 0x002F1A or.w d0, (a4) */
        push_long(m, r, 0x002F20u);                                  /* 0x002F1C jsr $2f2e(pc) */
        component(m, r, 0x002F2Eu);
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0x1Eu) << 3 | (r->d[0] & 1u) << 1)); /* 0x002F20 ror.w #$1, d0 ; 0x002F22 lsl.b #$2, d0 ; 0x002F24 rol.w #$2, d0 */
        wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) | r->d[0]));    /* 0x002F26 or.w d0, (a4)+ */
        r->a[4] += 2u;
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));       /* 0x002F28 dbra d3, $2f04 */
    } while ((uint16_t)r->d[3] != 0xFFFFu);
    return rts(m, r);                                                /* 0x002F2C rts */
}
