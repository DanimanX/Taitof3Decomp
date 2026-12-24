/* ROM 0x05C3F8: curtain: move the counter A5+0x672A by one step and show it; negative = finished; ROM 0x05C360: the same for the other regions */
#include "kk_auto.h"

int Kk_05C3F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005C360u: goto L_05C360;
    case 0x0005C3F8u: goto L_05C3F8;
    /* Inject after the region check. This ROM has region 3. */
    case 0x0005C404u: goto L_05C404;
    case 0x0005C42Cu: goto L_05C42C;
    default: goto L_05C3F8;
    }

L_05C360:
    push_long(m, r, r->a[2]);                                          /* 0x05C360 movem.l d1-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    if ((int16_t)r->d[0] < 0) goto L_05C374;                           /* 0x05C364..0x05C366 tst.w d0 ; bmi.w $5c374 */
    goto L_05C388;                                                     /* 0x05C36A bra.w $5c388 */
L_05C36E:
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05C36E movem.l (a7)+, d1-d2/a0-a2 */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05C372 rts  */
    return 0;
L_05C374:
    r->a[0] = a5 + 0x672Au;                                            /* 0x05C374 lea.l $672a(a5), a0 */
    wr16(m, r->a[0], 0x0000u);                                         /* 0x05C378 move.w #$0, (a0) */
    r->a[1] = 0x0005C67Fu;                                             /* 0x05C37C lea.l $5c67f(pc), a1 */
    wr32(m, r->a[0] + 0x4u, r->a[1]);                                  /* 0x05C380 move.l a1, $4(a0) */
    goto L_05C388;                                                     /* 0x05C384 bra.w $5c388 */
L_05C388:
    r->a[0] = a5 + 0x672Au;                                            /* 0x05C388 lea.l $672a(a5), a0 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_05C36E;                  /* 0x05C38C..0x05C38E tst.l (a0) ; bmi.b $5c36e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x05C390 move.w (a0), d0 */
    if ((uint16_t)r->d[0] != 0x0004u) goto L_05C3D0;                   /* 0x05C392..0x05C396 cmpi.w #$4, d0 ; bne.w $5c3d0 */
    r->d[2] = 0u;                                                      /* 0x05C39A moveq #$0, d2 */
    r->d[0] = set_word(r->d[0], 0x0005u);                              /* 0x05C39C move.w #$5, d0 */
L_05C3A0:
    r->a[1] = 0x0061C442u;                                             /* 0x05C3A0 movea.l #$61c442, a1 */
    r->a[1] -= (uint32_t)(int32_t)(int16_t)r->d[2];                    /* 0x05C3A6 suba.w d2, a1 */
    r->d[1] = set_word(r->d[1], 0x0027u);                              /* 0x05C3A8 move.w #$27, d1 */
L_05C3AC:
    r->a[2] = rd32(m, r->a[0] + 0x4u);                                 /* 0x05C3AC movea.l $4(a0), a2 */
    wr8(m, r->a[1], rd8(m, r->a[2]));                                  /* 0x05C3B0 move.b (a2), (a1) */
    r->a[1] -= 2u;                                                     /* 0x05C3B2 subq.w #$2, a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x05C3B4 dbra d1, $5c3ac */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_05C3AC;
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0080u)); /* 0x05C3B8 addi.w #$80, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x05C3BC dbra d0, $5c3a0 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_05C3A0;
    wr16(m, r->a[0], 0x0000u);                                         /* 0x05C3C0 move.w #$0, (a0) */
    r->a[2] += 1u;                                                     /* 0x05C3C4 addq.w #$1, a2 */
    if (rd8(m, r->a[2]) == 0u) goto L_05C3DA;                          /* 0x05C3C6..0x05C3C8 tst.b (a2) ; beq.w $5c3da */
    wr32(m, r->a[0] + 0x4u, r->a[2]);                                  /* 0x05C3CC move.l a2, $4(a0) */
L_05C3D0:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + 0x0001u));          /* 0x05C3D0 addq.w #$1, (a0) */
    r->d[0] = set_word(r->d[0], 0x0000u);                              /* 0x05C3D2 move.w #$0, d0 */
    goto L_05C36E;                                                     /* 0x05C3D6 bra.w $5c36e */
L_05C3DA:
    wr32(m, r->a[0], 0xFFFFFFFFu);                                     /* 0x05C3DA move.l #$ffffffff, (a0) */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x05C3E0 move.w #$ffff, d0 */
    goto L_05C36E;                                                     /* 0x05C3E4 bra.w $5c36e */
L_05C3F8:
    if (rd16(m, 0x001FFFFEu) != 0x0001u) goto L_05C360;                /* 0x05C3F8..0x05C400 cmpi.w #$1, $1ffffe.l ; bne.w $5c360 */
L_05C404:
    push_long(m, r, r->a[3]);                                          /* 0x05C404 movem.l d1-d2/a0-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    if ((int16_t)r->d[0] < 0) goto L_05C418;                           /* 0x05C408..0x05C40A tst.w d0 ; bmi.w $5c418 */
    goto L_05C42C;                                                     /* 0x05C40E bra.w $5c42c */
L_05C412:
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05C412 movem.l (a7)+, d1-d2/a0-a3 */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05C416 rts  */
    return 0;
L_05C418:
    r->a[0] = a5 + 0x672Au;                                            /* 0x05C418 lea.l $672a(a5), a0 */
    wr16(m, r->a[0], 0x0000u);                                         /* 0x05C41C move.w #$0, (a0) */
    r->a[1] = 0x0005C66Bu;                                             /* 0x05C420 lea.l $5c66b(pc), a1 */
    wr32(m, r->a[0] + 0x4u, r->a[1]);                                  /* 0x05C424 move.l a1, $4(a0) */
    goto L_05C42C;                                                     /* 0x05C428 bra.w $5c42c */
L_05C42C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x05C42C andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05C430 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05C432 add.w d0, d0 */
    r->a[3] = rd32(m, 0x0005C3E8u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05C434 movea.l $5c3e8(pc, d0.w), a3 */
    r->a[0] = a5 + 0x672Au;                                            /* 0x05C438 lea.l $672a(a5), a0 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_05C412;                  /* 0x05C43C..0x05C43E tst.l (a0) ; bmi.b $5c412 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x05C440 move.w (a0), d0 */
    if ((uint16_t)r->d[0] != 0x0002u) goto L_05C47E;                   /* 0x05C442..0x05C446 cmpi.w #$2, d0 ; bne.w $5c47e */
    r->d[2] = 0u;                                                      /* 0x05C44A moveq #$0, d2 */
    r->d[0] = set_word(r->d[0], 0x000Au);                              /* 0x05C44C move.w #$a, d0 */
L_05C450:
    r->a[1] = r->a[3];                                                 /* 0x05C450 movea.l a3, a1 */
    r->a[1] -= (uint32_t)(int32_t)(int16_t)r->d[2];                    /* 0x05C452 suba.w d2, a1 */
    r->d[1] = set_word(r->d[1], 0x0013u);                              /* 0x05C454 move.w #$13, d1 */
L_05C458:
    r->a[2] = rd32(m, r->a[0] + 0x4u);                                 /* 0x05C458 movea.l $4(a0), a2 */
    wr8(m, r->a[1] + 0x1u, rd8(m, r->a[2]));                           /* 0x05C45C move.b (a2), $1(a1) */
    r->a[1] -= 4u;                                                     /* 0x05C460 subq.w #$4, a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x05C462 dbra d1, $5c458 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_05C458;
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0080u)); /* 0x05C466 addi.w #$80, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x05C46A dbra d0, $5c450 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_05C450;
    wr16(m, r->a[0], 0x0000u);                                         /* 0x05C46E move.w #$0, (a0) */
    r->a[2] += 1u;                                                     /* 0x05C472 addq.w #$1, a2 */
    if (rd8(m, r->a[2]) == 0u) goto L_05C488;                          /* 0x05C474..0x05C476 tst.b (a2) ; beq.w $5c488 */
    wr32(m, r->a[0] + 0x4u, r->a[2]);                                  /* 0x05C47A move.l a2, $4(a0) */
L_05C47E:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + 0x0001u));          /* 0x05C47E addq.w #$1, (a0) */
    r->d[0] = set_word(r->d[0], 0x0000u);                              /* 0x05C480 move.w #$0, d0 */
    goto L_05C412;                                                     /* 0x05C484 bra.w $5c412 */
L_05C488:
    wr32(m, r->a[0], 0xFFFFFFFFu);                                     /* 0x05C488 move.l #$ffffffff, (a0) */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x05C48E move.w #$ffff, d0 */
    goto L_05C412;                                                     /* 0x05C492 bra.w $5c412 */
}
