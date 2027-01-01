/* ROM 0x0B04CA: Handle aim rotation, shot fire trigger, and velocity lookup. */
#include "pb_auto.h"

/* ROM 0x0B3CC6: Compute aim guide endpoint and trajectory preview metadata. */
static int pb_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a2;
    uint16_t mode = rd16(m, 0x0041F76Eu);
    int flip = ((rd8(m, 0x0041F838u) & 2u) != 0u);
    int16_t d0s;
    uint16_t d1 = 0u;

    r->a[7] -= 32u;                                 /* 0x0B3CC6 movem.l d0-d2/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

    if (mode == 0u) {                               /* 0x0B3CCA..0x0B3CD2 cmpi.w #$0, $41f76e.l ; beq.b $b3d12 */
        if (flip) {                                 /* 0x0B3D12..0x0B3D1A btst.b #$1, $41f838.l ; beq.b $b3d24 */
            a2 = 0x001170C0u;                       /* 0x0B3D1C..0x0B3D22 lea.l $1170c0.l, a2 ; bra.b $b3d2a */
        } else {
            a2 = 0x001172BCu;                       /* 0x0B3D24 lea.l $1172bc.l, a2 */
        }
    } else if (mode == 1u) {                        /* 0x0B3CD4..0x0B3CDC cmpi.w #$1, $41f76e.l ; beq.b $b3cf8 */
        if (flip) {                                 /* 0x0B3CF8..0x0B3D00 btst.b #$1, $41f838.l ; beq.b $b3d0a */
            a2 = 0x00180404u;                       /* 0x0B3D02..0x0B3D08 lea.l $180404.l, a2 ; bra.b $b3d2a */
        } else {
            a2 = 0x00180600u;                       /* 0x0B3D0A..0x0B3D10 lea.l $180600.l, a2 ; bra.b $b3d2a */
        }
    } else {
        if (flip) {                                 /* 0x0B3CDE..0x0B3CE6 btst.b #$1, $41f838.l ; beq.b $b3cf0 */
            a2 = 0x001540E4u;                       /* 0x0B3CE8..0x0B3CEE lea.l $1540e4.l, a2 ; bra.b $b3d2a */
        } else {
            a2 = 0x001542E0u;                       /* 0x0B3CF0..0x0B3CF6 lea.l $1542e0.l, a2 ; bra.b $b3d2a */
        }
    }
    d0s = (int16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3D2A..0x0B3D30 */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)d0s);      /* 0x0B3D32..0x0B3D34 */

    int found = 0;
    for (;;) {
        uint16_t d2 = rd16(m, a2);                  /* 0x0B3D38 move.w (a2), d2 */
        if ((int16_t)d2 < 0) {                      /* 0x0B3D3A bmi.w $b3d6a */
            break;
        }
        uint32_t a3 = a4 + (uint32_t)(int32_t)(int16_t)d2; /* 0x0B3D3E..0x0B3D40 */
        if ((rd8(m, a3) & 0x80u) != 0u) {           /* 0x0B3D42..0x0B3D46 btst.b #$7, (a3); bne.b $b3d54 */
            found = 1;
            break;
        }
        d1 = (uint16_t)(d1 + 1u);                   /* 0x0B3D48 addi.w #$1, d1 */
        a2 += 8u;                                   /* 0x0B3D4C..0x0B3D52 adda.l #$8, a2; bra.b $b3d38 */
    }

    if (found) {
        uint16_t d2 = rd16(m, a2);                  /* 0x0B3D54 */
        uint32_t a1 = a4 + (uint32_t)(int32_t)(int16_t)d2; /* 0x0B3D56..0x0B3D58 */
        wr32(m, 0x0041F680u, a1);                   /* 0x0B3D5A move.l a1, $41f680.l */
        wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));     /* 0x0B3D60..0x0B3D68 move.w $6(a2), $41f78c.l; bra.b $b3d9c */
    } else {
        if (mode == 1u || mode == 0u) {             /* 0x0B3D6A..0x0B3D7C */
            wr16(m, 0x0041F78Cu, 0x2000u);          /* 0x0B3D7E..0x0B3D86 move.w #$2000, $41f78c.l; bra.w $b3e2c */
            goto done;
        }
        wr32(m, 0x0041F680u, 0xFFFFFFFFu);          /* 0x0B3D8A */
        wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));     /* 0x0B3D94 */
    }

    if (mode == 0u) {                               /* 0x0B3D9C..0x0B3DA4 cmpi.w #$0, $41f76e.l ; beq.b $b3de4 */
        if (flip) {                                 /* 0x0B3DE4..0x0B3DEC btst.b #$1, $41f838.l ; beq.b $b3df6 */
            a2 = 0x00132308u;                       /* 0x0B3DEE..0x0B3DF4 lea.l $132308.l, a2 ; bra.b $b3dfc */
        } else {
            a2 = 0x00132504u;                       /* 0x0B3DF6 lea.l $132504.l, a2 */
        }
    } else if (mode == 1u) {                        /* 0x0B3DA6..0x0B3DAE cmpi.w #$1, $41f76e.l ; beq.b $b3dca */
        if (flip) {                                 /* 0x0B3DCA..0x0B3DD2 btst.b #$1, $41f838.l ; beq.b $b3ddc */
            a2 = 0x001A4DDCu;                       /* 0x0B3DD4..0x0B3DDA lea.l $1a4ddc.l, a2 ; bra.b $b3dfc */
        } else {
            a2 = 0x001A4FD8u;                       /* 0x0B3DDC..0x0B3DE2 lea.l $1a4fd8.l, a2 ; bra.b $b3dfc */
        }
    } else {
        if (flip) {                                 /* 0x0B3DB0..0x0B3DB8 btst.b #$1, $41f838.l ; beq.b $b3dc2 */
            a2 = 0x00167B9Cu;                       /* 0x0B3DBA..0x0B3DC0 lea.l $167b9c.l, a2 ; bra.b $b3dfc */
        } else {
            a2 = 0x00167D98u;                       /* 0x0B3DC2..0x0B3DC8 lea.l $167d98.l, a2 ; bra.b $b3dfc */
        }
    }
    d0s = (int16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3DFC..0x0B3E02 */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)d0s);      /* 0x0B3E04..0x0B3E06 */
    a2 += (uint32_t)(int32_t)(int16_t)(10u * d1);   /* 0x0B3E08..0x0B3E0E */
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));           /* 0x0B3E10 */
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));           /* 0x0B3E18 */
    {
        uint16_t d2 = rd16(m, a2);                  /* 0x0B3E20 */
        wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2); /* 0x0B3E22..0x0B3E26 */
    }

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B3E2C movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                  /* 0x0B3E30 rts */
    return 0;
}

/* Push sound ID, call Pb_003C72, and pop the 2-byte arg. */
static int call_003C72(const f3mem_t *m, f3regs_t *r, uint16_t snd, uint32_t ret_pc)
{
    int rc;
    push_word(m, r, snd);
    push_long(m, r, ret_pc);
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;
    return 0;
}

int Pb_0B04CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t substate = rd16(m, 0x0041F772u);
    int check_shoot = 0;
    int force_fire = 0;

    if (mode == 3u || mode == 2u) {                 /* 0x0B04CA..0x0B04DC */
        if (substate == 1u) {                       /* 0x0B04DE..0x0B04E6 cmpi.w #$1, $41f772.l; bne.b $b0512 */
            if (rd16(m, 0x0041F774u) >= 2u) {       /* 0x0B04E8..0x0B04F0 cmpi.w #$2, $41f774.l; bcs.w $b0556 */
                if ((rd8(m, 0x0041F844u) & 0x80u) == 0u) { /* 0x0B04F4..0x0B04FC btst.b #$7, $41f844.l; beq.b $b051c */
                    check_shoot = 1;
                } else if ((rd8(m, 0x0041F832u) & 0x10u) != 0u) { /* 0x0B04FE..0x0B0506 btst.b #$4, $41f832.l; beq.b $b0556 */
                    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & ~0x80u)); /* 0x0B0508..0x0B0510 bclr.b #$7,$41f844.l; bra.b $b0556 */
                }
            }
        } else if (substate == 2u) {                /* 0x0B0512..0x0B051A cmpi.w #$2, $41f772.l; bne.b $b0556 */
            check_shoot = 1;
        }
    } else if (substate == 2u) {                    /* 0x0B0512..0x0B051A cmpi.w #$2, $41f772.l; bne.b $b0556 */
        check_shoot = 1;
    }

    if (check_shoot) {
        if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {  /* 0x0B051C..0x0B0524 btst.b #$0,$41f838.l; bne.b $b0556 */
            if ((rd8(m, 0x0041F841u) & 0x02u) == 0u) { /* 0x0B0526..0x0B052E btst.b #$1,$41f841.l; bne.b $b0556 */
                if ((rd8(m, a0) & 0x08u) != 0u) {   /* 0x0B0530..0x0B0534 btst.b #$3,(a0); beq.b $b0556 */
                    if ((rd8(m, 0x0041F832u) & 0x10u) != 0u) { /* 0x0B0536..0x0B053E btst.b #$4,$41f832.l; bne.b $b0590 */
                        force_fire = 1;
                    } else if (rd8(m, 0x0040AFE4u) == 0u) { /* 0x0B0540..0x0B0546 tst.b $40afe4.l; bne.b $b0556 */
                        uint16_t t = (uint16_t)(rd16(m, a0 + 0x54u) + 1u); /* 0x0B0548 addi.w #$1,$54(a0) */
                        wr16(m, a0 + 0x54u, t);
                        if (t >= 0x0258u) {         /* 0x0B054E..0x0B0554 cmpi.w #$258,$54(a0); bcc.b $b0590 */
                            force_fire = 1;
                        }
                    }
                }
            }
        }
    }

    if (force_fire) {
        int rc;
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0B0590..0x0B0598 btst.b #$7,$41f83e.l; bne.b $b05aa */
            rc = call_003C72(m, r, 0x0001u, 0x000B05A4u); /* 0x0B059A..0x0B05A8 */
        } else {
            rc = call_003C72(m, r, 0x0004u, 0x000B05B4u); /* 0x0B05AA..0x0B05B4 */
        }
        if (rc < 0) return rc;

        if (rd8(m, a0 + 2u) == 0x22u) {             /* 0x0B05B8..0x0B05BE cmpi.b #$22,$2(a0); bne.w $b05d0 */
            if ((rc = call_003C72(m, r, 0x000Eu, 0x000B05CCu)) < 0) return rc; /* 0x0B05C2..0x0B05CC */
        }

        push_long(m, r, 0x000B05D4u);               /* 0x0B05D0 bsr.w $b3cc6 */
        if (pb_0B3CC6(m, r) < 0) return -1;

        wr16(m, a0 + 0x54u, 0u);                    /* 0x0B05D4 clr.w $54(a0) */
        wr8(m, a0 + 0x16u, (uint8_t)(rd8(m, a0 + 0x16u) + 1u)); /* 0x0B05D8 */
        wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x08u) | 0x40u)); /* 0x0B05DC..0x0B05E0 */

        r->a[7] -= 12u;                             /* 0x0B05E4 movem.l d0-d1/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->a[1]);

        uint8_t ang = rd8(m, a0 + 0x10u);
        wr8(m, a0 + 0xE8u, ang);                    /* 0x0B05E8 move.b $10(a0), $e8(a0) */
        uint32_t d0l, d1l;
        if ((int8_t)ang >= 0) {                     /* 0x0B05EE..0x0B05F2 */
            int16_t idx0 = (int16_t)(int8_t)(0x40u - ang) * 4; /* 0x0B05F4..0x0B05FE */
            int16_t idx1 = (int16_t)(idx0 - 0x100); /* 0x0B0600..0x0B0602 */
            d1l = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx1); /* 0x0B0606..0x0B060C */
            d0l = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx0); /* 0x0B0610 */
            d1l |= 0x80000000u;                     /* 0x0B0614..0x0B0618 bset.b #$1f, d1; bra.b $b0642 */
        } else {
            int16_t idx0 = (int16_t)(int8_t)(ang + 0x40u) * 4; /* 0x0B061A..0x0B0624 */
            int16_t idx1 = (int16_t)(idx0 - 0x100); /* 0x0B0626..0x0B0628 */
            d1l = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx1); /* 0x0B062C..0x0B0632 */
            d0l = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx0); /* 0x0B0636 */
            d0l |= 0x80000000u;                     /* 0x0B063A bset.b #$1f, d0 */
            d1l |= 0x80000000u;                     /* 0x0B063E bset.b #$1f, d1 */
        }
        wr32(m, a0 + 0x20u, d0l);                   /* 0x0B0642 */
        wr32(m, a0 + 0x24u, d1l);                   /* 0x0B0646 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B064A movem.l (a7)+, d0-d1/a1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->a[7] += 4u;                              /* 0x0B064E..0x0B06AC rts */
        return 0;
    }

    {
        uint8_t in = rd8(m, 0x0041F831u);
        int dir = 0;                                /* -1 = left, +1 = right */
        if ((in & 0x04u) != 0u) {                   /* 0x0B0556 btst.b #$2, $41f831.l */
            dir = -1;
        } else if ((in & 0x08u) != 0u) {            /* 0x0B0562 btst.b #$3, $41f831.l */
            dir = 1;
        } else if ((in & 0x01u) != 0u) {            /* 0x0B056E btst.b #$0, $41f831.l */
            uint8_t ang = rd8(m, a0 + 0x10u);
            if (ang != 0u) {                        /* 0x0B057A tst.b $10(a0) */
                dir = ((ang & 0x80u) != 0u) ? 1 : -1; /* 0x0B0582..0x0B058C */
            }
        }

        if (dir < 0) {
            int8_t ang = (int8_t)(rd8(m, a0 + 0x10u) - 1u); /* 0x0B0650 */
            if (ang < (int8_t)0xC4) {               /* 0x0B0656..0x0B065C */
                ang = (int8_t)0xC4;                 /* 0x0B065E..0x0B0664 move.b #$c4, $10(a0) ; bra.b $b067a */
            }
            wr8(m, a0 + 0x10u, (uint8_t)ang);
        } else if (dir > 0) {
            int8_t ang = (int8_t)(rd8(m, a0 + 0x10u) + 1u); /* 0x0B0666 */
            if (ang > (int8_t)0x3C) {               /* 0x0B066C..0x0B0672 */
                ang = (int8_t)0x3C;                 /* 0x0B0674 */
            }
            wr8(m, a0 + 0x10u, (uint8_t)ang);
        }

        if (dir != 0) {
            uint8_t d0b = rd8(m, a0 + 0x10u) & 7u;  /* 0x0B067A..0x0B067E */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            if (d0b == 0u) {                        /* 0x0B0682 */
                int rc;
                if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) { /* 0x0B0684..0x0B068C btst.b #$7, $41f83e.l ; bne.b $b069e */
                    rc = call_003C72(m, r, 0x0002u, 0x000B0698u); /* 0x0B068E..0x0B069C */
                } else {
                    rc = call_003C72(m, r, 0x0005u, 0x000B06A8u); /* 0x0B069E..0x0B06A8 */
                }
                if (rc < 0) return rc;
            }
        }
    }

    r->a[7] += 4u;                                  /* 0x0B06AC rts */
    return 0;
}
