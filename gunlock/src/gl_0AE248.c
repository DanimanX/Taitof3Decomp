/* ROM 0x0AE248: initialize ending/credits background scene, load tilemap 0x0B10F6 via 0x013090, and spawn child object 0x70 via 0x03A3B8. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate free object slot (0x414208..0x418A08), initialize from D0-D4/D3, return pointer in A1. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t dir;
    int found = 0;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7, -(a7) */
    dir = (uint8_t)~rd8(m, a5 + 0x6209u);                /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, dir);

    if ((int8_t)dir >= 0) {                              /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;                                /* 0x03A3C0 lea.l $414208.l, a1 */
        d7 = 0x002Fu;                                    /* 0x03A3C6 move.w #$2f, d7 */
        do {
            if (rd16(m, a1) == 0u) {                     /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
                found = 1;
                break;
            }
            a1 += 0x180u;                                /* 0x03A3CE lea.l $180(a1), a1 */
        } while (d7-- != 0u);                            /* 0x03A3D2 dbra d7, $3a3ca */
    } else {
        a1 = 0x00418A08u;                                /* 0x03A3DE lea.l $418a08.l, a1 */
        d7 = 0x002Fu;                                    /* 0x03A3E4 move.w #$2f, d7 */
        do {
            a1 -= 0x180u;                                /* 0x03A3E8 lea.l -$180(a1), a1 */
            if (rd16(m, a1) == 0u) {                     /* 0x03A3EC tst.w (a1) ; beq.b $3a3fc */
                found = 1;
                break;
            }
        } while (d7-- != 0u);                            /* 0x03A3F0 dbra d7, $3a3e8 */
    }

    if (!found) {                                        /* 0x03A3D6/0x03A3F4 (no capture reaches it yet, not counted) */
        r->d[7] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[1] = 0u;
        r->a[7] += 4u;
        return;
    }

    {
        uint16_t type = (uint16_t)r->d[3];
        wr16(m, a1, type);                               /* 0x03A3FC move.w d3, (a1) */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)((int32_t)(int16_t)type * 4))); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);                       /* 0x03A406 movem.l d0-d2, $8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                    /* 0x03A40C move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                         /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                         /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                         /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                    /* 0x03A41C move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                    /* 0x03A422 move.w #$7ff, $26(a1) */
        r->d[7] = rd32(m, r->a[7]);                      /* 0x03A428 move.l (a7)+, d7 */
        r->a[7] += 4u;
        r->a[1] = a1;
        r->a[7] += 4u;                                   /* 0x03A42C rts */
    }
}

int Gl_0AE248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t parent;

    wr32(m, a4 + 4u, 0x000AE306u);                       /* 0x0AE248 move.l #$ae306, $4(a4) */
    push_long(m, r, 0x000AE256u);                        /* 0x0AE250 jsr $aadee.l */
    if (Gl_0AADEE(m, r) < 0)
        return -1;

    wr32(m, 0x004000C4u, 0x00400000u);                   /* 0x0AE256 move.l #$400000, $4000c4.l */
    wr32(m, 0x004000C0u, 0u);                            /* 0x0AE260 clr.l $4000c0.l */
    wr8(m, 0x004000D2u, 0x00u);                          /* 0x0AE266 move.b #$0, $4000d2.l */
    wr8(m, 0x004000CFu, 0x80u);                          /* 0x0AE26E move.b #$80, $4000cf.l */

    r->d[0] = 0u;                                        /* 0x0AE276 moveq #$0, d0 */
    wr32(m, a5 - 0x2968u, 0u);                           /* 0x0AE278 move.l d0, -$2968(a5) */
    wr32(m, a5 - 0x2964u, 0u);                           /* 0x0AE27C move.l d0, -$2964(a5) */
    wr32(m, a5 - 0x2960u, 0u);                           /* 0x0AE280 move.l d0, -$2960(a5) */
    wr32(m, a5 - 0x2958u, 0u);                           /* 0x0AE284 move.l d0, -$2958(a5) */
    wr32(m, a4 + 0x78u, 0u);                             /* 0x0AE288 move.l d0, $78(a4) */
    wr32(m, a5 - 0x2954u, 0x00040000u);                  /* 0x0AE28C move.l #$40000, -$2954(a5) */
    wr32(m, a4 + 0x7Cu, 0x00040000u);                    /* 0x0AE294 move.l #$40000, $7c(a4) */
    wr32(m, a5 - 0x2950u, 0u);                           /* 0x0AE29C move.l d0, -$2950(a5) */
    wr32(m, a4 + 0x80u, 0u);                             /* 0x0AE2A0 move.l d0, $80(a4) */
    wr16(m, a5 - 0x292Eu, 0x0100u);                      /* 0x0AE2A4 move.w #$100, -$292e(a5) */
    wr16(m, a5 - 0x292Au, 0u);                           /* 0x0AE2AA move.w d0, -$292a(a5) */
    wr32(m, a4 + 0x68u, 0u);                             /* 0x0AE2AE move.l d0, $68(a4) */
    wr32(m, a4 + 0x6Cu, 0u);                             /* 0x0AE2B2 move.l d0, $6c(a4) */
    wr32(m, a4 + 0x70u, 0u);                             /* 0x0AE2B6 move.l d0, $70(a4) */
    wr32(m, a4 + 0x74u, 0u);                             /* 0x0AE2BA move.l d0, $74(a4) */

    wr32(m, a4 + 0x60u, rd32(m, 0x000AE488u));           /* 0x0AE2BE..0x0AE2C4 */
    wr32(m, a4 + 0x64u, 0x000AE48Cu);                    /* 0x0AE2C8 move.l a0, $64(a4) */

    r->a[2] = 0x000B10F6u;                               /* 0x0AE2CC lea.l $b10f6.l, a2 */
    r->a[3] = 0x00616000u;                               /* 0x0AE2D2 lea.l $616000.l, a3 */
    push_long(m, r, 0x000AE2DEu);                        /* 0x0AE2D8 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->d[0] = 0x00000016u;                               /* 0x0AE2DE moveq #$16, d0 */
    r->d[3] = set_word(r->d[3], 0x0070u);                /* 0x0AE2E0 move.w #$70, d3 */
    push_long(m, r, 0x000AE2EAu);                        /* 0x0AE2E4 jsr $3a3b8.l */
    sGl_03A3B8(m, r);

    parent = rd32(m, a4 + 0x14u);                        /* 0x0AE2EA move.l $14(a4), $14(a1) */
    wr32(m, r->a[1] + 0x14u, parent);
    wr16(m, parent + 0x6Cu, 1u);                         /* 0x0AE2F0 move.w #$1, ([$14, a4], $6c) */
    wr16(m, parent + 0x6Eu, 0u);                         /* 0x0AE2FA move.w #$0, ([$14, a4], $6e) */
    r->a[7] += 4u;                                       /* 0x0AE304 rts */
    return 0;
}
