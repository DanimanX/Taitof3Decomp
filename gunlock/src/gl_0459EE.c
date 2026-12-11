/* ROM 0x0459EE: arm the second shadow sub-block's extend-out motion script
 * (handler 0x045A16, state 2, script at ROM 0x45AD8, initial angle 0xC000) and
 * fall straight into 0x045A16. */
#include "gl_auto.h"

/* ROM 0x045A16: advance the second shadow's extend-out script and run 0x045CF8. */
static int sub_045A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x128u) - 1u); /* 0x045A16 subq.w #1,$128(a4) */
    wr16(m, a4 + 0x128u, timer);

    if ((int16_t)timer < 0) {                           /* 0x045A1A bpl.b $45a64 */
        r->a[0] = rd32(m, a4 + 0x134u);                 /* 0x045A1C movea.l $134(a4),a0 */
        uint16_t cmd = rd16(m, r->a[0]);                /* 0x045A20 move.w (a0)+,d0 */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if ((int16_t)cmd < 0) {                         /* 0x045A22 bpl.b $45a3a */
            /* 0x045A24/0x045AC6 (no capture reaches it yet, not counted). */
            return -1;
        }
        wr16(m, a4 + 0x128u, cmd);                      /* 0x045A3A move.w d0,$128(a4) */
        wr16(m, a4 + 0x130u, rd16(m, r->a[0]));         /* 0x045A3E move.w (a0)+,$130(a4) */
        r->a[0] += 2u;
        uint16_t angle = rd16(m, r->a[0]);              /* 0x045A42 move.w (a0)+,d0 */
        r->a[0] += 2u;
        uint16_t even_angle = angle & 0xFFFEu;          /* 0x045A44 bclr #$0,d0 */
        if ((angle & 1u) != 0u)                         /* 0x045A48 beq.b $45a4e */
            wr16(m, a4 + 0x12Eu, even_angle);           /* 0x045A4A move.w d0,$12e(a4) */
        wr8(m, a4 + 0x12Du, (uint8_t)(even_angle >> 8)); /* 0x045A4E lsr.w #8,d0 ; 0x045A50 move.b d0,$12d(a4) */
        wr16(m, a4 + 0x132u, rd16(m, r->a[0]));         /* 0x045A54 move.w (a0)+,$132(a4) */
        r->a[0] += 2u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x045A58 move.w (a0)+,d0 ; 0x045A5A ext.l d0 */
        r->a[0] += 2u;
        wr32(m, a4 + 0x114u, r->d[0]);                  /* 0x045A5C move.l d0,$114(a4) */
        wr32(m, a4 + 0x134u, r->a[0]);                  /* 0x045A60 move.l a0,$134(a4) */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x12Eu));  /* 0x045A64 move.w $12e(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x130u));  /* 0x045A68 move.w $130(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x12Du); /* 0x045A6C move.b $12d(a4),d2 */
    push_long(m, r, 0x045A76u);                         /* 0x045A70 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x12Eu, (uint16_t)r->d[0]);            /* 0x045A76 move.w d0,$12e(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x12Eu); /* 0x045A7A move.b $12e(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x132u));  /* 0x045A7E move.w $132(a4),d1 */
    push_long(m, r, 0x045A88u);                         /* 0x045A82 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    r->d[0] -= rd32(m, a4 + 0x10Cu);                    /* 0x045A88 sub.l $10c(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x110u);                    /* 0x045A8C sub.l $110(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x045A90..045A92 asr.l #2,d0 ; asr.l #2,d0 */
    wr32(m, a4 + 0x10Cu, rd32(m, a4 + 0x10Cu) + r->d[0]); /* 0x045A94 add.l d0,$10c(a4) */
    wr32(m, a4 + 0x110u, rd32(m, a4 + 0x110u) + r->d[1]); /* 0x045A98 add.l d1,$110(a4) */
    r->d[0] = rd32(m, a4 + 0x10Cu);                     /* 0x045A9C movem.l $10c(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x110u);
    r->d[2] = rd32(m, a4 + 0x114u);
    wr32(m, a4 + 0x118u, rd32(m, a4 + 0x118u) + r->d[0]); /* 0x045AA2 add.l d0,$118(a4) */
    wr32(m, a4 + 0x11Cu, rd32(m, a4 + 0x11Cu) + r->d[1]); /* 0x045AA6 add.l d1,$11c(a4) */
    uint32_t z = rd32(m, a4 + 0x120u) + r->d[2];        /* 0x045AAA add.l d2,$120(a4) */
    wr32(m, a4 + 0x120u, z);
    if ((int32_t)z > (int32_t)0xFFFFEC00u)              /* 0x045AAE cmpi.l #$ffffec00,$120(a4) ; ble.w $45cf8 */
        wr32(m, a4 + 0x120u, 0xFFFFEC00u);              /* 0x045ABA move.l #$ffffec00,$120(a4) */
    return Gl_045CF8(m, r);                             /* 0x045AC2 bra.w $45cf8 */
}

int Gl_0459EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x00F4u, 0x00045A16u);                 /* 0x0459EE move.l #$45a16,$f4(a4) */
    wr16(m, a4 + 0x00F0u, 0x0002u);                     /* 0x0459F6 move.w #$2,$f0(a4) */
    wr32(m, a4 + 0x0110u, 0xFFFFFE00u);                 /* 0x0459FC move.l #$fffffe00,$110(a4) */
    wr16(m, a4 + 0x012Eu, 0xC000u);                     /* 0x045A04 move.w #$c000,$12e(a4) */
    wr32(m, a4 + 0x0134u, 0x00045AD8u);                 /* 0x045A0A move.l #$45ad8,$134(a4) */
    wr16(m, a4 + 0x0128u, 0x0000u);                     /* 0x045A12 clr.w $128(a4) */
    return sub_045A16(m, r);                            /* falls through into 0x045A16 */
}
