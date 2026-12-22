/* ROM 0x0200C0: spawn child task 0x24 and play SFX 0xE3 when A4+6 is nonzero (if not already spawned), adjust priority A2+0x12 by +4/-4 for A4+6==2/3, then exit to 0x01F228 (if A2+0x5E!=0) or yield via 0x0066DE. */
#include "kk_auto.h"

int Kk_0200C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];

    if (r->pc == 0x00020162u) {
        r->d[6] = rd32(m, r->a[7]);                                /* 0x020162 movem.l (a7)+, d6 */
        r->a[7] += 4u;
        goto L_0200C2;                                             /* 0x020166 bra.w $200c2 */
    }

    r->d[7] = 0u;                                                  /* 0x0200C0 moveq #$0, d7 */
L_0200C2:
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x0200C2..0x0200C6 tst.w $5e(a2) ; bne.w $2016a */
        wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u));      /* 0x02016A bclr.b #$3, $2(a2) */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x020170 clr.w $5c(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x020174 clr.w $5e(a2) */
        r->pc = 0x0001F228u;                                       /* 0x020178 bra.w $1f228 */
        return 0;
    }

    if ((rd8(m, a2 + 2u) & 0x08u) == 0u && rd8(m, a4 + 6u) != 0u) { /* 0x0200CA..0x0200D6 btst.b #$3, $2(a2) ; bne ; tst.b $6(a4) ; beq */
        uint32_t a0 = rd32(m, a2 + 0x2Cu);                         /* 0x0200D8 movea.l $2c(a2), a0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x2Cu, a2);                                   /* 0x0200DC move.l a2, $2c(a0) */
        wr8(m, a0 + 1u, 0x80u);                                    /* 0x0200E0 move.b #$80, $1(a0) */
        if (rd16(m, a2 + 0x14u) != 6u) {                           /* 0x0200E6..0x0200EC cmpi.w #$6, $14(a2) ; beq.b $200f4 */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u));   /* 0x0200EE bset.b #$6, $1(a0) */
        }
        wr16(m, a0 + 4u, rd16(m, a2 + 4u));                        /* 0x0200F4 move.w $4(a2), $4(a0) */
        wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));                  /* 0x0200FA move.w $c(a2), $c(a0) */
        wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));                  /* 0x020100 move.w $12(a2), $12(a0) */
        wr16(m, a0 + 0x14u, 0x0024u);                              /* 0x020106 move.w #$24, $14(a0) */
        wr16(m, a0 + 0x1Au, 0u);                                   /* 0x02010C clr.w $1a(a0) */
        push_long(m, r, a0);                                       /* 0x020110 move.l a0, -(a7) */
        push_word(m, r, 0x0024u);                                  /* 0x020112 move.w #$24, -(a7) */
        push_long(m, r, 0x0002011Au);                              /* 0x020116 jsr $c3e.w */
        if (Kk_000C3E(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x02011A addq.l #$6, a7 */
        wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));       /* 0x02011C bset.b #$3, $2(a2) */
        push_long(m, r, r->d[0]);                                  /* 0x020122 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x00E3u);                      /* 0x020126 move.w #$e3, d0 */
        push_long(m, r, 0x00020130u);                              /* 0x02012A jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x020130 movem.l (a7)+, d0 */
        r->a[7] += 4u;
    }

    if ((uint16_t)r->d[7] == 0u && rd8(m, a4 + 6u) == 2u) {        /* 0x020134..0x02013E tst.w d7 ; bne.b $20146 ; cmpi.b #$2, $6(a4) ; bne.b $20146 */
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 4u)); /* 0x020140 addq.w #$4, $12(a2) */
        r->d[7] = 1u;                                              /* 0x020144 moveq #$1, d7 */
    }
    if ((uint16_t)r->d[7] != 2u && rd8(m, a4 + 6u) == 3u) {        /* 0x020146..0x020152 cmpi.w #$2, d7 ; beq.b $2015a ; cmpi.b #$3, $6(a4) ; bne.b $2015a */
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) - 4u)); /* 0x020154 subq.w #$4, $12(a2) */
        r->d[7] = 2u;                                              /* 0x020158 moveq #$2, d7 */
    }

    push_long(m, r, r->d[6]);                                      /* 0x02015A movem.l d6, -(a7) */
    push_long(m, r, 0x00020162u);                                  /* 0x02015E jsr $66de.w (exit boundary) */
    r->pc = 0x000066DEu;
    return 0;
}
