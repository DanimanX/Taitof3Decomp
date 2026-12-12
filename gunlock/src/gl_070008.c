/* ROM 0x070008: Clamp the target position and steer the actor through its animation phases. */
#include "gl_auto.h"


int Gl_070008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d;
    switch (r->pc) {
    case 0x07000Au: goto L07000A;
    case 0x0700CAu: goto L0700CA;
    case 0x0700EAu: goto L0700EA;
    case 0x070110u: goto L070110;
    case 0x07018Eu: goto L07018E;
    case 0x0701AEu: goto L0701AE;
    default: break;
    }
    /* The update pointer at 0x06FFDA selects 0x06FFF4. The final word
     * 0x070008 of SUBI.L also decodes as MOVE.L D0,D4 if entered directly. */
    if (r->pc == 0x06FFF4u) {
        d[0] = rd32(m, a[4]+8);                            /* 0x06FFF4 */
        d[1] = rd32(m, a[4]+12);
        uint32_t target = rd32(m, a[4]+0x6C);               /* 0x06FFFA */
        d[2] = rd32(m, target+8) - 0x2800u;                /* 0x070004 */
        d[3] = rd32(m, target+12);
        goto L07000A;
    }
    d[4] = d[0];                                           /* 0x070008 */

L07000A:
    d[3] = d[3] + 0x5000u;                                 /* 0x07000A */
    /* 0x070010 cmpi.l #$ffffa000, d2 */
    if ((int32_t)d[2] >= (int32_t)0xFFFFA000u) goto L070020; /* 0x070016 */
    d[2] = 0xFFFFA000u;                                    /* 0x070018 */
    goto L07002E;                                          /* 0x07001E */

L070020:
    /* 0x070020 cmpi.l #$6000, d2 */
    if ((int32_t)d[2] <= (int32_t)0x6000u) goto L07002E;   /* 0x070026 */
    d[2] = 0x6000u;                                        /* 0x070028 */

L07002E:
    /* 0x07002E cmpi.w #$3, $66(a4) */
    if ((uint16_t)rd16(m, a[4] + 0x66u) == (uint16_t)3u) goto L070046; /* 0x070034 */
    /* 0x070036 cmpi.l #$6000, d3 */
    if ((int32_t)d[3] >= (int32_t)0x6000u) goto L070056;   /* 0x07003C */
    d[3] = 0x6000u;                                        /* 0x07003E */
    goto L070064;                                          /* 0x070044 */

L070046:
    /* 0x070046 cmpi.l #$3000, d3 */
    if ((int32_t)d[3] >= (int32_t)0x3000u) goto L070056;   /* 0x07004C */
    d[3] = 0x3000u;                                        /* 0x07004E */
    goto L070064;                                          /* 0x070054 */

L070056:
    /* 0x070056 cmpi.l #$7000, d3 */
    if ((int32_t)d[3] <= (int32_t)0x7000u) goto L070064;   /* 0x07005C */
    d[3] = 0x7000u;                                        /* 0x07005E */

L070064:
    push_long(m, r, 0x07006Au);                            /* 0x070064 */
    if (Gl_00A6C2(m, r)) return -1;
    /* 0x07006A tst.w $60(a4) */
    if ((int16_t)rd16(m, a[4] + 0x60u) < 0) goto L070076;  /* 0x07006E */
    wr16(m, a[4] + 0x60u, rd16(m, a[4] + 0x60u) - 1u);     /* 0x070070 */
    if ((int16_t)rd16(m, a[4] + 0x60u) >= 0) goto L07007C; /* 0x070074 */

L070076:
    /* 0x070076 cmpi.w #$24, d1 */
    if ((uint16_t)d[1] <= (uint16_t)0x24u) goto L0700B6;   /* 0x07007A */

L07007C:
    wr16(m, a[4] + 0x82u, 0x2C0u);                         /* 0x07007C */
    d[1] = set_word(d[1], 0x140u);                         /* 0x070082 */
    d[2] = (d[2] & ~255u) | (uint8_t)(rd8(m, a[4] + 0x80u)); /* 0x070086 */
    d[2] = (d[2] & ~255u) | (uint8_t)(d[2] - d[0]);        /* 0x07008A */
    d[2] = (d[2] & ~255u) | (uint8_t)(d[2] + 0x18u);       /* 0x07008C */
    /* 0x070090 cmpi.b #$30, d2 */
    if ((uint8_t)d[2] <= (uint8_t)0x30u) goto L0700A2;     /* 0x070094 */
    wr16(m, a[4] + 0x82u, 0x100u);                         /* 0x070098 */
    d[1] = set_word(d[1], 0x500u);                         /* 0x07009E */

L0700A2:
    d[2] = (d[2] & ~255u) | (uint8_t)(d[0]);               /* 0x0700A2 */
    d[0] = set_word(d[0], rd16(m, a[4] + 0x80u));          /* 0x0700A4 */
    push_long(m, r, 0x0700AEu);                            /* 0x0700A8 */
    if (Gl_03A982(m, r)) return -1;
    wr16(m, a[4] + 0x80u, d[0]);                           /* 0x0700AE */
    goto L071D60;                                          /* 0x0700B2 */

L0700B6:
    wr32(m, a[4] + 4u, 0x700CAu);                          /* 0x0700B6 */
    wr16(m, a[4] + 0x7Au, 0);                              /* 0x0700BE */
    wr32(m, a[4] + 0x7Cu, 0x701E6u);                       /* 0x0700C2 */

L0700CA:
    push_long(m, r, 0x0700CEu);                            /* 0x0700CA */
    if (Gl_073542(m, r)) return -1;
    if ((int16_t)rd16(m, a[4]+0x7Au) >= 0) goto L071DE0;   /* 0x0700CE */
    wr32(m, a[4] + 4u, 0x700EAu);                          /* 0x0700D2 */
    d[0] = set_word(d[0], rd16(m, a[5] - 0x5CF0u));        /* 0x0700DA */
    d[0] = set_word(d[0], (uint16_t)d[0] >> 1u);           /* 0x0700DE */
    d[0] = set_word(d[0], 0u - d[0]);                      /* 0x0700E0 */
    d[0] = set_word(d[0], d[0] + 8u);                      /* 0x0700E2 */
    wr16(m, a[4] + 0x60u, d[0]);                           /* 0x0700E6 */

L0700EA:
    wr16(m, a[4] + 0x60u, rd16(m, a[4] + 0x60u) - 1u);     /* 0x0700EA */
    if ((int16_t)rd16(m, a[4] + 0x60u) >= 0) goto L071D94; /* 0x0700EE */
    wr32(m, a[4] + 4u, 0x70110u);                          /* 0x0700F2 */
    wr16(m, a[4] + 0x7Au, 0);                              /* 0x0700FA */
    wr32(m, a[4] + 0x7Cu, 0x701FAu);                       /* 0x0700FE */
    wr16(m, a[4] + 0x80u, 0xC000u);                        /* 0x070106 */
    wr16(m, a[4] + 0x82u, 0);                              /* 0x07010C */

L070110:
    push_long(m, r, 0x070114u);                            /* 0x070110 */
    if (Gl_073542(m, r)) return -1;
    if ((int16_t)rd16(m, a[4]+0x7Au) < 0) goto L07017A;    /* 0x070114 */
    d[2] = (d[2] & ~255u) | (uint8_t)(0xC0u);              /* 0x070116 */
    d[0] = rd32(m, rd32(m, a[4]+0x6Cu)+8u);                /* 0x07011A */
    d[0] = d[0] - 0x2800u;                                 /* 0x070122 */
    d[0] = d[0] - rd32(m, a[4] + 8u);                      /* 0x070128 */
    d[0] = d[0] + 0x800u;                                  /* 0x07012C */
    /* 0x070132 cmpi.l #$1000, d0 */
    if ((uint32_t)d[0] <= (uint32_t)0x1000u) goto L070148; /* 0x070138 */
    /* 0x07013A tst.l d0 */
    if ((int32_t)d[0] < 0) goto L070144;                   /* 0x07013C */
    d[2] = (d[2] & ~255u) | (uint8_t)(0xDCu);              /* 0x07013E */
    goto L070148;                                          /* 0x070142 */

L070144:
    d[2] = (d[2] & ~255u) | (uint8_t)(0xA4u);              /* 0x070144 */

L070148:
    d[0] = set_word(d[0], rd16(m, a[4] + 0x80u));          /* 0x070148 */
    d[1] = set_word(d[1], 0xE0u);                          /* 0x07014C */
    push_long(m, r, 0x070156u);                            /* 0x070150 */
    if (Gl_03A982(m, r)) return -1;
    wr16(m, a[4] + 0x80u, d[0]);                           /* 0x070156 */
    wr16(m, a[4] + 0x82u, rd16(m, a[4] + 0x82u) + 0x60u);  /* 0x07015A */
    d[0] = set_word(d[0], rd16(m, a[5] - 0x5CF0u));        /* 0x070160 */
    d[0] = set_word(d[0], (uint16_t)d[0] >> 2u);           /* 0x070164 */
    d[0] = set_word(d[0], d[0] + 0x400u);                  /* 0x070166 */
    /* 0x07016A cmp.w $82(a4), d0 */
    if ((uint16_t)d[0] >= (uint16_t)rd16(m, a[4] + 0x82u)) goto L071D2C; /* 0x07016E */
    wr16(m, a[4] + 0x82u, d[0]);                           /* 0x070172 */
    goto L071D2C;                                          /* 0x070176 */

L07017A:
    wr32(m, a[4] + 4u, 0x7018Eu);                          /* 0x07017A */
    wr16(m, a[4] + 0x7Au, 0);                              /* 0x070182 */
    wr32(m, a[4] + 0x7Cu, 0x70234u);                       /* 0x070186 */

L07018E:
    push_long(m, r, 0x070192u);                            /* 0x07018E */
    if (Gl_073542(m, r)) return -1;
    if ((int16_t)rd16(m, a[4]+0x7Au) >= 0) goto L071DE0;   /* 0x070192 */
    wr32(m, a[4] + 4u, 0x701AEu);                          /* 0x070196 */
    wr16(m, a[4] + 0x7Au, 0);                              /* 0x07019E */
    wr32(m, a[4] + 0x7Cu, 0x70242u);                       /* 0x0701A2 */
    wr16(m, a[4] + 0x82u, 0);                              /* 0x0701AA */

L0701AE:
    push_long(m, r, 0x0701B2u);                            /* 0x0701AE */
    if (Gl_073542(m, r)) return -1;
    if ((int16_t)rd16(m, a[4]+0x7Au) < 0) goto L06EF2E;    /* 0x0701B2 */
    d[0] = set_word(d[0], rd16(m, a[4] + 0x80u));          /* 0x0701B6 */
    d[1] = set_word(d[1], 0x800u);                         /* 0x0701BA */
    d[2] = (d[2] & ~255u) | (uint8_t)(0x30u);              /* 0x0701BE */
    push_long(m, r, 0x0701C8u);                            /* 0x0701C2 */
    if (Gl_03A982(m, r)) return -1;
    wr16(m, a[4] + 0x80u, d[0]);                           /* 0x0701C8 */
    wr16(m, a[4] + 0x82u, rd16(m, a[4] + 0x82u) + 8u);     /* 0x0701CC */
    /* 0x0701D2 cmpi.w #$100, $82(a4) */
    if ((uint16_t)rd16(m, a[4] + 0x82u) <= (uint16_t)0x100u) goto L071D60; /* 0x0701D8 */
    wr16(m, a[4] + 0x82u, 0x100u);                         /* 0x0701DC */
    goto L071D60;                                          /* 0x0701E2 */

L06EF2E:
    r->pc = 0x06EF2Eu;
    return 0;

L071D2C:
    r->pc = 0x071D2Cu;
    return 0;

L071D60:
    r->pc = 0x071D60u;
    return 0;

L071D94:
    r->pc = 0x071D94u;
    return 0;

L071DE0:
    r->pc = 0x071DE0u;
    return 0;
}
