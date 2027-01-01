/* ROM 0x0639F6: if word 0x401EFC == 2, copy A5+0x1CC8..0x1CCA and type 0x010D into A5-0x60C4..-0x60C0 and call 0x063A3A. */
#include "pb_auto.h"

/* partial 0x063A3A: allocate object slot via Pb_063ABE; stops before untranslated 0x0A6B22 when non-null. */
static int sub_063A3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    int rc;

    r->a[7] = save_sp;                              /* 0x063A3A movem.l d1-d2/a0-a2/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[4]);

    push_long(m, r, 0x00063A42u);                   /* 0x063A3E bsr.w $63abe */
    if ((rc = Pb_063ABE(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, r->d[0]);                       /* 0x063A42 movem.l d0, -(a7) */
    if (r->d[0] != 0u) {                            /* 0x063A46..0x063A48 tst.l d0 ; beq.b $63ab4 */
        /* 0x063A4A jsr $a6b22.l (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x063AB4 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x063AB8 movem.l (a7)+, d1-d2/a0-a2/a4 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[4] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x063ABC rts */
    return 0;
}

int Pb_0639F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, 0x00401EFCu) == 2u) {               /* 0x0639F6..0x0639FE cmpi.w #$2, $401efc.l ; bne.w $63a1a */
        wr16(m, a5 - 0x60C4u, rd16(m, a5 + 0x1CC8u)); /* 0x063A02 move.w $1cc8(a5), -$60c4(a5) */
        wr16(m, a5 - 0x60C2u, rd16(m, a5 + 0x1CCAu)); /* 0x063A08 move.w $1cca(a5), -$60c2(a5) */
        wr16(m, a5 - 0x60C0u, 0x010Du);             /* 0x063A0E move.w #$10d, -$60c0(a5) */
        push_long(m, r, 0x00063A18u);               /* 0x063A14 jsr $63a3a(pc) */
        if ((rc = sub_063A3A(m, r)) < 0) {
            return rc;
        }
        /* 0x063A18 nop */
    }

    r->a[7] += 4u;                                  /* 0x063A1A rts */
    return 0;
}
