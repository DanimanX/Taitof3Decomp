/* ROM 0x0455FA: spawn the third weapon sub-block object (group 0x1E, arg 0x90001)
 * via 0x03A3B8 at A4+0x8/+0xC shifted by -0xE600/+0x3A00, bind it to A4+0x284..0x28C,
 * install 0x045632 at A4+0x288 and fall through into 0x045632. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte slot in bank 0x414208 / 0x418A08. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                               /* 0x03A3DE lea.l $418a08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                               /* 0x03A3E8 lea.l -$180(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A3EC tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A3F0 dbra d7,$3a3e8 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3F6 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 lea.l $414208.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A3CA tst.w (a1) */
                break;
            a1 += 0x180u;                               /* 0x03A3CE lea.l $180(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A3D2 dbra d7,$3a3ca */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3D8 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
}

int Gl_0455FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x0455FA movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x0000E600u;                             /* 0x045600 subi.l #$e600,d0 */
    r->d[1] += 0x00003A00u;                             /* 0x045606 addi.l #$3a00,d1 */
    r->d[3] = 0x0000001Eu;                              /* 0x04560C moveq #$1e,d3 */
    r->d[4] = 0x00090001u;                              /* 0x04560E move.l #$90001,d4 */
    push_long(m, r, 0x04561Au);                         /* 0x045614 jsr $3a3b8.l */
    sub_03A3B8(m, r);
    if (r->a[1] == 0u) {                                /* 0x04561A beq.w $4573c */
        /* 0x04573C (no capture reaches it yet, not counted). */
        return -1;
    }
    wr32(m, a4 + 0x284u, r->a[1]);                      /* 0x04561E move.l a1,$284(a4) */
    r->a[0] = a4 + 0x28Cu;                              /* 0x045622 lea.l $28c(a4),a0 */
    wr32(m, r->a[1] + 0x3Cu, r->a[0]);                  /* 0x045626 move.l a0,$3c(a1) */
    wr32(m, a4 + 0x288u, 0x00045632u);                  /* 0x04562A move.l #$45632,$288(a4) */
    return Gl_045632(m, r);                             /* falls through into 0x045632 */
}
