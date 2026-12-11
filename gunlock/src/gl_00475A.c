/* ROM 0x00475A: start-game transition task; yield, consume credit to init P1/P2 (0x007D70/0x007E3A), queue start sounds, clear tasks (0x0016DE), and fade brightness (0x005834). */
#include "gl_auto.h"

/* ROM 0x026BFA / 0x026C0C: initialize P1 (A5-0x34EC, status 0, X=-0x3000) or P2 (A5-0x33EC, status 1, X=+0x3000) player slot. */
static void sGl_init_player(const f3mem_t *m, f3regs_t *r, int p2)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = p2 ? (a5 - 0x33ECu) : (a5 - 0x34ECu); /* 0x026BFA / 0x026C0C */
    uint16_t d0, off;
    uint32_t a0;

    wr16(m, a4, p2 ? 1u : 0u);                           /* 0x026BFE / 0x026C10 */
    wr32(m, a4 + 0x08u, p2 ? 0x00003000u : 0xFFFFD000u); /* 0x026C00 / 0x026C14 */
    wr32(m, a4 + 0x0Cu, 0xFFFFC000u);                    /* 0x026C1C */
    wr32(m, a4 + 0x10u, 0u);                             /* 0x026C24 */
    d0 = (uint16_t)rd8(m, a5 - 0x5D4Eu);                 /* 0x026C2C..0x026C2E */
    wr16(m, a4 + 0x80u, d0);                             /* 0x026C32 */
    wr16(m, a4 + 0x82u, 0u);                             /* 0x026C36 */
    wr32(m, a4 + 0x04u, 0x00026CD8u);                    /* 0x026C3A */
    wr8(m, a4 + 0x28u, 0u);                              /* 0x026C42 */
    wr8(m, a4 + 0x29u, 0xFFu);                           /* 0x026C46 */
    wr8(m, a4 + 0x85u, 0u);                              /* 0x026C4A */
    wr16(m, a4 + 0xA0u, 0xFFFFu);                        /* 0x026C4E */
    wr32(m, a4 + 0x88u, 0x00008000u);                    /* 0x026C54 */
    wr32(m, a4 + 0x60u, 0x80008000u);                    /* 0x026C5C..0x026C62 */
    wr32(m, a4 + 0x64u, 0x80008000u);                    /* 0x026C66 */
    wr32(m, a4 + 0xA4u, 0xFFFFFFFFu);                    /* 0x026C6A */
    wr16(m, a4 + 0xB0u, 0x0300u);                        /* 0x026C72 */
    wr8(m, a4 + 0xB2u, 1u);                              /* 0x026C78 */
    wr16(m, a4 + 0x98u, 0u);                             /* 0x026C7E */
    wr16(m, a4 + 0x9Cu, 0x0059u);                        /* 0x026C82 */

    d0 = (uint16_t)(rd8(m, a5 - 0x5D4Du) & 3u);          /* 0x026C88..0x026C8C */
    off = rd16(m, 0x00026CB0u + (uint32_t)d0 * 2u);      /* 0x026C90 */
    a0 = 0x00026CB0u + (uint32_t)(int16_t)off;           /* 0x026C96 */
    wr32(m, a4 + 0xD4u, rd32(m, a0));                    /* 0x026C9A */
    if (rd32(m, a4 + 0xD4u) != 0xFFFFFFFFu) {            /* 0x026C9E..0x026CA6 */
        a0 += 4u;                                        /* 0x026CA8 */
    }
    wr32(m, a4 + 0xD8u, a0);                             /* 0x026CAA */

    r->d[0] = set_word(0x80008000u, off);
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                       /* 0x026CAE rts */
}

/* ROM 0x005834: fade palette brightness at A5-0x7F16 (with D7 bit 31 set so 0x00559C is called on resume). */
static int sGl_005834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d5w = rd16(m, a5 - 0x7F2Au);
    uint16_t d6w = 3u;
    uint16_t d4w;

    push_long(m, r, r->d[7]);                            /* 0x005834 movem.l d1/d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[1]);

    r->d[7] = 0x80000000u;                               /* 0x005838 move.l #$80000000, d7 */
    wr8(m, a5 - 0x7F14u, 0xFFu);                         /* 0x005846 st.b -$7f14(a5) */
    r->d[7] = set_word(r->d[7], 1u);                     /* 0x00584A move.w #$1, d7 */
    r->d[1] = set_word(r->d[1], d0w);                    /* 0x00584E move.w d0, d1 */

    r->d[6] = 3u;                                        /* 0x005854 moveq #$3, d6 */
    do {
        d5w = (uint16_t)((d5w << 4) | (d5w >> 12));      /* 0x005856 rol.w #$4, d5 */
        d4w = d5w & 0x000Fu;                             /* 0x005858..0x00585A */
        if (d4w < 7u)                                    /* 0x00585E..0x005862 */
            d4w = 7u;                                    /* 0x005864 */
        d4w = (uint16_t)(d4w + 1u);                      /* 0x005866 add.w d7, d4 */
        if (d4w > 0x000Fu)                               /* 0x005868..0x00586C */
            d4w = 0x000Fu;                               /* 0x00586E */
        d5w = (uint16_t)((d5w & 0xFFF0u) + d4w);         /* 0x005870..0x005874 */
        d6w = (uint16_t)(d6w - 1u);                      /* 0x005876 dbra d6, $5856 */
    } while (d6w != 0xFFFFu);

    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x7F16u, d5w);                          /* 0x00587A move.w d5, -$7f16(a5) */

    push_word(m, r, 1u);                                 /* 0x00587E move.w #$1, -(a7) */
    push_long(m, r, 0x00005888u);                        /* 0x005882 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00005888u)                            /* yielded to scheduler after Gl_0016DE cleared tasks */
        return 0;

    /* 0x005888..0x0058AC (no capture resumes past second yield yet, not counted) */
    return -1;
}

int Gl_00475A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cred;

    push_word(m, r, 1u);                                 /* 0x00475A move.w #$1, -(a7) */
    push_long(m, r, 0x00004764u);                        /* 0x00475E jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00004764u)
        return 0;
    r->a[7] += 2u;                                       /* 0x004764 addq.l #$2, a7 */

    cred = rd16(m, a5 - 0x5D9Cu);                        /* 0x004766 tst.w -$5d9c(a5) */
    if (cred == 0u) {                                    /* 0x00476A beq.w $4664 (no capture reaches it yet, not counted) */
        return -1;
    }

    if ((rd8(m, a5 - 0x7F67u) & 0x80u) == 0u) {          /* 0x00476E..0x004774 btst #7, -$7f67(a5) ; bne $4792 */
        wr16(m, a5 - 0x5D9Cu, (uint16_t)(cred - 1u));    /* 0x004776 subq.w #$1, -$5d9c(a5) */
        wr16(m, a5 - 0x5D1Au, 0xFFFFu);                  /* 0x00477A->0x007D70 move.w #$ffff, -$5d1a(a5) */
        push_long(m, r, 0x00004780u);
        sGl_init_player(m, r, 0);                        /* 0x007D76 jmp $26bfa.l */

        push_word(m, r, 1u);                             /* 0x004780 move.w #$1, -(a7) */
        r->a[7] -= 2u;                                   /* 0x004784 move.b #$0, -(a7) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x0000478Eu);                    /* 0x004788 jsr $b5194.l */
        if (Gl_0B5194(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                   /* 0x00478E addq.l #$4, a7 */
    } else {
        if (rd8(m, a5 - 0x5D52u) != 0u || (rd8(m, a5 - 0x7F65u) & 0x80u) != 0u) { /* 0x004792..0x0047A0 */
            return -1;                                   /* 0x004664 (no capture reaches it yet, not counted) */
        }
        wr16(m, a5 - 0x5D9Cu, (uint16_t)(cred - 1u));    /* 0x0047A4 subq.w #$1, -$5d9c(a5) */
        wr16(m, a5 - 0x5D18u, 0xFFFFu);                  /* 0x0047A8->0x007E3A move.w #$ffff, -$5d18(a5) */
        push_long(m, r, 0x000047AEu);
        sGl_init_player(m, r, 1);                        /* 0x007E40 jmp $26c0c.l */

        push_word(m, r, 1u);                             /* 0x0047AE move.w #$1, -(a7) */
        r->a[7] -= 2u;                                   /* 0x0047B2 move.b #$1, -(a7) */
        wr8(m, r->a[7], 1u);
        push_long(m, r, 0x000047BCu);                    /* 0x0047B6 jsr $b5194.l */
        if (Gl_0B5194(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                   /* 0x0047BC addq.l #$4, a7 */
    }

    push_word(m, r, 0x005Du);                            /* 0x0047BE move.w #$5d, -(a7) */
    push_long(m, r, 0x000047C8u);                        /* 0x0047C2 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                       /* 0x0047C8 addq.l #$2, a7 */

    push_long(m, r, 0x000047D0u);                        /* 0x0047CA jsr $b5890.l */
    if (Gl_0B5890(m, r) < 0)
        return -1;

    push_long(m, r, 0x000047D6u);                        /* 0x0047D0 jsr $16de.l */
    if (Gl_0016DE(m, r) < 0)
        return -1;

    r->d[0] = 0u;                                        /* 0x0047D6 moveq #$0, d0 */
    push_long(m, r, 0x000047DCu);                        /* 0x0047D8 jsr $5834(pc) */
    return sGl_005834(m, r);
}
