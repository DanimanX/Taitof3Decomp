/* ROM 0x067158: set up sprite direction/table registers for A4+0xB0 and tail-jump to 0x047E0A. */
#include "gl_auto.h"

/* ROM 0x047E0A: compute position via Gl_04B65C, advance animation step in (A3), dispatch sprite index and tail-jump to (A3+0xC). */
static int s047E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t a0;
    uint16_t d3w, d5w, d6w;

    push_long(m, r, 0x047E10u);                        /* 0x047E0A jsr $4b65c.l */
    if (Gl_04B65C(m, r) < 0)
        return -1;
    r->d[0] += rd32(m, a4 + 0x0008u);                  /* 0x047E10 add.l $8(a4), d0 */
    r->d[1] += rd32(m, a4 + 0x000Cu);                  /* 0x047E14 add.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x0010u);                   /* 0x047E18 move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x047E1C move.w $46(a4), d3 */

    r->d[2] += 0x00000100u;                            /* 0x047E32 addi.l #$100, d2 */
    a0 = rd32(m, a3 + 0x0004u);                        /* 0x047E38 movea.l $4(a3), a0 */
    r->a[0] = a0;
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));         /* 0x047E3C addq.w #$1, (a3) */
    d6w = rd16(m, a3);                                 /* 0x047E3E move.w (a3), d6 */
    d6w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d6w * 2u); /* 0x047E40 move.w (a0, d6.w*2), d6 */
    if ((int16_t)d6w < 0) {                            /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                  /* 0x047E46 moveq #$0, d6 */
        d6w = 0u;
        wr16(m, a3, 0u);                               /* 0x047E48 clr.w (a3) */
    } else {
        r->d[6] = set_word(r->d[6], d6w);
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);       /* 0x047E4A swap d3 */
    d3w = rd16(m, a3 + 0x0002u);                       /* 0x047E4C move.w $2(a3), d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d5w = (uint16_t)r->d[5];
    switch (d3w) {                                     /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    case 1u:                                           /* 0x047E76 */
        d6w = (uint16_t)(d6w << 4);
        d5w = (uint16_t)(((d5w + 8u) & 0x00FFu) >> 4);
        r->d[5] = set_word(r->d[5], d5w);
        break;
    default:
        /* 0x047E6A / 0x047E82 / 0x047E8A / 0x047EAA (no capture reaches it yet, not counted) */
        return -1;
    }

    d3w = d6w;                                         /* 0x047EAE move.w d6, d3 */
    d6w = (uint16_t)(d6w << 2);                        /* 0x047EB0 lsl.w #$2, d6 */
    d3w = (uint16_t)(d3w + d3w);                       /* 0x047EB2 add.w d3, d3 */
    d6w = (uint16_t)(d6w + d3w);                       /* 0x047EB4 add.w d3, d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);       /* 0x047EB6 swap d3 */
    d3w = (uint16_t)((r->d[3] & 0x00C0u) + 0x0012u);   /* 0x047EB8..0x047EBC */
    r->d[3] = set_word(r->d[3], d3w);
    a0 = rd32(m, a3 + 0x0008u);                        /* 0x047EC0 movea.l $8(a3), a0 */
    r->a[0] = a0 + (uint32_t)(int32_t)(int16_t)d6w;    /* 0x047EC4 adda.w d6, a0 */
    a3 = rd32(m, a3 + 0x000Cu);                        /* 0x047EC6 movea.l $c(a3), a3 */
    r->a[3] = a3;
    if (a3 == 0x00029BD8u)                             /* 0x047ECA jmp (a3) */
        return Gl_029BD8(m, r);
    return -1;
}

int Gl_067158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], 0x0080u);              /* 0x067158 move.w #$80, d0 */
    r->d[1] = 0x0000000Cu;                             /* 0x06715C moveq #$c, d1 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u); /* 0x06715E move.b $38(a4), d5 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((r->d[0] & 0xFFu) + (r->d[5] & 0xFFu)); /* 0x067162 add.b d5, d0 */
    r->a[3] = a4 + 0x00B0u;                            /* 0x067164 lea.l $b0(a4), a3 */
    return s047E0A(m, r);                              /* 0x067168 jmp $47e0a.l */
}
