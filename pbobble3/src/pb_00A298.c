/* ROM 0x00A298: yield task via 0x0010F2 -> 0x001108 in the "SAVE MODIFIED DATA" confirmation loop (0x00A29E..0x00A35A unreached by segment capture). */
#include "pb_auto.h"

/* ROM 0x0010F2: save SR to A5-0x250C, build 68020 format-0 exception frame from return address, and yield to 0x001108. */
static int sub_0010F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t orig_sr = (uint16_t)r->sr;
    uint32_t ret = rd32(m, sp);

    wr16(m, a5 - 0x250Cu, orig_sr);                 /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, sp - 2u, ret);                          /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x0010FE clr.w $2(a7) */
    sp -= 2u;                                       /* 0x001102 subq.l #$2, a7 */
    sp -= 2u;                                       /* 0x001104 move.w -$250c(a5), -(a7) */
    wr16(m, sp, orig_sr);
    r->a[7] = sp;
    r->pc = 0x00001108u;                            /* 0x001108 task yield */
    return 0;
}

int Pb_00A298(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1;
    uint8_t inp;
    int rc;

    switch (r->pc) {
    case 0x00A298u: goto L_00A298;
    case 0x00A29Eu: goto L_00A29E;                  /* (no capture reaches it yet, not counted) */
    default: return -1;
    }

L_00A298:
    push_long(m, r, 0x0000A29Eu);                   /* 0x00A298 jsr $10f2.l */
    return sub_0010F2(m, r);

L_00A29E:                                           /* (no capture reaches it yet, not counted) */
    push_word(m, r, 1u);                            /* 0x00A29E move.w #$1, -(a7) (no capture reaches it yet, not counted) */
    push_word(m, r, 1u);                            /* 0x00A2A2 move.w #$1, -(a7) (no capture reaches it yet, not counted) */
    push_word(m, r, 0u);                            /* 0x00A2A6 clr.w -(a7) (no capture reaches it yet, not counted) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x00A2A8 move.w d2, -(a7) (no capture reaches it yet, not counted) */
    d0 = (uint32_t)rd8(m, 0x00407954u);             /* 0x00A2AA..0x00A2AC moveq #0, d0 ; move.b $407954.l, d0 (no capture reaches it yet, not counted) */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                  /* 0x00A2B2 move.w d0, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0000A2B8u);                   /* 0x00A2B4 jsr $a154(pc) (no capture reaches it yet, not counted) */
    if ((rc = Pb_00A154(m, r)) < 0) {
        return rc;
    }
    d0 = (uint32_t)(int32_t)(int16_t)r->d[0];       /* 0x00A2B8 ext.l d0 (no capture reaches it yet, not counted) */
    r->d[0] = d0;
    r->d[2] = d0;                                   /* 0x00A2BA move.l d0, d2 (no capture reaches it yet, not counted) */
    push_word(m, r, 8u);                            /* 0x00A2BC move.w #$8, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, r->a[3] + 0x0798u);             /* 0x00A2C0 pea.l $798(a3) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x00031CBEu);                   /* 0x00A2C4 pea.l $31cbe.l (no capture reaches it yet, not counted) */
    if (r->a[2] != 0x00005688u) {
        return -1;
    }
    push_long(m, r, 0x0000A2CCu);                   /* 0x00A2CA jsr (a2) (no capture reaches it yet, not counted) */
    if ((rc = Pb_005688(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 20u;                                 /* 0x00A2CC lea.l $14(a7), a7 (no capture reaches it yet, not counted) */

    d0 = r->d[2];                                   /* 0x00A2D0 move.l d2, d0 (no capture reaches it yet, not counted) */
    if (d0 == 0u) {                                 /* 0x00A2D2..0x00A2DE subq.l #1, d0 ; bhi.w $a332 ; switch (d2 == 0 -> $a2e6, d2 == 1 -> $a30a) (no capture reaches it yet, not counted) */
        push_word(m, r, 2u);                        /* 0x00A2E6 move.w #$2, -(a7) (no capture reaches it yet, not counted) */
        push_long(m, r, r->a[3] + 0x079Cu);         /* 0x00A2EA pea.l $79c(a3) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00031CCFu);               /* 0x00A2EE pea.l $31ccf.l (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0000A2F6u);               /* 0x00A2F4 jsr (a2) (no capture reaches it yet, not counted) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x00A2F6 lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
        push_word(m, r, 8u);                        /* 0x00A2FA move.w #$8, -(a7) (no capture reaches it yet, not counted) */
        push_long(m, r, r->a[3] + 0x07AAu);         /* 0x00A2FE pea.l $7aa(a3) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00031CD3u);               /* 0x00A302 pea.l $31cd3.l (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0000A32Eu);               /* 0x00A308..0x00A32C bra.b $a32c ; jsr (a2) (no capture reaches it yet, not counted) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x00A32E lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
    } else if (d0 == 1u) {
        push_word(m, r, 8u);                        /* 0x00A30A move.w #$8, -(a7) (no capture reaches it yet, not counted) */
        push_long(m, r, r->a[3] + 0x0798u);         /* 0x00A30E pea.l $798(a3) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00031CDBu);               /* 0x00A312 pea.l $31cdb.l (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0000A31Au);               /* 0x00A318 jsr (a2) (no capture reaches it yet, not counted) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x00A31A lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
        push_word(m, r, 2u);                        /* 0x00A31E move.w #$2, -(a7) (no capture reaches it yet, not counted) */
        push_long(m, r, r->a[3] + 0x07AEu);         /* 0x00A322 pea.l $7ae(a3) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00031CE3u);               /* 0x00A326 pea.l $31ce3.l (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0000A32Eu);               /* 0x00A32C jsr (a2) (no capture reaches it yet, not counted) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x00A32E lea.l $a(a7), a7 (no capture reaches it yet, not counted) */
    }

    inp = rd8(m, 0x00407955u);                      /* 0x00A332..0x00A334 moveq #0, d1 ; move.b $407955.l, d1 (no capture reaches it yet, not counted) */
    d1 = (uint32_t)inp;
    d0 = d1 & 0x10u;                                /* 0x00A33A..0x00A33C move.l d1, d0 ; andi.w #$10, d0 */
    d1 &= 0x80u;                                    /* 0x00A340 andi.w #$80, d1 */
    d0 |= d1;                                       /* 0x00A344 or.l d1, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != 0u) {                                 /* 0x00A346 beq.b $a34a (no capture reaches it yet, not counted) */
        r->d[3] = 1u;                               /* 0x00A348 moveq #1, d3 (no capture reaches it yet, not counted) */
    }
    if ((uint8_t)r->d[3] == 0u) {                   /* 0x00A34A..0x00A34C tst.b d3 ; beq.w $a298 (no capture reaches it yet, not counted) */
        goto L_00A298;
    }

    r->d[0] = r->d[2];                              /* 0x00A350 move.l d2, d0 (no capture reaches it yet, not counted) */
    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x00A352 move.l (a7)+, d2 */
    r->d[3] = rd32(m, r->a[7] + 4u);                /* 0x00A354 move.l (a7)+, d3 */
    r->a[2] = rd32(m, r->a[7] + 8u);                /* 0x00A356 movea.l (a7)+, a2 */
    r->a[3] = rd32(m, r->a[7] + 12u);               /* 0x00A358 movea.l (a7)+, a3 */
    r->a[7] += 16u;
    r->pc = 0x0000A35Au;                            /* 0x00A35A rts (no capture reaches it yet, not counted) */
    return 0;
}
