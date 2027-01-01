/* ROM 0x000BC8: EEPROM/backup error handler; clears 0x407969, displays "EEPROM ERROR / PUSH TEST SWITCH / TO INITIALIZE" via 0x000E70, copies default config from 0x0313A8/0x031392/0x031394 to 0x4079E8, and clears 0x407A08..0x407A65 via 0x000E32. */
#include "pb_auto.h"

/* ROM 0x000E32: clear 0x5E bytes starting at 0x407A08. */
static int sub_000E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;
    uint32_t d1 = 0u;                               /* 0x000E32 moveq #$0, d1 */

    do {
        wr8(m, 0x00407A08u + d1, 0u);               /* 0x000E34 clr.b $407a08(d1.l) */
        d1 += 1u;                                   /* 0x000E3C addq.l #$1, d1 */
        d0 = 0x5Eu;                                 /* 0x000E3E moveq #$5e, d0 */
    } while ((int32_t)d1 < (int32_t)d0);            /* 0x000E40..0x000E42 cmp.l d0, d1 ; blt.b $e34 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x000E44 rts */
    return 0;
}

/* ROM 0x000E70: display EEPROM error prompt on text plane 0x61C000 via Pb_005688 and wait for Test/Service switch. */
static int sub_000E70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00005688u;
    uint32_t a3 = 0x0061C000u;
    int rc;

    push_long(m, r, r->a[3]);                       /* 0x000E70 move.l a3, -(a7) */
    push_long(m, r, r->a[2]);                       /* 0x000E72 move.l a2, -(a7) */
    r->a[2] = a2;                                   /* 0x000E74 movea.l #$5688, a2 */
    r->a[3] = a3;                                   /* 0x000E7A movea.l #$61c000, a3 */

    push_word(m, r, 0x0008u);                       /* 0x000E80 move.w #$8, -(a7) */
    push_long(m, r, a3 + 0x0798u);                  /* 0x000E84 pea.l $798(a3) */
    push_long(m, r, 0x000313E8u);                   /* 0x000E88 pea.l $313e8.l */
    push_long(m, r, 0x00000E90u);                   /* 0x000E8E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 0x0008u);                       /* 0x000E90 move.w #$8, -(a7) */
    push_long(m, r, a3 + 0x089Cu);                  /* 0x000E94 pea.l $89c(a3) */
    push_long(m, r, 0x000313F9u);                   /* 0x000E98 pea.l $313f9.l */
    push_long(m, r, 0x00000EA0u);                   /* 0x000E9E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 0x0008u);                       /* 0x000EA0 move.w #$8, -(a7) */
    push_long(m, r, a3 + 0x09A2u);                  /* 0x000EA4 pea.l $9a2(a3) */
    push_long(m, r, 0x00031407u);                   /* 0x000EA8 pea.l $31407.l */
    push_long(m, r, 0x00000EB0u);                   /* 0x000EAE jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    r->a[7] += 0x1Eu;                               /* 0x000EB0 lea.l $1e(a7), a7 */

    for (;;) {                                      /* 0x000EB4 bra.b $ebc */
        uint8_t d0b = rd8(m, 0x004A0000u);          /* 0x000EBC move.b $4a0000.l, d0 */
        d0b &= 0x08u;                               /* 0x000EC2 andi.b #$8, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == 0u) break;                       /* 0x000EC6 beq.b $ed4 */
        /* 0x000EC8..0x000ED2 (no capture reaches it yet, not counted) */
        d0b = rd8(m, 0x004A0001u);                  /* 0x000EC8 move.b $4a0001.l, d0 (no capture reaches it yet, not counted) */
        d0b &= 0x02u;                               /* 0x000ECE andi.b #$2, d0 (no capture reaches it yet, not counted) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == 0u) break;                       /* 0x000ED2 bne.b $eb6 (no capture reaches it yet, not counted) */
        wr8(m, 0x004A0000u, 0u);                    /* 0x000EB6 clr.b $4a0000.l (no capture reaches it yet, not counted) */
    }

    r->a[2] = rd32(m, r->a[7]);                     /* 0x000ED4 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);                     /* 0x000ED6 movea.l (a7)+, a3 */
    r->a[7] += 8u;                                  /* 0x000ED8 rts */
    return 0;
}

int Pb_000BC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x004079E8u;
    uint32_t a3 = 0x000313A8u;
    uint16_t d0w;
    int rc;

    push_long(m, r, r->a[3]);                       /* 0x000BC8 move.l a3, -(a7) */
    push_long(m, r, r->a[2]);                       /* 0x000BCA move.l a2, -(a7) */
    r->a[2] = a2;                                   /* 0x000BCC movea.l #$4079e8, a2 */
    r->a[3] = a3;                                   /* 0x000BD2 movea.l #$313a8, a3 */
    wr8(m, 0x00407969u, 0u);                        /* 0x000BD8 clr.b $407969.l */

    push_long(m, r, 0x00000BE4u);                   /* 0x000BDE jsr $e70.l */
    if ((rc = sub_000E70(m, r)) < 0) return rc;

    wr16(m, a2 + 0x06u, rd16(m, a3 + 0x06u));       /* 0x000BE4 move.w $6(a3), $6(a2) */
    wr16(m, a2 + 0x08u, rd16(m, a3 + 0x08u));       /* 0x000BEA move.w $8(a3), $8(a2) */

    d0w = rd16(m, 0x00031392u);                     /* 0x000BF0 move.w $31392.l, d0 */
    wr8(m, a2 + 0x12u, (uint8_t)d0w);               /* 0x000BF6 move.b d0, $12(a2) */
    d0w = rd16(m, 0x00031394u);                     /* 0x000BFA move.w $31394.l, d0 */
    wr8(m, a2 + 0x13u, (uint8_t)d0w);               /* 0x000C00 move.b d0, $13(a2) */

    wr8(m, a2 + 0x14u, rd8(m, a3 + 0x14u));         /* 0x000C04 move.b $14(a3), $14(a2) */
    wr8(m, a2 + 0x15u, rd8(m, a3 + 0x15u));         /* 0x000C0A move.b $15(a3), $15(a2) */
    wr8(m, a2 + 0x16u, rd8(m, a3 + 0x16u));         /* 0x000C10 move.b $16(a3), $16(a2) */
    wr8(m, a2 + 0x17u, rd8(m, a3 + 0x17u));         /* 0x000C16 move.b $17(a3), $17(a2) */

    push_long(m, r, 0x00000C22u);                   /* 0x000C1C jsr $e32.l */
    if ((rc = sub_000E32(m, r)) < 0) return rc;

    r->a[2] = rd32(m, r->a[7]);                     /* 0x000C22 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);                     /* 0x000C24 movea.l (a7)+, a3 */
    r->a[7] += 8u;                                  /* 0x000C26 rts */
    return 0;
}
