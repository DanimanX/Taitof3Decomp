/* ROM 0x007E3A: mark P2 active flag at A5-0x5D18 and initialize P2 player object via 0x026C0C. */
#include "gl_auto.h"

/* ROM 0x026C0C: initialize P2 player object at A5-0x33EC. */
static int sGl_026C0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = a5 - 0x33ECu;                         /* 0x026C0C lea.l -$33ec(a5), a4 */
    uint16_t d0, off;
    uint32_t a0;

    wr16(m, a4, 1u);                                    /* 0x026C10 move.w #$1, (a4) */
    wr32(m, a4 + 0x08u, 0x00003000u);                   /* 0x026C14 move.l #$3000, $8(a4) */
    wr32(m, a4 + 0x0Cu, 0xFFFFC000u);                   /* 0x026C1C move.l #$ffffc000, $c(a4) */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x026C24 move.l #$0, $10(a4) */
    d0 = (uint16_t)rd8(m, a5 - 0x5D4Eu);                /* 0x026C2C..0x026C2E moveq #0,d0 ; move.b -$5d4e(a5),d0 */
    wr16(m, a4 + 0x80u, d0);                            /* 0x026C32 move.w d0, $80(a4) */
    wr16(m, a4 + 0x82u, 0u);                            /* 0x026C36 clr.w $82(a4) */
    wr32(m, a4 + 0x04u, 0x00026CD8u);                   /* 0x026C3A move.l #$26cd8, $4(a4) */
    wr8(m, a4 + 0x28u, 0u);                             /* 0x026C42 sf.b $28(a4) */
    wr8(m, a4 + 0x29u, 0xFFu);                          /* 0x026C46 st.b $29(a4) */
    wr8(m, a4 + 0x85u, 0u);                             /* 0x026C4A sf.b $85(a4) */
    wr16(m, a4 + 0xA0u, 0xFFFFu);                       /* 0x026C4E move.w #$ffff, $a0(a4) */
    wr32(m, a4 + 0x88u, 0x00008000u);                   /* 0x026C54 move.l #$8000, $88(a4) */
    wr32(m, a4 + 0x60u, 0x80008000u);                   /* 0x026C5C..0x026C62 move.l #$80008000,d0 ; move.l d0,$60(a4) */
    wr32(m, a4 + 0x64u, 0x80008000u);                   /* 0x026C66 move.l d0, $64(a4) */
    wr32(m, a4 + 0xA4u, 0xFFFFFFFFu);                   /* 0x026C6A move.l #$ffffffff, $a4(a4) */
    wr16(m, a4 + 0xB0u, 0x0300u);                       /* 0x026C72 move.w #$300, $b0(a4) */
    wr8(m, a4 + 0xB2u, 1u);                             /* 0x026C78 move.b #$1, $b2(a4) */
    wr16(m, a4 + 0x98u, 0u);                            /* 0x026C7E clr.w $98(a4) */
    wr16(m, a4 + 0x9Cu, 0x0059u);                       /* 0x026C82 move.w #$59, $9c(a4) */

    d0 = (uint16_t)(rd8(m, a5 - 0x5D4Du) & 3u);         /* 0x026C88..0x026C8C move.b -$5d4d(a5), d0 ; andi.w #$3, d0 */
    off = rd16(m, 0x00026CB0u + (uint32_t)d0 * 2u);     /* 0x026C90 move.w $26cb0(pc, d0.w*2), d0 */
    a0 = 0x00026CB0u + (uint32_t)(int16_t)off;          /* 0x026C96 lea.l $26cb0(pc, d0.w), a0 */
    wr32(m, a4 + 0xD4u, rd32(m, a0));                   /* 0x026C9A move.l (a0), $d4(a4) */
    if (rd32(m, a4 + 0xD4u) != 0xFFFFFFFFu) {           /* 0x026C9E..0x026CA6 cmpi.l #$ffffffff,$d4(a4) ; beq */
        a0 += 4u;                                       /* 0x026CA8 addq.l #$4, a0 */
    }
    wr32(m, a4 + 0xD8u, a0);                            /* 0x026CAA move.l a0, $d8(a4) */

    r->d[0] = set_word(0x80008000u, off);
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                      /* 0x026CAE rts */
    return 0;
}

int Gl_007E3A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x5D18u, 0xFFFFu);                /* 0x007E3A move.w #$ffff, -$5d18(a5) */
    return sGl_026C0C(m, r);                            /* 0x007E40 jmp $26c0c.l */
}
