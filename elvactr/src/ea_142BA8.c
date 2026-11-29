/* ROM 0x142BA8: set bit 3 of the byte at (A0) and the low-byte flags of D2/D4,
 * then, when the freeze word at A5+0x34FE is zero, run the shared three-entry
 * sprite-effect body at 0x142BD6 (push sprite commands into the RAM command
 * lists at A5+0x1D00/0x1D04/0x1D08, spending the budgets at A5+0x1CF0/0x1CF4).
 *
 *   142BA8  ori.b #$08,(A0)      142BAC  ori.b #$08,D2
 *   142BB0  ori.b #$08,(A0)      142BB4  ori.b #$08,D2
 *   142BB8  ori.b #$04,D4        142BBC  ori.b #$FF,D4
 *   142BC0  ori.b #$14,D2        142BC4  ori.b #$04,D4
 *   142BC8  ori.b #$FF,D4
 *   142BCC  tst.w A5+0x34FE ; 142BD0 beq.w 0x142BD6 ; 142BD4 rts
 *
 * Body 0x142BD6..0x142CCA (no calls): D0/D1 = object world x/y minus the
 * camera at A5+0x1BC4/0x1BC6; D2/D3 are the sprite x/y, D4 = (A4+0x30)&1
 * picks a tile long from 0x142CCC/0x142CD4. Each of the four sprite blocks is
 * gated by its budget word and, when it fires, pre-decrements the list pointer
 * to build a 10-word command (clr, 1, group, y, x, 0, 0, long tile).
 * 0x142BD6..0x142CCA is shared with the 0x142BCC entry, so it is translated here. */
#include "ea_auto.h"

int Ea_142BA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t off, ptr;

    /* 0x142BA8..0x142BC8: byte flags */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x08u));         /* 142BA8 ori.b #$08,(a0) */
    d2 = (d2 & 0xFFFFFF00u) | ((d2 | 0x08u) & 0xFFu);  /* 142BAC ori.b #$08,d2 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x08u));         /* 142BB0 */
    d2 = (d2 & 0xFFFFFF00u) | ((d2 | 0x08u) & 0xFFu);  /* 142BB4 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 | 0x04u) & 0xFFu);  /* 142BB8 ori.b #$04,d4 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 | 0xFFu) & 0xFFu);  /* 142BBC ori.b #$FF,d4 */
    d2 = (d2 & 0xFFFFFF00u) | ((d2 | 0x14u) & 0xFFu);  /* 142BC0 ori.b #$14,d2 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 | 0x04u) & 0xFFu);  /* 142BC4 */
    d4 = (d4 & 0xFFFFFF00u) | ((d4 | 0xFFu) & 0xFFu);  /* 142BC8 */

    if (rd16(m, a5 + 0x34FEu) != 0u) {                 /* 142BCC tst.w ; 142BD0 beq.w */
        r->d[2] = d2; r->d[4] = d4;
        r->a[7] += 4u;                                 /* 142BD4 rts */
        return 0;
    }

    /* 0x142BD6..0x142BF6: sprite coords relative to the camera, tile index */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x001Eu);           /* 142BD6 move.w $1e(a4),d0 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x0022u);           /* 142BDA move.w $22(a4),d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)); /* 142BDE */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)); /* 142BE2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;                    /* 142BE6 move.w d0,d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;                    /* 142BE8 move.w d1,d3 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x20u);/* 142BEA addi.w #$20,d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 0x00u);/* 142BEE */
    d4 = (d4 & 0xFFFF0000u) | (rd16(m, a4 + 0x0030u) & 1u);    /* 142BF2..142BF6 */

    /* 0x142BFA..0x142C24: group 0x24 command into the A5+0x1D00 list */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        ptr = rd32(m, a5 + 0x1D00u);                   /* 142C00 movea.l $1d00(a5),a0 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C04 clr.w -(a0) */
        wr16(m, ptr - 2u, 0x0001u); ptr -= 2u;         /* 142C06 move.w #$1,-(a0) */
        wr16(m, ptr - 2u, 0x0024u); ptr -= 2u;         /* 142C0A move.w #$24,-(a0) */
        wr16(m, ptr - 2u, (uint16_t)d3); ptr -= 2u;    /* 142C0E move.w d3,-(a0) */
        wr16(m, ptr - 2u, (uint16_t)d2); ptr -= 2u;    /* 142C10 move.w d2,-(a0) */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C12 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C14 */
        off = 0x142CCCu + (uint32_t)(uint16_t)d4 * 4u; /* 142C16 (d32,PC,D4.w*4) */
        wr32(m, ptr - 4u, rd32(m, off)); ptr -= 4u;
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 142C1E subq.w */
        a0 = ptr;
        wr32(m, a5 + 0x1D00u, ptr);                    /* 142C22 move.l a0,$1d00(a5) */
    }

    /* 0x142C26..0x142C64: group 0x24 command, tile table 0x142CD4 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;                    /* 142C26 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;                    /* 142C28 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x00u);/* 142C2A */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 0x08u);/* 142C2E */
    d4 = (d4 & 0xFFFF0000u) | (rd16(m, a4 + 0x0030u) & 1u);    /* 142C32..142C36 */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {                 /* 142C3A tst.w ; 142C3E beq.b */
        ptr = rd32(m, a5 + 0x1D00u);                   /* 142C40 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C44 */
        wr16(m, ptr - 2u, 0x0001u); ptr -= 2u;         /* 142C46 */
        wr16(m, ptr - 2u, 0x0024u); ptr -= 2u;         /* 142C4A */
        wr16(m, ptr - 2u, (uint16_t)d3); ptr -= 2u;    /* 142C4E */
        wr16(m, ptr - 2u, (uint16_t)d2); ptr -= 2u;    /* 142C50 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C52 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C54 */
        off = 0x142CD4u + (uint32_t)(uint16_t)d4 * 4u; /* 142C56 (d8,PC,D4.w*4) */
        wr32(m, ptr - 4u, rd32(m, off)); ptr -= 4u;
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 142C5E */
        a0 = ptr;
        wr32(m, a5 + 0x1D00u, ptr);                    /* 142C62 */
    }

    /* 0x142C66..0x142C9A: group 0x2A fixed-tile command */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;                    /* 142C66 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;                    /* 142C68 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x90u);/* 142C6A */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 0x20u);/* 142C6E */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {                 /* 142C72 tst.w ; 142C76 beq.b */
        ptr = rd32(m, a5 + 0x1D00u);                   /* 142C78 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C7C */
        wr16(m, ptr - 2u, 0x0001u); ptr -= 2u;         /* 142C7E */
        wr16(m, ptr - 2u, 0x002Au); ptr -= 2u;         /* 142C82 */
        wr16(m, ptr - 2u, (uint16_t)d3); ptr -= 2u;    /* 142C86 */
        wr16(m, ptr - 2u, (uint16_t)d2); ptr -= 2u;    /* 142C88 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C8A */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142C8C */
        wr32(m, ptr - 4u, 0x0004366Eu); ptr -= 4u;     /* 142C8E move.l #$4366e,-(a0) */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 142C94 */
        a0 = ptr;
        wr32(m, a5 + 0x1D00u, ptr);                    /* 142C98 */
    }

    /* 0x142C9C..0x142CC8: group 0x24 command into the A5+0x1D08 list */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;                    /* 142C9C */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;                    /* 142C9E */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {                 /* 142CA0 tst.w ; 142CA4 beq.b */
        ptr = rd32(m, a5 + 0x1D08u);                   /* 142CA6 movea.l $1d08(a5),a0 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142CAA */
        wr16(m, ptr - 2u, 0x0001u); ptr -= 2u;         /* 142CAC */
        wr16(m, ptr - 2u, 0x0024u); ptr -= 2u;         /* 142CB0 */
        wr16(m, ptr - 2u, (uint16_t)d3); ptr -= 2u;    /* 142CB4 */
        wr16(m, ptr - 2u, (uint16_t)d2); ptr -= 2u;    /* 142CB6 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142CB8 */
        wr16(m, ptr - 2u, 0u); ptr -= 2u;              /* 142CBA */
        wr32(m, ptr - 4u, 0x00041EAAu); ptr -= 4u;     /* 142CBC move.l #$41eaa,-(a0) */
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u)); /* 142CC2 */
        a0 = ptr;
        wr32(m, a5 + 0x1D08u, ptr);                    /* 142CC6 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 142CCA rts */
    return 0;
}
