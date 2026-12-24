/* ROM 0x03A3D8: roll PRNG via Kk_001FFA; if < 0x3333 branch to 0x03A636 (pick 1..3 + 0x30 and call Kk_02A96A), else branch to 0x03A650 (call Kk_02AB1E with D0.w = 0xD). */
#include "kk_auto.h"

/* ROM 0x03A640: command 0x30 + D0 through 0x02A96A, with the return address in A4 */
static int goon_03A640(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];

    r->a[4] = rd32(m, r->a[7]);                                /* 0x03A640 movea.l (a7)+, a4 */
    r->a[7] += 4u;
    d0w = (uint16_t)(d0w + 0x0030u);                           /* 0x03A642 addi.w #$30, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0003A64Cu);                              /* 0x03A646 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}

static int pick_03A636(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    do {                                                       /* 0x03A636..0x03A63E */
        push_long(m, r, 0x0003A63Au);                          /* 0x03A636 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 0x0003u);                   /* 0x03A63A andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w == 0u);                                       /* 0x03A63E beq.b $3a636 */

    return goon_03A640(m, r);
}

static int entry_03A3D8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    push_long(m, r, 0x0003A3DCu);                                  /* 0x03A3D8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w - 0x3333u));        /* 0x03A3DC subi.w #$3333, d0 */

    if (d0w < 0x3333u) {                                           /* 0x03A3E0 bcs.w $3a636 */
        return pick_03A636(m, r);
    }

    r->d[0] = set_word(r->d[0], 0x000Du);                          /* 0x03A3E4 bra.w $3a650 ; 0x03A650 move.w #$d, d0 */
    push_long(m, r, 0x0003A65Au);                                  /* 0x03A654 jsr $2ab1e.l */
    r->pc = 0x0002AB1Eu;
    return Kk_02AB1E(m, r);
    /* 0x03A65A movea.l (a7)+, a4 .. 0x03A666 jmp (a4) (not run in this copy, not counted here: validated in another file) */
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A3D8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A636u: return pick_03A636(m, r);
    case 0x03A640u: return goon_03A640(m, r);
    case 0x03A3E8u: goto L_03A3E8;   /* other entry of this span */
    case 0x0003A64Cu: goto L_03A64C;
    default: return entry_03A3D8(m, r);
    }

L_03A3E8:
    if (rd16(m, r->a[3] + 0x56u) == 4u) return leave(r, 0x03A476u);    /* 0x03A3E8 cmpi.w #$4, $56(a3); 0x03A3EE beq.w $3a476 */
    if (rd16(m, r->a[3] + 0x56u) == 1u) return leave(r, 0x03A476u);    /* 0x03A3F2 cmpi.w #$1, $56(a3); 0x03A3F8 beq.w $3a476 */
    push_long(m, r, 0x03A400u);                                        /* 0x03A3FC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xCu));           /* 0x03A400 andi.w #$c, d0 */
    return leave(r, rd32(m, 0x03A3C8u + (uint32_t)(int16_t)r->d[0]));  /* 0x03A404 jmp ([$4a3c8, pc, d0.w]) */
L_03A64C:
    r->d[0] = 0u;                                                      /* 0x03A64C moveq #$0, d0 */
    return leave(r, r->a[4]);                                          /* 0x03A64E jmp (a4) */
}
