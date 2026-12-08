/* ROM 0x0A615E: draw the two HUD readouts described by the A2 record - for each of
 * the two entries, if the entry's value long and its word are both non-zero, call
 * 0x2ED76 with the label at 0xC6FB6 / 0xC6FC2 and (x-4, y-4, 0x110, 0x120, D5=0),
 * then a second copy at y+4 with D5=1 when bit 3 of the byte at A2-9 is set (first
 * entry) / clear (second entry); only D0-D3/D5/A0 change plus the stack, and the
 * rts leaves SP = entry SP + 4. */
#include "gl_auto.h"

int Gl_0A615E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2];
    uint32_t d0, d1;

    /* ---- first readout, label 0x000C6FB6 ---- */
    d0 = rd32(m, a2 - 0x1Au);                        /* 0x0A615E move.l -$1a(a2),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                  /* 0x0A6162 beq.b 0x0A61A2 (not taken) */
        d0 = rd16(m, a2 - 0x14u);                    /* 0x0A6164 move.w -$14(a2),d0 */
        r->d[0] = d0;
        if (d0 != 0u) {                              /* 0x0A6168 beq.b 0x0A61A2 (not taken) */
            r->a[0] = 0x000C6FB6u;                   /* 0x0A616A lea.l $c6fb6.l,a0 */
            d0 = rd16(m, a2 - 0x18u);                /* 0x0A6170 move.w -$18(a2),d0 */
            d1 = rd16(m, a2 - 0x1Au);                /* 0x0A6174 move.w -$1a(a2),d1 */
            d0 = (d0 & 0xFFFF0000u) |                /* 0x0A6178 add.w -$4(a2),d0 */
                 (uint16_t)((uint16_t)d0 + rd16(m, a2 - 0x04u));
            d1 = (d1 & 0xFFFF0000u) |                /* 0x0A617C add.w -$8(a2),d1 */
                 (uint16_t)((uint16_t)d1 + rd16(m, a2 - 0x08u));
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = 0x00000110u;                   /* 0x0A6180 move.w #$110,d2 */
            r->d[3] = 0x00000120u;                   /* 0x0A6184 move.w #$120,d3 */
            r->d[5] = 0x00000000u;                   /* 0x0A6188 moveq #$0,d5 */
            push_long(m, r, 0x000A6190u);            /* 0x0A618A jsr $2ed76 */
            Gl_02ED76(m, r);                         /* callee pops its own return address */
            if (((rd8(m, r->a[2] - 0x09u) >> 3) & 1u) != 0u) { /* 0x0A6190 btst.b #3,-$9(a2) ; beq skips */
                r->d[1] = (r->d[1] & 0xFFFF0000u) |  /* 0x0A6198 addq.w #$4,d1 */
                          (uint16_t)((uint16_t)r->d[1] + 4u);
                r->d[5] = 0x00000001u;               /* 0x0A619A moveq #$1,d5 */
                push_long(m, r, 0x000A61A2u);        /* 0x0A619C jsr $2ed76 */
                Gl_02ED76(m, r);
            }
        }
    }

    /* ---- second readout, label 0x000C6FC2 ---- */
    d0 = rd32(m, r->a[2] - 0x1Eu);                   /* 0x0A61A2 move.l -$1e(a2),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                  /* 0x0A61A6 beq.b 0x0A61E6 (not taken) */
        d0 = rd16(m, r->a[2] - 0x16u);               /* 0x0A61A8 move.w -$16(a2),d0 */
        r->d[0] = d0;
        if (d0 != 0u) {                              /* 0x0A61AC beq.b 0x0A61E6 (not taken) */
            a2 = r->a[2];
            r->a[0] = 0x000C6FC2u;                   /* 0x0A61AE lea.l $c6fc2.l,a0 */
            d0 = rd16(m, a2 - 0x1Cu);                /* 0x0A61B4 move.w -$1c(a2),d0 */
            d1 = rd16(m, a2 - 0x1Eu);                /* 0x0A61B8 move.w -$1e(a2),d1 */
            d0 = (d0 & 0xFFFF0000u) |                /* 0x0A61BC add.w -$4(a2),d0 */
                 (uint16_t)((uint16_t)d0 + rd16(m, a2 - 0x04u));
            d1 = (d1 & 0xFFFF0000u) |                /* 0x0A61C0 add.w -$8(a2),d1 */
                 (uint16_t)((uint16_t)d1 + rd16(m, a2 - 0x08u));
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = 0x00000110u;                   /* 0x0A61C4 move.w #$110,d2 */
            r->d[3] = 0x00000120u;                   /* 0x0A61C8 move.w #$120,d3 */
            r->d[5] = 0x00000000u;                   /* 0x0A61CC moveq #$0,d5 */
            push_long(m, r, 0x000A61D4u);            /* 0x0A61CE jsr $2ed76 */
            Gl_02ED76(m, r);
            if (((rd8(m, r->a[2] - 0x09u) >> 3) & 1u) == 0u) { /* 0x0A61D4 btst.b #3,-$9(a2) ; bne skips */
                r->d[1] = (r->d[1] & 0xFFFF0000u) |  /* 0x0A61DC addq.w #$4,d1 */
                          (uint16_t)((uint16_t)r->d[1] + 4u);
                r->d[5] = 0x00000001u;               /* 0x0A61DE moveq #$1,d5 */
                push_long(m, r, 0x000A61E6u);        /* 0x0A61E0 jsr $2ed76 */
                Gl_02ED76(m, r);
            }
        }
    }

    r->a[7] = sp + 4u;                               /* 0x0A61E6 rts pops the caller's PC */
    return 0;
}
