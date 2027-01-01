/* ROM 0x0A667A: check for 2P challenger join during 1P/demo play and transition into versus mode. */
#include "pb_auto.h"

/* ROM 0x0021AA: send a 2-byte status record (tag byte A6+8, word A6+0xA) via serial ring buffer. */
static int sPb_0021AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t old_a6 = r->a[6];
    uint32_t a6;
    uint8_t d0b;
    int16_t d0s;
    int rc;

    push_long(m, r, old_a6);                        /* 0x0021AA link.w a6,#0 */
    a6 = r->a[7];
    r->a[6] = a6;

    d0b = (uint8_t)(rd8(m, a6 + 8u) | 0xB0u);       /* 0x0021AE..0x0021B2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;                                  /* 0x0021B6 move.b d0,-(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x000021BCu);                   /* 0x0021B8 bsr.w $2488 */
    rc = Pb_002488(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0021BC addq.l #$2,a7 */

    d0s = (int16_t)rd16(m, a6 + 10u);               /* 0x0021BE..0x0021C2 move.w $a(a6),d0 ; ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)d0s;
    push_word(m, r, 2u);                            /* 0x0021C4 move.w #$2,-(a7) */
    push_long(m, r, r->d[0]);                       /* 0x0021C8 move.l d0,-(a7) */
    push_long(m, r, 0x000021CEu);                   /* 0x0021CA bsr.w $242e */
    rc = Pb_00242E(m, r);
    if (rc < 0) return rc;
    r->a[7] += 6u;                                  /* 0x0021CE addq.l #$6,a7 */

    r->a[7] -= 2u;                                  /* 0x0021D0 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000021D8u);                   /* 0x0021D4 bsr.w $2488 */
    rc = Pb_002488(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0021D8 addq.l #$2,a7 */

    r->a[7] = a6;                                   /* 0x0021DA unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0021DC rts */
    return 0;
}

/* ROM 0x0A69CA: poll P1/P2 start buttons (0x407955/0x407959 bit 7) into 0x41F861. */
static int sPb_0A69CA(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x0041F861u, 0u);                        /* 0x0A69CA clr.b $41f861.l */
    if ((rd8(m, 0x00407955u) & 0x80u) != 0u) {      /* 0x0A69D0..0x0A69DA */
        wr8(m, 0x0041F861u, 1u);
    }
    if ((rd8(m, 0x00407959u) & 0x80u) != 0u) {      /* 0x0A69E2..0x0A69EC */
        wr8(m, 0x0041F861u, 2u);
    }
    r->a[7] += 4u;                                  /* 0x0A69F4 rts */
    return 0;
}

static int emit_join_record(const f3mem_t *m, f3regs_t *r, uint8_t side, uint32_t msg_addr,
                            uint32_t ret1, uint32_t ret2)
{
    uint16_t d0w;
    int rc;

    r->a[7] -= 16u;                                 /* movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    d0w = rd16(m, 0x0041F776u);
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);
    r->a[7] -= 2u;                                  /* move.b #side,-(a7) */
    wr8(m, r->a[7], side);
    push_long(m, r, ret1);                          /* jsr $21aa.l */
    rc = sPb_0021AA(m, r);
    if (rc < 0) return rc;
    r->a[7] += 4u;                                  /* addq.l #$4,a7 */

    r->a[1] = msg_addr;
    push_long(m, r, msg_addr);
    r->a[7] -= 2u;                                  /* move.b #side,-(a7) */
    wr8(m, r->a[7], side);
    push_long(m, r, ret2);                          /* jsr $22c4.l */
    rc = Pb_0022C4(m, r);
    if (rc < 0) return rc;
    r->a[7] += 6u;                                  /* addq.l #$6,a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    return 0;
}

int Pb_0A667A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    wr8(m, 0x0041F861u, 0u);                        /* 0x0A667A clr.b $41f861.l */
    if (rd8(m, 0x0040796Au) == 0u) {                /* 0x0A6680..0x0A6686 */
        if (state == 0x0Au) {                       /* 0x0A671A..0x0A6722 */
            push_long(m, r, 0x000A672Au);           /* 0x0A6724 jsr $8d798.l */
            rc = Pb_08D798(m, r);
            if (rc < 0) return rc;
            if (rd8(m, 0x0040AFCAu) != 0u) {        /* 0x0A672A..0x0A6730 */
                push_long(m, r, 0x000A6736u);       /* 0x0A6732 bsr.w $a69ca */
                rc = sPb_0A69CA(m, r);
                if (rc < 0) return rc;
                goto L_0A6712;                      /* 0x0A6736 bra.b $a6712 */
            }
        }
        goto L_0A6712;
    }

    if (state == 0x0Au) {                           /* 0x0A668A..0x0A6692 */
        push_long(m, r, 0x000A669Au);               /* 0x0A6694 jsr $8d798.l */
        rc = Pb_08D798(m, r);
        if (rc < 0) return rc;
        if (rd8(m, 0x0040AFCAu) != 0u) {            /* 0x0A669A..0x0A66A0 */
            push_long(m, r, 0x000A66A6u);           /* 0x0A66A2 bsr.w $a69ca */
            rc = sPb_0A69CA(m, r);
            if (rc < 0) return rc;
            goto L_0A6712;                          /* 0x0A66A6 bra.b $a6712 */
        }
        goto L_0A6712;
    }

    if (rd8(m, 0x0040796Fu) == 0u) {                /* 0x0A66A8..0x0A66AE */
        goto L_0A6712;
    }

    if (mode == 1u) {                               /* 0x0A66B2..0x0A66BA */
        if ((rd8(m, 0x0041F83Fu) & 0x20u) != 0u ||  /* 0x0A66CA..0x0A66D2 */
            (rd8(m, 0x0041F840u) & 0x20u) != 0u) {  /* 0x0A66D6..0x0A66DE */
            goto L_0A6712;
        }
    } else if (mode != 3u) {                        /* 0x0A66BC..0x0A66C6 */
        goto L_0A6712;
    }

    if (state != 1u && state != 2u) {               /* 0x0A66E2..0x0A66F4 */
        goto L_0A6712;
    }

    push_long(m, r, 0x000A66FCu);                   /* 0x0A66F6 jsr $8d798.l */
    rc = Pb_08D798(m, r);
    if (rc < 0) return rc;
    if (rd8(m, 0x0040AFCAu) == 0u) {                /* 0x0A66FC..0x0A6702 */
        goto L_0A6712;
    }

    push_long(m, r, 0x000A6708u);                   /* 0x0A6704 bsr.w $a69ca */
    rc = sPb_0A69CA(m, r);
    if (rc < 0) return rc;

    if (rd8(m, 0x0041F85Eu) == 3u) {                /* 0x0A6708..0x0A6710 */
        goto L_0A6712;
    }

    {
        uint8_t pstate = rd8(m, 0x0041F85Eu);
        uint8_t join = rd8(m, 0x0041F861u);
        int path_a = 0, path_b = 0;

        if (pstate == 1u) {                         /* 0x0A6738..0x0A6740 */
            if (mode == 1u) {                       /* 0x0A6744..0x0A674C */
                if (join == 2u) {                   /* 0x0A6750..0x0A6758 */
                    /* 0x0A675A..0x0A6786 */
                    rc = emit_join_record(m, r, 1u, 0x000A69C0u, 0x000A6770u, 0x000A6784u);
                    if (rc < 0) return rc;
                    path_a = 1;
                }
            } else if (join == 2u) {                /* 0x0A68BC..0x0A68C4 */
                /* 0x0A68C8..0x0A68F4 */
                rc = emit_join_record(m, r, 1u, 0x000A69B6u, 0x000A68DEu, 0x000A68F2u);
                if (rc < 0) return rc;
                path_b = 1;
            }
        } else if (pstate == 2u) {                  /* 0x0A691E..0x0A6926 */
            if (mode == 1u) {                       /* 0x0A692A..0x0A6932 */
                if (join == 1u) {                   /* 0x0A6936..0x0A693E */
                    /* 0x0A6942..0x0A696E */
                    rc = emit_join_record(m, r, 0u, 0x000A69B6u, 0x000A6958u, 0x000A696Cu);
                    if (rc < 0) return rc;
                    path_a = 1;                     /* 0x0A6972 bra.w $a678a */
                }
            } else if (join == 1u) {                /* 0x0A6976..0x0A697E */
                /* 0x0A6982..0x0A69AE */
                rc = emit_join_record(m, r, 0u, 0x000A69B6u, 0x000A6998u, 0x000A69ACu);
                if (rc < 0) return rc;
                path_b = 1;                         /* 0x0A69B2 bra.w $a68f8 */
            }
        }

        if (path_a) {                               /* 0x0A678A..0x0A67BE */
            wr16(m, 0x0041F7E2u, 1u);
            wr16(m, 0x0041F7E4u, rd16(m, 0x0041F76Eu));
            wr16(m, 0x0041F7E6u, 0u);
            wr16(m, 0x0041F7EAu, rd16(m, 0x0041F780u));
            wr16(m, 0x0041F7E8u, rd16(m, 0x0041F77Eu));
            wr16(m, 0x0041F7ECu, rd16(m, 0x0041F776u));
            if (rd16(m, 0x0041F76Eu) == 2u) {       /* 0x0A67C2..0x0A67CA */
                if (rd16(m, 0x0041F7E0u) < 3u) {    /* 0x0A67CC..0x0A67D4 */
                    wr16(m, 0x0041F7E0u, 0u);       /* 0x0A67D6 */
                    wr16(m, 0x0041F7DEu, 0u);       /* 0x0A67DC */
                }
                wr16(m, 0x0041F7EEu, rd16(m, 0x0041F7E0u)); /* 0x0A67E2 */
                wr16(m, 0x0041F7E6u, 0x0012u);      /* 0x0A67EC */
            }
        } else if (path_b) {                        /* 0x0A68F8..0x0A691A */
            wr16(m, 0x0041F7E2u, 3u);
            wr16(m, 0x0041F7E4u, 3u);
            wr16(m, 0x0041F7E6u, 0u);
            wr16(m, 0x0041F7ECu, rd16(m, 0x0041F776u));
        }

        if (path_a || path_b) {                     /* 0x0A67F4..0x0A680E */
            uint8_t d0b = rd8(m, 0x0041F836u);
            uint8_t d1b = rd8(m, 0x0041F837u);
            wr8(m, 0x0041F866u, 1u);
            d0b = (uint8_t)((d0b | d1b) & 0x80u);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (d0b != 0u) {
                wr8(m, 0x0041F866u, 0u);            /* 0x0A6810 clr.b $41f866.l */
            }
            wr8(m, 0x0041F868u, rd8(m, 0x0041F85Eu)); /* 0x0A6816..0x0A68B8 */

            r->a[0] = 0x00413410u;
            wr8(m, r->a[0] + 0x16u, 0u);
            wr8(m, r->a[0] + 0x17u, 0u);
            wr32(m, 0x0041F758u, rd32(m, r->a[0] + 0x78u));
            wr32(m, r->a[0] + 0x78u, 0u);
            wr32(m, 0x0041F6B0u, 0u);

            r->a[0] = 0x00413510u;
            wr8(m, r->a[0] + 0x16u, 0u);
            wr8(m, r->a[0] + 0x17u, 0u);
            wr32(m, 0x0041F75Cu, rd32(m, r->a[0] + 0x78u));
            wr32(m, r->a[0] + 0x78u, 0u);
            wr32(m, 0x0041F6B4u, 0u);

            wr8(m, 0x0041F860u, 1u);
            wr8(m, 0x0041F85Eu, 3u);
            wr8(m, 0x0041F85Fu, rd8(m, 0x0041F85Eu));
            wr8(m, 0x0040AFCAu, 0u);
            wr16(m, 0x0041F76Cu, 2u);
            wr16(m, 0x0041F76Eu, 3u);
            wr16(m, 0x0041F772u, 0x0015u);
            wr8(m, 0x0041F850u, 0u);
            wr8(m, 0x0041F852u, rd8(m, 0x0041F869u));
            wr8(m, 0x0041F851u, 0u);
            wr8(m, 0x0041F853u, rd8(m, 0x0041F86Au));
        }
    }

L_0A6712:
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A6712 clr.b $40afca.l */
    r->a[7] += 4u;                                  /* 0x0A6718 rts */
    return 0;
}
