/* ROM 0x040026: task body segment; runs stage/palette setup (0x0507C2) and yields at 0x000A86, or resumes at 0x040038 to flag 0x45B6(A5) */
#include "kk_auto.h"

/* ROM 0x04CCC4: apply palette fade/preset tables via Kk_04CD1A */
static int kk_04CCC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0_w;
    uint32_t a2, a3;

    /* 0x04CCC4: movem.l d2-d3/a2-a3, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);

    /* 0x04CCC8: btst.b #$0, $13a5(a5) */
    if ((rd8(m, a5 + 0x13A5u) & 0x01u) == 0u) {
        /* 0x04CCD0: lea.l $4ccbc(pc), a2 */
        a2 = 0x04CCBCu;
    } else {
        /* 0x04CCDA: move.w $45ac(a5), d0 */
        d0_w = rd16(m, a5 + 0x45ACu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        /* 0x04CCDE: lea.l ($fefc, PC=0x04CCE0, d0.w*8), a2 -> base 0x04CBDC */
        a2 = (uint32_t)(0x04CBDC + (int32_t)(int16_t)d0_w * 8);
    }
    r->a[2] = a2;

    /* 0x04CCE4: moveq #$ff, d2 */
    r->d[2] = 0xFFFFFFFFu;

    /* 0x04CCE6..0x04CCEE */
    a3 = (uint32_t)((int32_t)a2 + (int16_t)rd16(m, a2));
    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0E00u;
    push_long(m, r, 0x04CCF0u);
    r->pc = 0x04CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->a[7] += 4u;

    /* 0x04CCF0..0x04CCFA */
    a3 = a2 + 2u;
    a3 = (uint32_t)((int32_t)a3 + (int16_t)rd16(m, a3));
    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1200u;
    push_long(m, r, 0x04CCFCu);
    r->pc = 0x04CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->a[7] += 4u;

    /* 0x04CCFC..0x04CD06 */
    a3 = a2 + 4u;
    a3 = (uint32_t)((int32_t)a3 + (int16_t)rd16(m, a3));
    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1B00u;
    push_long(m, r, 0x04CD08u);
    r->pc = 0x04CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->a[7] += 4u;

    /* 0x04CD08..0x04CD12 */
    a3 = a2 + 6u;
    a3 = (uint32_t)((int32_t)a3 + (int16_t)rd16(m, a3));
    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1F00u;
    push_long(m, r, 0x04CD14u);
    r->pc = 0x04CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->a[7] += 4u;

    /* 0x04CD14: movem.l (a7)+, d2-d3/a2-a3 */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x04CD18: rts */
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0507C2: entry prefix up to first yield at 0x0507DC */
static int kk_0507C2_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0507C2: cmpi.w #$2, $45ac(a5) ; bne.b $507d8 */
    /* 0x0507CA: cmpi.w #$1, $13a4(a5) ; bls.b $507d8 */
    if (rd16(m, a5 + 0x45ACu) == 2u && rd16(m, a5 + 0x13A4u) > 1u) {
        /* 0x0507D2: jsr $4ccc4.l */
        push_long(m, r, 0x0507D8u);
        if (kk_04CCC4(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
    }

    /* 0x0507D8: move.w #$2, -(a7) */
    push_word(m, r, 2u);
    /* 0x0507DC: jsr $a86.w */
    push_long(m, r, 0x0507E0u);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_040026(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x04003Eu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x04003E rts */
        r->a[7] += 4u;
        return 0;
    }

    if (r->pc == 0x04002Cu) {
        push_long(m, r, 0x040030u);                               /* 0x04002C jsr $3f44c(pc) */
        r->pc = 0x03F44Cu;
        return 0;
    }

    switch (r->pc) {
    case 0x040026u:
        /* 0x040026: jsr $507c2.l */
        push_long(m, r, 0x04002Cu);
        return kk_0507C2_yield(m, r);

    case 0x040030u:                                                /* return of 0x03F44C */
        push_word(m, r, 0x0001u);                                  /* 0x040030 move.w #$1,-(a7) */
        push_long(m, r, 0x00040038u);                              /* 0x040034 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;

    case 0x040038u:
        /* 0x040038: addq.l #$2, a7 */
        r->a[7] += 2u;
        /* 0x04003A: st.b $45b6(a5) */
        wr8(m, r->a[5] + 0x45B6u, 0xFFu);
        /* 0x04003E: rts */
        r->pc = 0x04003Eu;
        return 0;

    default:
        return -1;
    }
}
