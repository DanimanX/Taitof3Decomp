/* ROM 0x00CD06: initialize fighter hit/action state fields, optionally call 0x007C2E / spawn task 0x10 via 0x000CC4, then compute jump-table target from 0x00CD98. */
#include "kk_auto.h"

int Kk_00CD06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a4;
    uint16_t d0w;
    int32_t idx;

    if (r->pc == 0x00CD80u) { d0w = (uint16_t)r->d[0]; goto L_00CD80; }

    wr16(m, a2 + 0x5Au, 0u);                                       /* 0x00CD06 clr.w $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x00CD0A clr.w $5c(a2) */
    wr16(m, a2 + 0x10u, 0x0009u);                                  /* 0x00CD0E move.w #$9, $10(a2) */

    a0 = rd32(m, a2 + 0xAAu);                                      /* 0x00CD14 movea.l $aa(a2), a0 */
    r->a[0] = a0;
    wr16(m, a0 + 0x00u, 0u);                                       /* 0x00CD18 clr.w (a0) */
    wr16(m, a0 + 0x0Au, 0u);                                       /* 0x00CD1A clr.w $a(a0) */
    wr16(m, a0 + 0x14u, 0u);                                       /* 0x00CD1E clr.w $14(a0) */

    wr16(m, a2 + 0xB6u, (uint16_t)(rd16(m, a2 + 0xB6u) + 1u));     /* 0x00CD22 addq.w #$1, $b6(a2) */
    wr8(m, a5 + 0x3C26u, 0u);                                      /* 0x00CD26 sf.b $3c26(a5) */

    if (rd16(m, a2 + 0x64u) != 0u) {                               /* 0x00CD2A..0x00CD2E tst.w $64(a2) ; beq.b $cd42 */
        push_long(m, r, r->d[0]);                                  /* 0x00CD30 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x14u));          /* 0x00CD34 move.w $14(a2), d0 */
        push_long(m, r, 0x0000CD3Eu);                              /* 0x00CD38 jsr $7c2e.l */
        if (Kk_007C2E(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x00CD3E movem.l (a7)+, d0 */
        r->a[7] += 4u;
    }

    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) {                       /* 0x00CD42..0x00CD46 tst.w $60(a2) ; bmi.b $cd62 */
        if ((rd8(m, a2 + 0x02u) & 0x10u) != 0u) {                  /* 0x00CD48..0x00CD4E btst.b #$4, $2(a2) ; beq.b $cd62 */
            push_long(m, r, a2);                                   /* 0x00CD50 move.l a2, -(a7) */
            push_word(m, r, 0x0010u);                              /* 0x00CD52 move.w #$10, -(a7) */
            push_long(m, r, 0x0000CD5Au);                          /* 0x00CD56 jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x00CD5A addq.l #$6, a7 */
            wr16(m, a5 + 0x13A8u, 0x0028u);                        /* 0x00CD5C move.w #$28, $13a8(a5) */
        }
    }

    d0w = (uint16_t)r->d[0];
    if (d0w == 0x0010u) {                                          /* 0x00CD62..0x00CD66 cmpi.w #$10, d0 ; bne.b $cd6e */
        wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x80u)); /* 0x00CD68 bclr.b #$7, $3(a2) */
    }

    wr16(m, a2 + 0x12u, 0x0010u);                                  /* 0x00CD6E move.w #$10, $12(a2) */
    if (rd16(m, a2 + 0x14u) != 0x0006u) {                          /* 0x00CD74..0x00CD7A cmpi.w #$6, $14(a2) ; beq.b $cd80 */
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u)); /* 0x00CD7C addq.w #$2, $12(a2) */
    }

L_00CD80:
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00CD80 clr.w $5e(a2) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x00CD84 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    idx = (int32_t)(int16_t)d0w;
    a4 = rd32(m, a2 + 0x28u);                                      /* 0x00CD86 movea.l $28(a2), a4 */
    a4 = rd32(m, (uint32_t)((int32_t)a4 + idx * 4));               /* 0x00CD8A movea.l (a4, d0.w * 4), a4 */
    r->a[4] = a4;

    d0w = (uint16_t)(d0w + d0w);                                   /* 0x00CD8E add.w d0, d0 */
    idx = (int32_t)(int16_t)d0w;
    d0w = rd16(m, (uint32_t)(0x0000CD98 + idx));                   /* 0x00CD90 move.w $cd98(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    r->pc = (uint32_t)(0x0000CD98 + (int32_t)(int16_t)d0w);        /* 0x00CD94 jmp $cd98(pc, d0.w) */
    return 0;
}
