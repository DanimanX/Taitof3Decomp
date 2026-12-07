/* ROM 0x003450: top-level coin/credit manager; verifies credit slots <= 9, decodes coin/service input edges via 0x0039D4, and tail-jumps to handler pointer -$5D5A(A5) (0x00349A). */
#include "gl_auto.h"

/* ROM 0x003A36: decode bit D3 of D1/D0 into 2-bit state at (A0). */
static int sGl_003A36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t bit = r->d[3] & 31u;
    uint16_t state = 0u;

    r->a[7] = sp - 12u;                         /* 0x003A36 movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);

    if ((d1 & (1u << bit)) != 0u) {             /* 0x003A3C..0x003A40 */
        state += 1u;
    }
    if ((d0 & (1u << bit)) == 0u) {             /* 0x003A42..0x003A46 */
        state += 2u;
    }
    wr16(m, r->a[0], state);                    /* 0x003A48 move.w d2, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x003A4A movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                          /* 0x003A4E rts */
    return 0;
}

/* ROM 0x0039D4: decode coin/service input edge states from -$5D8C(A5) and -$5D8A(A5). */
static int sGl_0039D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b3;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5D8Cu)); /* 0x0039D4..0x0039D6 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5D8Au)); /* 0x0039DA */

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 0u;
    r->a[0] = a5 - 0x5D86u;
    push_long(m, r, 0x000039EAu);               /* 0x0039E6 bsr.w $3a36 */
    sGl_003A36(m, r);

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;
    r->a[0] = a5 - 0x5D84u;
    push_long(m, r, 0x000039F6u);               /* 0x0039F2 bsr.w $3a36 */
    sGl_003A36(m, r);

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 4u;
    r->a[0] = a5 - 0x5D7Eu;
    push_long(m, r, 0x00003A02u);               /* 0x0039FE bsr.w $3a36 */
    sGl_003A36(m, r);

    b3 = (uint8_t)(rd8(m, a5 - 0x5D1Bu) - 1u);  /* 0x003A02..0x003A06 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | b3;
    if (b3 < 2u) {                              /* 0x003A10 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] += 4u;                              /* 0x003A0E rts */
    return 0;
}

/* ROM 0x003A50: coin chute 1 jam timer (idle clear path). */
static int sGl_003A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, a5 - 0x5D86u) == 2u) {          /* 0x003A58 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 - 0x5D70u, 0u);                   /* 0x003A68 */
    r->a[7] += 4u;                              /* 0x003A6C rts */
    return 0;
}

/* ROM 0x003662: coin chute 1 handler (idle path). */
static int sGl_003662(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00003666u);               /* 0x003662 jsr $3a50(pc) */
    if (sGl_003A50(m, r) < 0) {
        return -1;
    }
    if (rd16(m, r->a[5] - 0x5D86u) == 0u) {     /* 0x00366E (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x003698 rts */
    return 0;
}

/* ROM 0x003A6E: coin chute 2 jam timer (idle clear path). */
static int sGl_003A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, a5 - 0x5D84u) == 2u) {          /* 0x003A76 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 - 0x5D6Fu, 0u);                   /* 0x003A86 */
    r->a[7] += 4u;                              /* 0x003A8A rts */
    return 0;
}

/* ROM 0x00369A: coin chute 2 handler (idle path). */
static int sGl_00369A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000369Eu);               /* 0x00369A jsr $3a6e(pc) */
    if (sGl_003A6E(m, r) < 0) {
        return -1;
    }
    if (rd16(m, r->a[5] - 0x5D84u) == 0u) {     /* 0x0036A6 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0036D0 rts */
    return 0;
}

/* ROM 0x003742: service switch credit 1 handler (idle path). */
static int sGl_003742(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x5D7Eu) == 0u) {     /* 0x00374A (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x003760 rts */
    return 0;
}

/* ROM 0x0037E4: coin meter 1 pulse driver (idle path). */
static int sGl_0037E4(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x5D6Cu) != 0u) {      /* 0x0037EA (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x00382E rts */
    return 0;
}

/* ROM 0x003830: coin meter 2 pulse driver (idle path). */
static int sGl_003830(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x5D6Bu) != 0u) {      /* 0x003836 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x00387A rts */
    return 0;
}

/* ROM 0x003914: update coin lockout bits 0 and 1 of -$5D87(A5) based on whether (A2) < 9. */
static int sGl_003914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flags = rd8(m, a5 - 0x5D87u);

    if (rd16(m, r->a[2]) < 9u) {                /* 0x003914..0x003918 */
        flags |= 0x03u;                         /* 0x003928..0x00392E */
    } else {                                    /* 0x00391A (no capture reaches it yet, not counted) */
        flags &= (uint8_t)~0x03u;
    }
    wr8(m, a5 - 0x5D87u, flags);
    r->a[7] += 4u;                              /* 0x003934 rts */
    return 0;
}

/* ROM 0x00349A: coin/credit handler (mode 1). */
static int sGl_00349A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[2] = a5 - 0x5D9Cu;                     /* 0x00349A */
    r->a[3] = a5 - 0x5D78u;                     /* 0x00349E */
    r->a[4] = a5 - 0x5D94u;                     /* 0x0034A2 */
    push_long(m, r, 0x000034AAu);               /* 0x0034A6 */
    if (sGl_003662(m, r) < 0) {
        return -1;
    }

    if (rd16(m, a5 - 0x5D5Cu) == 2u) {          /* 0x0034C4 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[2] = a5 - 0x5D9Cu;                     /* 0x0034B2 */
    r->a[3] = a5 - 0x5D76u;                     /* 0x0034B6 */
    r->a[4] = a5 - 0x5D90u;                     /* 0x0034BA */
    push_long(m, r, 0x000034C2u);               /* 0x0034BE */
    if (sGl_00369A(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000034D8u);               /* 0x0034D4 */
    if (sGl_003742(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000034DCu);               /* 0x0034D8 */
    if (sGl_0037E4(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000034E0u);               /* 0x0034DC */
    if (sGl_003830(m, r) < 0) {
        return -1;
    }

    r->a[2] = a5 - 0x5D9Cu;                     /* 0x0034E0 */
    push_long(m, r, 0x000034E8u);               /* 0x0034E4 */
    sGl_003914(m, r);

    r->a[7] += 4u;                              /* 0x0034E8 rts */
    return 0;
}

int Gl_003450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t handler;

    if (rd8(m, a5 - 0x5D1Cu) == 0u) {           /* 0x003450..0x003454 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                          /* 0x003488 rts */
        return 0;
    }

    if (rd16(m, a5 - 0x5D9Cu) > 9u ||           /* 0x003456..0x00345C */
        rd16(m, a5 - 0x5D9Au) > 9u ||           /* 0x003460..0x003466 */
        rd16(m, a5 - 0x5D98u) > 9u ||           /* 0x00346A..0x003470 */
        rd16(m, a5 - 0x5D96u) > 9u) {           /* 0x003474..0x00347A (no capture reaches it yet, not counted) */
        return -1;                              /* 0x003418..0x00344E coin error hang */
    }

    push_long(m, r, 0x00003482u);               /* 0x00347E jsr $39d4(pc) */
    if (sGl_0039D4(m, r) < 0) {
        return -1;
    }

    handler = rd32(m, a5 - 0x5D5Au);            /* 0x003482 movea.l -$5d5a(a5), a0 */
    r->a[0] = handler;
    if (handler == 0x0000349Au) {               /* 0x003486 jmp (a0) */
        return sGl_00349A(m, r);
    }
    return -1;                                  /* other coin modes (no capture reaches it yet, not counted) */
}
