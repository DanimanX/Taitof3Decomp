/* partial 0x0803D6: draw CREDIT / FREE PLAY / ENJOY / blank status text to the
 * text plane at 0x61CE3C depending on game state and coin settings. */
#include "pb_auto.h"

int Pb_0803D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 - 0x0690u) != 0u) {                  /* 0x0803D6 tst.w -$690(a5) */
                                                        /* 0x0803DA bne.w $80462 */
        /* 0x080462 (no capture reaches it yet, not counted) */
        if ((rd8(m, a5 - 0x0621u) & 0x20u) != 0u) {     /* 0x080462 btst.b #$5, -$621(a5) (no capture reaches it yet, not counted) */
                                                        /* 0x080468 beq.b $80446 (no capture reaches it yet, not counted) */
            push_word(m, r, 0x0005u);                   /* 0x08046A move.w #$5, -(a7) (no capture reaches it yet, not counted) */
            push_long(m, r, 0x0061CE3Cu);               /* 0x08046E pea.l $61ce3c.l (no capture reaches it yet, not counted) */
            push_long(m, r, 0x00080527u);               /* 0x080474 move.l #$80527, -(a7) (no capture reaches it yet, not counted) */
            push_long(m, r, 0x00080480u);               /* 0x08047A jsr $5688.l (no capture reaches it yet, not counted) */
            if ((rc = Pb_005688(m, r)) < 0) return rc;
            r->a[7] += 10u;                             /* 0x080480 lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;                              /* 0x080484 rts (no capture reaches it yet, not counted) */
            return 0;
        }
        goto L_080446;                                  /* 0x080468 beq.b $80446 (no capture reaches it yet, not counted) */
    }

    if (rd8(m, a5 - 0x0470u) != 0u) {                   /* 0x0803DE tst.b -$470(a5) */
                                                        /* 0x0803E2 bne.b $8042a */
        /* 0x08042A (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0005u);                       /* 0x08042A move.w #$5, -(a7) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x08042E pea.l $61ce3c.l (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0008051Cu);                   /* 0x080434 move.l #$8051c, -(a7) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00080440u);                   /* 0x08043A jsr $5688.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 10u;                                 /* 0x080440 lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                  /* 0x080444 rts (no capture reaches it yet, not counted) */
        return 0;
    }

    if (rd16(m, a5 - 0x046Eu) != 0u) {                  /* 0x0803E4 tst.w -$46e(a5) */
                                                        /* 0x0803E8 beq.b $803f0 */
        if (rd16(m, a5 - 0x2420u) == 0u) {              /* 0x0803EA tst.w -$2420(a5) */
                                                        /* 0x0803EE beq.b $80446 */
            goto L_080446;
        }
    }

    /* 0x0803F0: "CREDIT" + 1-digit credit count */
    push_word(m, r, 0x0008u);                           /* 0x0803F0 move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE3Cu);                       /* 0x0803F4 pea.l $61ce3c.l */
    push_long(m, r, 0x00080515u);                       /* 0x0803FA move.l #$80515, -(a7) */
    push_long(m, r, 0x00080406u);                       /* 0x080400 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                     /* 0x080406 lea.l $a(a7), a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x2420u)); /* 0x08040A move.w -$2420(a5), d0 */
    push_word(m, r, 0x0008u);                           /* 0x08040E move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE4Au);                       /* 0x080412 pea.l $61ce4a.l */
    push_word(m, r, 0x0001u);                           /* 0x080418 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                           /* 0x08041C move.l d0, -(a7) */
    push_long(m, r, 0x00080424u);                       /* 0x08041E jsr $56b2.l */
    if ((rc = Pb_0056B2(m, r)) < 0) return rc;
    r->a[7] += 12u;                                     /* 0x080424 lea.l $c(a7), a7 */
    r->a[7] += 4u;                                      /* 0x080428 rts */
    return 0;

L_080446:
    /* 0x080446 (no capture reaches it yet, not counted) */
    push_word(m, r, 0x0008u);                           /* 0x080446 move.w #$8, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0061CE3Cu);                       /* 0x08044A pea.l $61ce3c.l (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0008050Au);                       /* 0x080450 move.l #$8050a, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0008045Cu);                       /* 0x080456 jsr $5688.l (no capture reaches it yet, not counted) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                     /* 0x08045C lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                      /* 0x080460 rts (no capture reaches it yet, not counted) */
    return 0;
}
