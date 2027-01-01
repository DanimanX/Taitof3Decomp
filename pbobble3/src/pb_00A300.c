/* ROM 0x00A300: UNVERIFIED (in unver_ok.tsv; 0x00A300 falls inside 0x00A2FE pea.l $7aa(a3) inside service-mode prompt Pb_00A24C at 0x00A24C..0x00A35A, which yields via trap #$5 helper 0x0010F2): draw "SAVE MODIFIED DATA" YES/NO confirmation prompt and poll cursor/start inputs until confirmed. */
#include "pb_auto.h"

/* Yield task via 0x0010F2 -> 0x001108 with 68020 format-0 exception frame. */
static int yield_10f2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t saved_sr = (uint16_t)r->sr;

    push_long(m, r, ret_pc);                        /* 0x00A298 jsr $10f2.l */
    wr16(m, r->a[5] - 0x250Cu, saved_sr);           /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, r->a[7] - 2u, rd32(m, r->a[7]));        /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, r->a[7] + 2u, 0u);                      /* 0x0010FE clr.w $2(a7) */
    r->a[7] -= 2u;                                  /* 0x001102 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001104 move.w -$250c(a5), -(a7) */
    r->pc = 0x00001108u;                            /* 0x001108 trap #5 handler */
    return 0;
}

int Pb_00A300(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1;
    int rc;

    if (r->pc == 0x0000A29Eu) {
        goto L_00A29E;
    }

    r->a[7] -= 16u;                                 /* 0x00A24C movem.l d2-d3/a2-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    r->a[2] = 0x00005688u;                          /* 0x00A250 movea.l #$5688, a2 */
    r->a[3] = 0x0061C000u;                          /* 0x00A256 movea.l #$61c000, a3 */
    r->d[2] = 1u;                                   /* 0x00A25C moveq #$1, d2 */
    r->d[3] = 0u;                                   /* 0x00A25E moveq #$0, d3 */

    push_word(m, r, 0x0008u);                       /* 0x00A260 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x051Cu);             /* 0x00A264 pea.l $51c(a3) */
    push_long(m, r, 0x00031CB0u);                   /* 0x00A268 pea.l $31cb0.l */
    push_long(m, r, 0x0000A270u);                   /* 0x00A26E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) {
        return rc;
    }

    push_word(m, r, 0x0008u);                       /* 0x00A270 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x0C94u);             /* 0x00A274 pea.l $c94(a3) */
    push_long(m, r, 0x00031865u);                   /* 0x00A278 pea.l $31865.l */
    push_long(m, r, 0x0000A280u);                   /* 0x00A27E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) {
        return rc;
    }

    push_word(m, r, 0x0008u);                       /* 0x00A280 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x0D94u);             /* 0x00A284 pea.l $d94(a3) */
    push_long(m, r, 0x0003187Bu);                   /* 0x00A288 pea.l $3187b.l */
    push_long(m, r, 0x0000A290u);                   /* 0x00A28E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 0x1Eu;                               /* 0x00A290 lea.l $1e(a7), a7 */
    goto L_00A34A;                                  /* 0x00A294 bra.w $a34a */

L_00A29E:
    push_word(m, r, 0x0001u);                       /* 0x00A29E move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x00A2A2 move.w #$1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x00A2A6 clr.w -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x00A2A8 move.w d2, -(a7) */
    d0 = (uint32_t)rd8(m, 0x00407954u);             /* 0x00A2AA..0x00A2AC moveq #$0, d0 ; move.b $407954.l, d0 */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                  /* 0x00A2B2 move.w d0, -(a7) */
    push_long(m, r, 0x0000A2B8u);                   /* 0x00A2B4 jsr $a154(pc) */
    if ((rc = Pb_00A154(m, r)) < 0) {
        return rc;
    }

    r->d[2] = (uint32_t)(int32_t)(int16_t)r->d[0];  /* 0x00A2B8..0x00A2BA ext.l d0 ; move.l d0, d2 */
    push_word(m, r, 0x0008u);                       /* 0x00A2BC move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x0798u);             /* 0x00A2C0 pea.l $798(a3) */
    push_long(m, r, 0x00031CBEu);                   /* 0x00A2C4 pea.l $31cbe.l */
    push_long(m, r, 0x0000A2CCu);                   /* 0x00A2CA jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 0x14u;                               /* 0x00A2CC lea.l $14(a7), a7 */

    if (r->d[2] == 0u) {                            /* 0x00A2D0..0x00A2E4 switch table for d2 in {0, 1} */
        push_word(m, r, 0x0002u);                   /* 0x00A2E6 move.w #$2, -(a7) */
        push_long(m, r, r->a[3] + 0x079Cu);         /* 0x00A2EA pea.l $79c(a3) */
        push_long(m, r, 0x00031CCFu);               /* 0x00A2EE pea.l $31ccf.l */
        push_long(m, r, 0x0000A2F6u);               /* 0x00A2F4 jsr (a2) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x0Au;                           /* 0x00A2F6 lea.l $a(a7), a7 */

        push_word(m, r, 0x0008u);                   /* 0x00A2FA move.w #$8, -(a7) */
        push_long(m, r, r->a[3] + 0x07AAu);         /* 0x00A2FE..0x00A301 pea.l $7aa(a3) (0x00A300 is mid-instruction) */
        push_long(m, r, 0x00031CD3u);               /* 0x00A302..0x00A307 pea.l $31cd3.l (0x00A304 is mid-instruction) */
        push_long(m, r, 0x0000A32Eu);               /* 0x00A308..0x00A32C bra.b $a32c ; jsr (a2) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x0Au;                           /* 0x00A32E lea.l $a(a7), a7 */
    } else if (r->d[2] == 1u) {                     /* 0x00A2E4 -> 0x00A30A */
        push_word(m, r, 0x0008u);                   /* 0x00A30A move.w #$8, -(a7) */
        push_long(m, r, r->a[3] + 0x0798u);         /* 0x00A30E pea.l $798(a3) */
        push_long(m, r, 0x00031CDBu);               /* 0x00A312 pea.l $31cdb.l */
        push_long(m, r, 0x0000A31Au);               /* 0x00A318 jsr (a2) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x0Au;                           /* 0x00A31A lea.l $a(a7), a7 */

        push_word(m, r, 0x0002u);                   /* 0x00A31E move.w #$2, -(a7) */
        push_long(m, r, r->a[3] + 0x07AEu);         /* 0x00A322 pea.l $7ae(a3) */
        push_long(m, r, 0x00031CE3u);               /* 0x00A326 pea.l $31ce3.l */
        push_long(m, r, 0x0000A32Eu);               /* 0x00A32C jsr (a2) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x0Au;                           /* 0x00A32E lea.l $a(a7), a7 */
    }

    d1 = (uint32_t)rd8(m, 0x00407955u);             /* 0x00A332..0x00A334 moveq #$0, d1 ; move.b $407955.l, d1 */
    d0 = d1 & 0x10u;                                /* 0x00A33A..0x00A33C move.l d1, d0 ; andi.w #$10, d0 */
    d1 &= 0x80u;                                    /* 0x00A340 andi.w #$80, d1 */
    d0 |= d1;                                       /* 0x00A344 or.l d1, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != 0u) {                                 /* 0x00A346 beq.b $a34a */
        r->d[3] = 1u;                               /* 0x00A348 moveq #$1, d3 */
    }

L_00A34A:
    if ((uint8_t)r->d[3] == 0u) {                   /* 0x00A34A..0x00A34C tst.b d3 ; beq.w $a298 */
        r->sr = (r->sr & 0xFF00u) | 0x04u;
        return yield_10f2(m, r, 0x0000A29Eu);       /* 0x00A298 jsr $10f2.l */
    }

    r->d[0] = r->d[2];                              /* 0x00A350 move.l d2, d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x00A352 move.l (a7)+, d2 */
    r->d[3] = rd32(m, r->a[7] + 4u);                /* 0x00A354 move.l (a7)+, d3 */
    r->a[2] = rd32(m, r->a[7] + 8u);                /* 0x00A356 movea.l (a7)+, a2 */
    r->a[3] = rd32(m, r->a[7] + 12u);               /* 0x00A358 movea.l (a7)+, a3 */
    r->a[7] += 16u;
    r->sr = (r->sr & 0xFFF0u) | (r->d[3] == 0u ? 0x04u : ((r->d[3] & 0x80000000u) ? 0x08u : 0x00u));
    r->pc = 0x0000A35Au;                            /* 0x00A35A rts */
    return 0;
}
