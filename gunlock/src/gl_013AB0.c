/* ROM 0x013AB0: Set up layer callbacks, launch stage tasks and accelerate the scroll. */
#include "gl_auto.h"

/* The dispatch at 0x01320E also receives the initial layer states installed
 * at 0x013B04 and 0x013B0C. Gl_013C96 handles both initializers and ticks. */
static int stage_layers(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);                              /* 0x01320E */
    for (unsigned i = 0; i < 5; ++i) {                    /* 0x013210..0x013248 */
        r->a[4] = r->a[5] - 0x4724u + 0x200u*i;
        uint32_t pc = rd32(m, r->a[4]);
        if (!pc) continue;
        uint32_t ret = 0x01321Cu + 12u*i;
        push_long(m, r, ret);
        r->pc = pc;
        if (Gl_013C96(m, r) || r->pc != ret) return -1;
    }
    r->a[6] = rd32(m, r->a[7]);                            /* 0x01324C */
    r->a[7] += 8u;                                         /* 0x01324E */
    return 0;
}

/* Gl_0016AA stops after pushing the diagnostic return PC when every
 * slot is occupied. Finish that path, including the nested RTS. */
static int start_task(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    if (!Gl_0016AA(m, r)) return 0;
    if (r->a[7] != sp - 4u || rd32(m, r->a[7]) != 0x0016CEu) return -1;
    if (Gl_0019E8(m, r)) return -1;                         /* 0x0016C8 */
    r->a[7] += 4u;                                         /* 0x0016CE */
    return 0;
}

int Gl_013AB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d;
    switch (r->pc) {
    case 0x013AB2u: goto L013AB2;
    case 0x013B02u: goto L013B02;
    case 0x013BBCu: goto L013BBC;
    case 0x013C1Au: goto L013C1A;
    default: break;
    }
    d[7] = 0xFFFFFFFFu;                                    /* 0x013AB0 */

L013AB2:
    push_long(m, r, d[7]);                                 /* 0x013AB2 */
    wr16(m, a[5] - 0x7F18u, 0x700Bu);                      /* 0x013AB6 */
    wr16(m, a[5] - 0x7F1Au, 0x7008u);                      /* 0x013ABC */
    wr16(m, a[5] - 0x7F1Cu, 0xB005u);                      /* 0x013AC2 */
    wr16(m, a[5] - 0x7F1Eu, 0x7002u);                      /* 0x013AC8 */
    wr16(m, a[5] - 0x7F20u, 0xEEAEu);                      /* 0x013ACE */
    push_long(m, r, 0x013ADAu);                            /* 0x013AD4 */
    if (Gl_013048(m, r)) return -1;
    push_long(m, r, 0x013AE0u);                            /* 0x013ADA */
    if (Gl_01306C(m, r)) return -1;
    push_long(m, r, 0x013AE6u);                            /* 0x013AE0 */
    if (Gl_028C7C(m, r)) return -1;
    wr32(m, a[5] - 0x2964u, 0);                            /* 0x013AE6 */
    push_long(m, r, 0x013AEEu);                            /* 0x013AEA */
    if (Gl_0132B6(m, r)) return -1;
    push_long(m, r, 0x013AF4u);                            /* 0x013AEE */
    if (Gl_028D14(m, r)) return -1;
    push_long(m, r, 0x013AF8u);                            /* 0x013AF4 */
    if (Gl_01320E(m, r)) return -1;
    push_word(m, r, 1u);                                   /* 0x013AF8 */
    push_long(m, r, 0x013B02u);                            /* 0x013AFC */
    return Gl_0014F2(m, r);

L013B02:
    a[7] = a[7] + 2u;                                      /* 0x013B02 */
    wr32(m, a[5] - 0x4124u, 0x13E24u);                     /* 0x013B04 */
    wr32(m, a[5] - 0x4324u, 0x14038u);                     /* 0x013B0C */
    d[7] = rd32(m, a[7]);                                  /* 0x013B14 */
    a[7] += 4;
    /* 0x013B18 tst.w d7 */
    if ((int16_t)d[7] >= 0) goto L013B66;                  /* 0x013B1A */
    push_long(m, r, 0xA1306u);                             /* 0x013B1C */
    push_word(m, r, 0xCu);                                 /* 0x013B22 */
    push_long(m, r, 0x013B2Cu);                            /* 0x013B26 */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B2C */
    push_long(m, r, 0xA11FAu);                             /* 0x013B2E */
    push_word(m, r, 0xBu);                                 /* 0x013B34 */
    push_long(m, r, 0x013B3Eu);                            /* 0x013B38 */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B3E */
    push_long(m, r, 0xA108Au);                             /* 0x013B40 */
    push_word(m, r, 0xBu);                                 /* 0x013B46 */
    push_long(m, r, 0x013B50u);                            /* 0x013B4A */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B50 */
    push_long(m, r, 0xA11A4u);                             /* 0x013B52 */
    push_word(m, r, 0xBu);                                 /* 0x013B58 */
    push_long(m, r, 0x013B62u);                            /* 0x013B5C */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B62 */
    goto L013B9C;                                          /* 0x013B64 */

L013B66:
    push_long(m, r, 0xA1306u);                             /* 0x013B66 */
    push_word(m, r, 0xCu);                                 /* 0x013B6C */
    push_long(m, r, 0x013B76u);                            /* 0x013B70 */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B76 */
    push_long(m, r, 0xA11FAu);                             /* 0x013B78 */
    push_word(m, r, 0xBu);                                 /* 0x013B7E */
    push_long(m, r, 0x013B88u);                            /* 0x013B82 */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B88 */
    push_long(m, r, 0xA10C4u);                             /* 0x013B8A */
    push_word(m, r, 0xBu);                                 /* 0x013B90 */
    push_long(m, r, 0x013B9Au);                            /* 0x013B94 */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013B9A */

L013B9C:
    push_long(m, r, 0x146AEu);                             /* 0x013B9C */
    push_word(m, r, 1u);                                   /* 0x013BA2 */
    push_long(m, r, 0x013BACu);                            /* 0x013BA6 */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013BAC */
    push_long(m, r, a[6]);                                 /* 0x013BAE */
    a[6] = a[7];
    a[7] -= 16;
    wr32(m, a[6] - 0x10u, 0xC0u);                          /* 0x013BB2 */
    d[7] = 0u;                                             /* 0x013BBA */

L013BBC:
    push_long(m, r, d[7]);                                 /* 0x013BBC */
    push_long(m, r, 0x013BC6u);                            /* 0x013BC0 */
    if (Gl_028C7C(m, r)) return -1;
    d[0] = rd32(m, a[6] - 0x10u);                          /* 0x013BC6 */
    wr32(m, a[5] - 0x2964u, rd32(m, a[5] - 0x2964u) + d[0]); /* 0x013BCA */
    /* 0x013BCE cmpi.l #$c0, d0 */
    if ((uint32_t)d[0] == (uint32_t)0xC0u) goto L013BFE;   /* 0x013BD4 */
    wr32(m, a[5] - 0x3D20u, 0u);                           /* 0x013BD6 */
    d[0] = rd32(m, a[5] - 0x3D1Cu);                        /* 0x013BDE */
    d[0] = d[0] - 0x40u;                                   /* 0x013BE2 */
    /* 0x013BE8 cmpi.l #$9700, d0 */
    if ((int32_t)d[0] >= (int32_t)0x9700u) goto L013BF6;   /* 0x013BEE */
    d[0] = 0x9700u;                                        /* 0x013BF0 */

L013BF6:
    wr32(m, a[5] - 0x3D1Cu, d[0]);                         /* 0x013BF6 */
    push_long(m, r, 0x013BFEu);                            /* 0x013BFA */
    if (Gl_01327A(m, r)) return -1;

L013BFE:
    push_long(m, r, 0x013C02u);                            /* 0x013BFE */
    if (Gl_0132B6(m, r)) return -1;
    push_long(m, r, 0x013C08u);                            /* 0x013C02 */
    if (Gl_028CA8(m, r)) return -1;
    push_long(m, r, 0x013C0Cu);                            /* 0x013C08 */
    if (stage_layers(m, r)) return -1;
    d[7] = rd32(m, a[7]);                                  /* 0x013C0C */
    a[7] += 4;
    push_word(m, r, 1u);                                   /* 0x013C10 */
    push_long(m, r, 0x013C1Au);                            /* 0x013C14 */
    return Gl_0014F2(m, r);

L013C1A:
    a[7] = a[7] + 2u;                                      /* 0x013C1A */
    /* 0x013C1C cmpi.l #$102e00, -$2964(a5) */
    if ((int32_t)rd32(m, a[5] - 0x2964u) < (int32_t)0x102E00u) goto L013C3E; /* 0x013C24 */
    d[0] = rd32(m, a[6] - 0x10u);                          /* 0x013C26 */
    d[0] = d[0] + 3u;                                      /* 0x013C2A */
    /* 0x013C2C cmpi.l #$400, d0 */
    if ((int32_t)d[0] < (int32_t)0x400u) goto L013C3A;     /* 0x013C32 */
    d[0] = 0x400u;                                         /* 0x013C34 */

L013C3A:
    wr32(m, a[6] - 0x10u, d[0]);                           /* 0x013C3A */

L013C3E:
    /* 0x013C3E cmpi.l #$f9000, -$2964(a5) */
    if ((int32_t)rd32(m, a[5] - 0x2964u) < (int32_t)0xF9000u) goto L013C5C; /* 0x013C46 */
    /* 0x013C48 btst.b #$1, d7 */
    if ((uint32_t)(d[7] & 2u) != 0) goto L013C5C;          /* 0x013C4C */
    d[7] = (d[7] & ~255u) | (uint8_t)(d[7] | 2u);          /* 0x013C4E */
    push_long(m, r, 0x013C58u);                            /* 0x013C52 */
    if (Gl_005AB2(m, r)) return -1;
    wr8(m, a[5] - 0x473Eu, 255u);                          /* 0x013C58 */

L013C5C:
    /* 0x013C5C cmpi.l #$fea00, -$2964(a5) */
    if ((int32_t)rd32(m, a[5] - 0x2964u) < (int32_t)0xFEA00u) goto L013C82; /* 0x013C64 */
    /* 0x013C66 btst.b #$0, d7 */
    if ((uint32_t)(d[7] & 1u) != 0) goto L013C82;          /* 0x013C6A */
    d[7] = (d[7] & ~255u) | (uint8_t)(d[7] | 1u);          /* 0x013C6C */
    push_long(m, r, 0x13D9Eu);                             /* 0x013C70 */
    push_word(m, r, 1u);                                   /* 0x013C76 */
    push_long(m, r, 0x013C80u);                            /* 0x013C7A */
    if (start_task(m, r)) return -1;
    a[7] = a[7] + 6u;                                      /* 0x013C80 */

L013C82:
    /* 0x013C82 cmpi.l #$400, -$10(a6) */
    if (rd32(m, a[6] - 0x10u) != 0x400u) {                 /* 0x013C8A */
        r->pc = 0x013BBCu;
        return 0;
    }
    r->pc = (int32_t)rd32(m, a[5] - 0x2964u) < 0x118000 ? 0x013BBCu : 0x013C9Au; /* 0x013C8E */
    return 0; /* 0x013C96 blt */
}
