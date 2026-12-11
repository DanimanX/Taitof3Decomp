/* ROM 0x0AE306: advance camera/scroll interpolation script and transition through ending phases. */
#include "gl_auto.h"

/* ROM 0x0AE404: smooth scroll/camera targets toward desired offsets and update scroll regs. */
static int sGl_0AE404(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = rd32(m, a4 + 0x74u) - rd32(m, a4 + 0x6Cu);    /* 0x0AE404..0x0AE408 */
    if (d0 != 0u)                                       /* 0x0AE40C */
        wr32(m, a4 + 0x6Cu, rd32(m, a4 + 0x6Cu) + (uint32_t)((int32_t)d0 >> 6)); /* 0x0AE40E..0x0AE410 */
    d0 = rd32(m, a4 + 0x6Cu);                           /* 0x0AE414 */
    wr32(m, 0x004000C0u, rd32(m, 0x004000C0u) + d0);    /* 0x0AE418 */

    d0 = rd32(m, a4 + 0x70u) - rd32(m, a4 + 0x68u);    /* 0x0AE41E..0x0AE422 */
    if (d0 != 0u)                                       /* 0x0AE426 */
        wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) + (uint32_t)((int32_t)d0 >> 6)); /* 0x0AE428..0x0AE42A */
    d0 = rd32(m, a4 + 0x68u);                           /* 0x0AE42E */
    wr32(m, 0x004000C4u, rd32(m, 0x004000C4u) + d0);    /* 0x0AE432 */

    d0 = rd32(m, a4 + 0x78u) - rd32(m, a5 - 0x2958u);   /* 0x0AE438..0x0AE43C */
    if (d0 != 0u)                                       /* 0x0AE440 */
        wr32(m, a5 - 0x2958u, rd32(m, a5 - 0x2958u) + (uint32_t)((int32_t)d0 >> 6)); /* 0x0AE442..0x0AE444 */
    d0 = rd32(m, a5 - 0x2958u);                         /* 0x0AE448 */
    wr32(m, a5 - 0x2968u, rd32(m, a5 - 0x2968u) + d0);  /* 0x0AE44C */

    d0 = rd32(m, a4 + 0x7Cu) - rd32(m, a5 - 0x2954u);   /* 0x0AE450..0x0AE454 */
    if (d0 != 0u)                                       /* 0x0AE458 */
        wr32(m, a5 - 0x2954u, rd32(m, a5 - 0x2954u) + (uint32_t)((int32_t)d0 >> 6)); /* 0x0AE45A..0x0AE45C */
    d0 = rd32(m, a5 - 0x2954u);                         /* 0x0AE460 */
    wr32(m, a5 - 0x2964u, rd32(m, a5 - 0x2964u) + d0);  /* 0x0AE464 */

    d0 = rd32(m, a4 + 0x80u) - rd32(m, a5 - 0x2950u);   /* 0x0AE468..0x0AE46C */
    if (d0 != 0u)                                       /* 0x0AE470 */
        wr32(m, a5 - 0x2950u, rd32(m, a5 - 0x2950u) + (uint32_t)((int32_t)d0 >> 6)); /* 0x0AE472..0x0AE474 */
    d0 = rd32(m, a5 - 0x2950u);                         /* 0x0AE478 */
    wr32(m, a5 - 0x2960u, rd32(m, a5 - 0x2960u) + d0);  /* 0x0AE47C */

    r->d[0] = d0;
    push_long(m, r, 0x000AE486u);                       /* 0x0AE480 jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0AE486 rts */
    return 0;
}

int Gl_0AE306(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x60u);                  /* 0x0AE306 move.l $60(a4),d0 */
    uint32_t ptr = rd32(m, a4 + 0x14u);

    r->d[0] = d0;
    if (d0 < rd32(m, ptr + 0x68u)) {                    /* 0x0AE30A..0x0AE312 cmp.l ; bcc */
        uint32_t a0;
        uint32_t v7c;

        ptr = rd32(m, a4 + 0x14u);
        wr16(m, ptr + 0x6Cu, rd16(m, ptr + 0x6Cu) + 1u); /* 0x0AE314 addq.w */
        a0 = rd32(m, a4 + 0x64u);                       /* 0x0AE31C movea.l */
        wr32(m, a4 + 0x74u, rd32(m, a0)); a0 += 4u;     /* 0x0AE320 */
        wr32(m, a4 + 0x70u, rd32(m, a0)); a0 += 4u;     /* 0x0AE324 */
        wr32(m, a4 + 0x78u, rd32(m, a0)); a0 += 4u;     /* 0x0AE328 */
        v7c = rd32(m, a0); a0 += 4u;                    /* 0x0AE32C */
        wr32(m, a4 + 0x7Cu, v7c);
        if ((int32_t)v7c < 0) {                         /* 0x0AE330 bpl.b $ae33c */
            wr16(m, rd32(m, a4 + 0x14u) + 0x6Cu, 0u);   /* 0x0AE332 */
        }
        wr32(m, a4 + 0x80u, rd32(m, a0)); a0 += 4u;     /* 0x0AE33C */
        wr16(m, rd32(m, a4 + 0x14u) + 0x6Eu, rd16(m, a0)); a0 += 2u; /* 0x0AE340 */
        wr32(m, a4 + 0x60u, rd32(m, a0)); a0 += 4u;     /* 0x0AE348 */
        wr32(m, a4 + 0x64u, a0);                        /* 0x0AE34C */
        r->a[0] = a0;
    }

    push_long(m, r, 0x000AE354u);                       /* 0x0AE350 jsr $ae404(pc) */
    if (sGl_0AE404(m, r) < 0)
        return -1;

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) <= 0x1900u) { /* 0x0AE354..0x0AE360 cmpi.l ; bhi */
        r->a[7] += 4u;                                  /* 0x0AE362 rts */
        return 0;
    }

    wr32(m, a4 + 0x04u, 0x000AE3A8u);                   /* 0x0AE364 */
    wr32(m, a4 + 0x74u, 0u);                            /* 0x0AE36C */
    wr32(m, a4 + 0x70u, 0u);                            /* 0x0AE374 */
    wr32(m, a4 + 0x78u, 0u);                            /* 0x0AE37C */
    wr32(m, a4 + 0x7Cu, 0xFFF80000u);                   /* 0x0AE384 */
    wr32(m, a4 + 0x80u, 0u);                            /* 0x0AE38C */
    wr16(m, rd32(m, a4 + 0x14u) + 0x6Cu, 0u);           /* 0x0AE394 */
    wr16(m, rd32(m, a4 + 0x14u) + 0x6Eu, 0u);           /* 0x0AE39E */

    push_long(m, r, 0x000AE3ACu);                       /* 0x0AE3A8 jsr $ae404(pc) */
    if (sGl_0AE404(m, r) < 0)
        return -1;

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) <= 0x1B50u) { /* 0x0AE3AC..0x0AE3B8 cmpi.l ; bhi */
        r->a[7] += 4u;                                  /* 0x0AE3BA rts */
        return 0;
    }

    wr32(m, a4 + 0x04u, 0x000AE3D8u);                   /* 0x0AE3BC */
    wr32(m, 0x004000C4u, rd32(m, 0x004000C4u) + 0x02000000u); /* 0x0AE3C4 */
    wr32(m, 0x004000C0u, rd32(m, 0x004000C0u) + 0x01000000u); /* 0x0AE3CE */
    wr32(m, a5 - 0x2964u, rd32(m, a5 - 0x2964u) + 0x00010000u); /* 0x0AE3D8 */

    push_long(m, r, 0x000AE3E6u);                       /* 0x0AE3E0 jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;

    wr32(m, 0x004000C4u, rd32(m, 0x004000C4u) - 0x00001000u); /* 0x0AE3E6 */
    if ((int16_t)rd16(m, a5 - 0x5CF4u) < 0) {           /* 0x0AE3F0..0x0AE3F4 tst.w ; bmi */
        r->a[0] = 0x00413008u;                          /* 0x0AE3F8 */
        wr16(m, 0x00413008u, 0u);                       /* 0x0AE3FE */
        wr16(m, a4, 0u);                                /* 0x0AE400 */
    }
    r->a[7] += 4u;                                      /* 0x0AE3F6 / 0x0AE402 rts */
    return 0;
}
