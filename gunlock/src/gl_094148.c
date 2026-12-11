/* ROM 0x094148: Queue two palette updates and advance the palette animation. */
#include "gl_auto.h"

int Gl_094148(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x6Cu));     /* 0x094148 move.w */
    r->a[0] = 0x09419Eu + 2u * (int32_t)(int16_t)r->d[0]; /* 0x09414C lea */
    r->d[0] = set_word(r->d[0], 0x4884u);                 /* 0x094152 move.w */
    r->d[1] = set_word(r->d[1], 0xEu);                    /* 0x094156 move.w */
    push_long(m, r, 0x094160u);                           /* 0x09415A jsr */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x70u));      /* 0x094160 move.w */
    r->a[0] = 0x0941F8u + 2u * (int32_t)(int16_t)r->d[0];  /* 0x094164 lea */
    r->d[0] = set_word(r->d[0], 0x493Cu);                  /* 0x09416A move.w */
    r->d[1] = set_word(r->d[1], 0u);                       /* 0x09416E move.w */
    push_long(m, r, 0x094178u);                            /* 0x094172 jsr */
    if (Gl_002C50(m, r) < 0)
        return -1;

    const uint32_t phase1 = rd32(m, a4 + 0x6Cu) - 0x8000u;
    wr32(m, a4 + 0x6Cu, phase1);                          /* 0x094178 subi.l */
    if ((int32_t)phase1 < 0)                             /* 0x094180 bpl */
        wr16(m, a4 + 0x6Cu, 0x1Cu);                      /* 0x094182 move.w */
    const uint32_t phase2 = rd32(m, a4 + 0x70u) + 0x8000u;
    wr32(m, a4 + 0x70u, phase2);                          /* 0x094188 addi.l */
    if ((int16_t)(phase2 >> 16) >= 5)                     /* 0x094190 cmpi.w, 0x094196 blt */
        wr16(m, a4 + 0x70u, 0u);                           /* 0x094198 clr.w */
    r->a[7] += 4u;                                        /* 0x09419C rts */
    return 0;
}
