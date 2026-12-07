/* ROM 0x1572BA: per-frame step of the security-door object at A4. It checks
 * the door's sprite block (+4, flags word at +0x10): with bit 4 or bit 6 set
 * it restarts the anim step at 0x150736 (open/closed pose) and clears the
 * +0x56 delay; otherwise it ticks that delay down. Then, once +0x56 has run
 * out, it stages the door frame through 0x393C / 0x15033C and finishes in the
 * visibility test 0x14F2E0 and the render step 0x3AAC. */
#include "ea_auto.h"

int Ea_1572BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d1, d2, d3;
    int z;                                             /* Z of the test that jumps to 0x15730C */

    if ((int16_t)rd16(m, a4 + 0x0096u) == 0) {         /* 0x1572BA tst.w $96(a4) */
        z = 1;
        goto L15730C;                                  /* 0x1572BE beq.w $15730C */
    }
    r->a[0] = rd32(m, a4 + 0x0004u);                   /* 0x1572C2 movea.l $4(a4),a0 */
    if (r->a[0] == 0u) {                               /* 0x1572C6 tst.l a0 */
        z = 1;
        goto L15730C;
    }
    if ((int16_t)rd16(m, r->a[0] + 0x0010u) == 0) {    /* 0x1572CC tst.w $10(a0) */
        z = 1;
        goto L15730C;
    }
    if ((rd8(m, r->a[0] + 0x0010u) & 0x10u) != 0u ||   /* 0x1572D4 btst.b #4,$10(a0) */
        (rd8(m, r->a[0] + 0x0010u) & 0x40u) != 0u) {   /* 0x1572DE btst.b #6,$10(a0) */
        /* door fully open or closed: switch to the 0x150736 pose */
        wr32(m, a4 + 0x001Cu, 0x00150736u);            /* 0x1572F0 */
        r->a[0] = a4 + 0x0034u;                        /* 0x1572F8 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x1572FC */
        wr16(m, a4 + 0x0044u, 0u);                     /* 0x157300 clr.w $44(a4) */
        wr16(m, a4 + 0x0056u, 0u);                     /* 0x157304 */
        r->d[0] = 1u;                                  /* 0x15730A moveq #1,d0 */
        z = 0;
    } else {
        int16_t v = (int16_t)rd16(m, a4 + 0x0056u);    /* 0x1572E8 subq.w #1,$56(a4) */
        wr16(m, a4 + 0x0056u, (uint16_t)(v - 1));
        r->d[0] = 0u;                                  /* 0x1572EC moveq #0,d0 */
        z = 1;
    }

L15730C:
    if (!z)
        goto L1573BC;                                  /* 0x15730C bne.w $1573BC */

    if ((int16_t)rd16(m, a4 + 0x0056u) > 0)            /* 0x157310 tst.w $56(a4) */
        goto L1573B0;                                  /* 0x157314 bgt.w $1573B0 */

    /* 0x157318: door still closed - draw the closed frame and re-arm the
     * object for the next step. 0x15033C is not translated yet. */
    d3 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0046u); /* 0x157318 move.w $46(a4),d3 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au); /* 0x15731C move.w $4a(a4),d1 */
    r->a[1] = rd32(m, a4 + 0x0008u);                   /* 0x157320 movea.l $8(a4),a1 */
    d2 = (uint32_t)rd16(m, r->a[1]);                   /* 0x157324 move.w (a1),d2 */
    d2 = (d2 + 1u) & 0xFFFFu;                          /* 0x157326 addq.w #1,d2 */
    d2 = (d2 << 2) & 0xFFFFu;                          /* 0x157328 lsl.w #2,d2 */
    d1 = (d1 - d2) & 0xFFFFu;                          /* 0x15732A sub.w d2,d1 */

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x15732C */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);               /* 0x157330 */
    wr16(m, a5 - 0x60C2u, 0x011Du);
    push_long(m, r, 0x00157340u);                      /* 0x15733A jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x157340 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x012Du);
    push_long(m, r, 0x00157354u);                      /* 0x15734E jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x157354 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x0130u);
    push_long(m, r, 0x00157368u);                      /* 0x157362 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x157368 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x0124u);
    push_long(m, r, 0x0015737Cu);                      /* 0x157376 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    /* 0x15737C jsr $15033C - not translated: the rest of this path (free the
     * anim block through 0xA6954, restart at the 0x157792 table step) is
     * reported as undecompiled. */
    return -1;

    /* 0x1573BC: door moving - draw the open frame. */
L1573BC:
    d3 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0046u); /* 0x1573BC */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au); /* 0x1573C0 */
    r->a[1] = rd32(m, a4 + 0x0008u);                   /* 0x1573C4 */
    d2 = (uint32_t)rd16(m, r->a[1]);                   /* 0x1573C8 */
    d2 = (d2 + 1u) & 0xFFFFu;                          /* 0x1573CA addq.w #1,d2 */
    d2 = (d2 << 2) & 0xFFFFu;                          /* 0x1573CC lsl.w #2,d2 */
    d1 = (d1 - d2) & 0xFFFFu;                          /* 0x1573CE sub.w d2,d1 */

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x1573D0 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x011Du);
    push_long(m, r, 0x001573E4u);                      /* 0x1573DE jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x1573E4 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x0121u);
    push_long(m, r, 0x001573F8u);                      /* 0x1573F2 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x1573F8 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x012Du);
    push_long(m, r, 0x0015740Cu);                      /* 0x157406 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x15740C */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x0128u);
    push_long(m, r, 0x00157420u);                      /* 0x15741A jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x157420 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x0130u);
    push_long(m, r, 0x00157434u);                      /* 0x15742E jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)d3);               /* 0x157434 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);
    wr16(m, a5 - 0x60C2u, 0x0124u);
    push_long(m, r, 0x00157448u);                      /* 0x157442 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    /* 0x157448 jsr $15033C / 0x15744E bsr $15779A - not translated. */
    return -1;

L1573B0:
    push_long(m, r, 0x001573B6u);                      /* 0x1573B0 jsr $14F2E0 */
    Ea_14F2E0(m, r);
    Ea_003AAC(m, r);                                   /* 0x1573B6 jmp $3AAC (tail) */
    return 0;
}
